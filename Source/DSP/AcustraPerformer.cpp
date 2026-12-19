#include "AcustraPerformer.h"
#include "ProtocodusDSP/Math/Builtins.h"

#include <algorithm>
#include <limits>

namespace acustra
{
namespace
{
// MIDI's MPE Configuration Message is RPN 6 (MPE specification 1.0, 2.1).
constexpr int mpeZoneLayoutRpn = 6;

int dataByte(int value) noexcept { return std::clamp(value, 0, 127); }

std::uint8_t statusByte(unsigned kind, int channel) noexcept
{
    return static_cast<std::uint8_t>(
        kind | static_cast<unsigned>(std::clamp(channel, 1, 16) - 1));
}

int curvedStrumDelay(int string, int first, int last, bool upstroke,
                    int spanSamples) noexcept
{
    // A wrist sweep is continuous oscillatory motion, not a pick translated
    // at constant speed. For the projected path x = A sin(theta), evenly
    // spaced strings meet the hand at theta = asin(x / A): the hand passes
    // the middle strings faster and slows toward the outside strings.
    // Freire et al., Sensors 20 (2020), 5722 documents oscillatory guitar
    // strumming with optical/IMU capture (doi:10.3390/s20195722). The 45 mm
    // half-sweep used here is bounded authored geometry, not a fit to that
    // study: the outer strings at +/-27 mm remain well inside the turning
    // points. Freeze the six angles to avoid trigonometry on the audio thread.
    // They are asin((string - 2.5) * 10.8 / 45), in radians.
    constexpr std::array<float, AcustraEngine::stringCount> angles {{
        -0.643501109f, -0.368267894f, -0.120289882f,
         0.120289882f,  0.368267894f,  0.643501109f
    }};
    const int start = upstroke ? last : first;
    const int finish = upstroke ? first : last;
    if (string == start || last <= first)
        return 0;
    if (string == finish)
        return spanSamples;
    const float progress = (angles[static_cast<std::size_t>(string)]
                            - angles[static_cast<std::size_t>(start)])
        / (angles[static_cast<std::size_t>(finish)]
           - angles[static_cast<std::size_t>(start)]);
    // Keep the existing measured traversal range and exact endpoints. Only
    // the interior timing changes; physical gaps, MIDI onset, host latency
    // and the engine's common stroke-speed/rhythm constraint are retained.
    return static_cast<int>(protocodus::dsp::math::Lround(progress * static_cast<float>(spanSamples)));
}

// A continuous gesture, whose next value supersedes it: pitch bend,
// pressure and the ordinary controllers. Notes, the pedal, the connected
// articulation switches, the RPN/NRPN bytes and the channel-mode messages
// are not: a full queue may lose the former, never the latter.
bool continuousMessage(const std::uint8_t* data, int size) noexcept
{
    const auto kind = static_cast<unsigned>(data[0]) & 0xf0u;
    if (kind == 0xe0u || kind == 0xd0u || kind == 0xa0u)
        return true;
    if (kind != 0xb0u || size < 3)
        return false;
    switch (data[1] & 0x7fu)
    {
        case 6: case 38: case 64: case 65: case 84: case 96: case 97: case 98:
        case 99: case 100: case 101: case 120: case 121: case 122: case 123:
        case 124: case 125: case 126: case 127:
            return false;
        default:
            return true;
    }
}

// Whether dispatchMidiData would act on the message at all: the channel
// messages it reads, at the sizes it reads them. Anything else (program
// change, polyphonic pressure, system and real-time bytes) is a no-op, so
// a queue never holds one and one never displaces a gesture.
bool dispatchable(const std::uint8_t* data, int size) noexcept
{
    switch (static_cast<unsigned>(data[0]) & 0xf0u)
    {
        case 0x90u: case 0xb0u: case 0xe0u: return size >= 3;
        case 0x80u: case 0xd0u: return size >= 2;
        default: return false;
    }
}
} // namespace

int Performer::gatherWindowSamples(double sampleRate) noexcept
{
    return static_cast<int>(protocodus::dsp::math::Lround(chordGatherSeconds * sampleRate));
}

int Performer::fingerLookaheadSamples(double sampleRate) noexcept
{
    return static_cast<int>(protocodus::dsp::math::Lround(AcustraEngine::fingerLookaheadSeconds * sampleRate));
}

Performer::Performer() noexcept
{
    conventionalPitchBendRanges_.fill(2.0f);
    portamentoSources_.fill(-1);
}

void Performer::prepare(double sampleRate, int maximumBlockSize)
{
    rawPitchWheels_.fill(0.0f);
    portamentoSwitches_.fill(false);
    portamentoSources_.fill(-1);
    rpnStates_.fill(RpnState {});
    vibratoChannel_ = 0;
    keyswitchSustain_ = false;
    keyswitchDampKeys_ = 0u;
    engine_.prepare(sampleRate, maximumBlockSize);
    engine_.setSustainHold(panelSustainHold_);
    engine_.setDampHold(panelDampHold_);
    // The engine's own rate, which it sanitised: the strum rest and the
    // gathering window then keep time with it at any rate a host passes.
    sampleRate_ = engine_.sampleRate();
    processedSamples_ = 0;
    lastStrokeSample_ = -1;
    nextUpstroke_ = false;
    lastStrokeUpstroke_ = false;
    strokeMode_ = StrokeMode::Automatic;
    clearKeys(0);
    heldCount_ = 0;
    droppedEvents_ = 0;
    gatherWindow_ = gatherWindowSamples(sampleRate_);
    lookaheadWindow_ = fingerLookaheadSamples(sampleRate_);
    engine_.setLowerZoneMemberCount(lowerZoneMemberCount_);
    // The engine keeps host tuning but starts every playing wheel at zero.
    for (int channel = 1; channel <= 16; ++channel)
        refreshPitchBend(channel);
}

void Performer::setParameters(const EngineParameters& parameters) noexcept
{
    engine_.setParameters(parameters);
    pickTechnique_ = parameters.picking == PickingTechnique::Pick;
    fingerTechnique_ = parameters.picking == PickingTechnique::Finger;
}

void Performer::setSustainHold(bool hold) noexcept
{
    panelSustainHold_ = hold;
    engine_.setSustainHold(panelSustainHold_ || keyswitchSustain_);
    updatePendingSustain();
}

void Performer::setKeyswitchSustain(bool hold) noexcept
{
    keyswitchSustain_ = hold;
    engine_.setSustainHold(panelSustainHold_ || keyswitchSustain_);
    updatePendingSustain();
}

void Performer::setDampHold(bool hold) noexcept
{
    panelDampHold_ = hold;
    engine_.setDampHold(panelDampHold_ || keyswitchDampKeys_ != 0u);
}

void Performer::setKeyswitchDamp(bool hold) noexcept
{
    setDampKeys(hold ? (keyswitchDampKeys_ | frontEndDampKey) : 0u);
}

void Performer::setDampKeys(std::uint32_t keys) noexcept
{
    keyswitchDampKeys_ = keys;
    engine_.setDampHold(panelDampHold_ || keyswitchDampKeys_ != 0u);
}

bool Performer::isSustainActive() const noexcept
{
    for (int channel = 1; channel <= 16; ++channel)
        if (engine_.sustainHolds(channel))
            return true;
    return false;
}

void Performer::setTempoBpm(double bpm) noexcept
{
    engine_.setTempoBpm(bpm);
    tempoBpm_ = engine_.tempoBpm();
}

void Performer::handleTempoEvent(int eventSample, double bpm) noexcept
{
    if (groupedSample_ >= 0 && eventSample != groupedSample_)
        flushNoteGroup();
    renderTo(eventSample);
    groupedSample_ = eventSample;
    engine_.setTempoBpm(bpm);
    tempoBpm_ = engine_.tempoBpm();
}

void Performer::setTempoBpmAt(int sampleOffset, double bpm) noexcept
{
    if (left_ == nullptr || right_ == nullptr)
    {
        setTempoBpm(bpm);
        return;
    }
    const int sample = std::max(renderedTo_, std::clamp(sampleOffset, 0, blockSamples_));
    if (direct_)
    {
        handleTempoEvent(sample, bpm);
        return;
    }
    if (heldCount_ == heldEventCapacity && ! evictContinuousHeldEvent())
    {
        ++droppedEvents_;
        return;
    }
    HeldEvent tempoEvent {};
    tempoEvent.due = processedSamples_ + sample;
    tempoEvent.tempo = true;
    tempoEvent.tempoBpm = bpm;
    // MIDI is delayed while gathering, but host tempo remains at its real
    // sample. Insert by due time in the same bounded allocation-free queue.
    int index = heldCount_++;
    while (index > 0 && held_[static_cast<std::size_t>(index - 1)].due > tempoEvent.due)
    {
        held_[static_cast<std::size_t>(index)] = held_[static_cast<std::size_t>(index - 1)];
        --index;
    }
    held_[static_cast<std::size_t>(index)] = tempoEvent;
}

void Performer::setMasterTuneCents(float cents) noexcept
{
    engine_.setMasterTuneCents(cents);
}

void Performer::reset() noexcept
{
    rawPitchWheels_.fill(0.0f);
    portamentoSwitches_.fill(false);
    portamentoSources_.fill(-1);
    rpnStates_.fill(RpnState {});
    vibratoChannel_ = 0;
    keyswitchSustain_ = false;
    keyswitchDampKeys_ = 0u;
    engine_.reset();
    engine_.setSustainHold(panelSustainHold_);
    engine_.setDampHold(panelDampHold_);
    lastStrokeSample_ = -1;
    nextUpstroke_ = false;
    lastStrokeUpstroke_ = false;
    strokeMode_ = StrokeMode::Automatic;
    clearKeys(0);
    for (int channel = 1; channel <= 16; ++channel)
        refreshPitchBend(channel);
    heldCount_ = 0;
    // A reset inside a block also drops that sample's pending notes.
    pendingNoteOnCount_ = 0;
    pendingNoteOffCount_ = 0;
}

void Performer::beginBlock(float* left, float* right,
                           const AcustraEngine::OutputBuses& buses,
                           int numSamples) noexcept
{
    left_ = left;
    right_ = right;
    buses_ = buses;
    blockSamples_ = std::max(0, numSamples);
    renderedTo_ = 0;
    groupedSample_ = -1;
    pendingNoteOnCount_ = 0;
    pendingNoteOffCount_ = 0;
    strumRequestCount_ = 0;

    // Without gathering, and nothing left held from when it was on, events
    // play as they arrive; otherwise they queue (see endBlock).
    direct_ = holdSamples() == 0 && heldCount_ == 0;
    // Switched off (or one of two holds switched off) with events still
    // held: they are due no later than what arrives from here on, in
    // order, ahead of it.
    const auto latestDue = processedSamples_ + holdSamples();
    if (! direct_)
        for (int index = 0; index < heldCount_; ++index)
            held_[static_cast<std::size_t>(index)].due = std::min(
                held_[static_cast<std::size_t>(index)].due, latestDue);
}

void Performer::handleMidi(int sampleOffset, const std::uint8_t* data,
                           int size, bool independentFret) noexcept
{
    if (data == nullptr)
        size = 0;
    const int sample = std::clamp(sampleOffset, 0, blockSamples_);
    // Only channel messages of one to three bytes reach dispatchMidiData,
    // on either path.
    if (size < 1 || size > 3)
        return;
    if (direct_)
    {
        static_cast<void>(handleEvent(sample, data, size, independentFret));
        return;
    }

    if (! dispatchable(data, size))
        return;
    // A full queue loses its oldest continuous gesture, whose later value
    // supersedes it, so the newest value of a wheel or a bend is the one
    // that survives; it never loses a message that starts or ends a note
    // (a dropped key-up would leave its string held for ever), unless the
    // whole queue is such messages (see heldEventCapacity).
    if (heldCount_ == heldEventCapacity && ! evictContinuousHeldEvent())
    {
        ++droppedEvents_;
        return;
    }
    auto& held = held_[static_cast<std::size_t>(heldCount_++)];
    held.due = processedSamples_ + sample + holdSamples();
    held.size = size;
    std::copy_n(data, size, held.bytes.begin());
    held.gathered = false;
    held.independentFret = independentFret;
    held.fresh = fingerLookahead_ && size >= 3
        && (static_cast<unsigned>(data[0]) & 0xf0u) == 0x90u && (data[2] & 0x7fu) != 0u;
    held.tempo = false;
}

bool Performer::evictContinuousHeldEvent() noexcept
{
    for (int index = 0; index < heldCount_; ++index)
    {
        const auto& held = held_[static_cast<std::size_t>(index)];
        if (held.tempo || held.gathered
            || ! continuousMessage(held.bytes.data(), held.size))
            continue;
        std::move(held_.begin() + index + 1, held_.begin() + heldCount_,
                  held_.begin() + index);
        --heldCount_;
        ++droppedEvents_;
        return true;
    }
    return false;
}

void Performer::endBlockAt(int sampleOffset) noexcept
{
    blockSamples_ = std::max(renderedTo_, std::clamp(sampleOffset, 0, blockSamples_));
    endBlock();
}

void Performer::endBlock() noexcept
{
    if (! direct_)
    {
        anticipateHeldNotes();
        // Gather Chords: a hand's chord reaches the keys spread over the
        // gathering window (see chordGatherSeconds), in whatever order the
        // fingers land. The allocator can only fret it as a guitarist would
        // if it sees the whole chord as one wrist event, as it does a
        // sequencer's same-sample chord, so every event is held back by the
        // window; a Note On that comes due takes along the Note Ons its
        // channel received within the window after it. The group then
        // sounds, voiced and strummed (see flushNoteGroup), at the first
        // key's time plus the window, which is the latency the host is told.
        // A key repeated inside the window, or a controller that changes how
        // notes are allocated, ends the chord. String-per-channel
        // controllers already say how each note is played, so they pass
        // through in time without gathering.
        const auto blockEnd = processedSamples_ + blockSamples_;
        int next = 0;
        for (; next < heldCount_
               && held_[static_cast<std::size_t>(next)].due < blockEnd; ++next)
        {
            const auto& held = held_[static_cast<std::size_t>(next)];
            if (held.gathered)
                continue;
            if (held.tempo)
            {
                handleTempoEvent(static_cast<int>(std::max<std::int64_t>(
                    0, held.due - processedSamples_)), held.tempoBpm);
                continue;
            }
            const bool joined = handleEvent(
                static_cast<int>(std::max<std::int64_t>(
                    0, held.due - processedSamples_)),
                held.bytes.data(), held.size, held.independentFret);
            // An MPE member channel's notes are allocated one at a time
            // (planChord is inert there) and its CC74, pressure and bend
            // precede each note: gathering would pull a note ahead of them.
            if (joined && gatherChords_ && ! engine_.isStringPerChannelMode()
                && ! isLowerZoneMember(static_cast<int>(held.bytes[0] & 0x0fu) + 1))
                gatherChord(next);
        }
        int kept = 0;
        for (int index = next; index < heldCount_; ++index)
            if (! held_[static_cast<std::size_t>(index)].gathered)
                held_[static_cast<std::size_t>(kept++)]
                    = held_[static_cast<std::size_t>(index)];
        heldCount_ = kept;
    }

    flushNoteGroup();
    renderTo(blockSamples_);
    processedSamples_ += blockSamples_;
    left_ = right_ = nullptr;
    buses_ = {};
    blockSamples_ = 0;
}

void Performer::renderTo(int sample) noexcept
{
    if (sample <= renderedTo_)
        return;
    const auto at = [this] (float* bus)
    {
        return bus != nullptr ? bus + renderedTo_ : nullptr;
    };
    engine_.process(left_ + renderedTo_, right_ + renderedTo_,
                    AcustraEngine::OutputBuses { at(buses_.piezo) },
                    sample - renderedTo_);
    renderedTo_ = sample;
}

// Hosts may store simultaneous chord members in any insertion order. A
// physical six-string allocator must see one canonical wrist event, or the
// same MIDI chord can land on different strings in different hosts.
void Performer::flushNoteGroup() noexcept
{
    if (pendingNoteOnCount_ > 0)
        flushStroke(strokeMode_ == StrokeMode::Keys ? StrokeMode::Automatic
                                                    : strokeMode_,
                    false, false);
    const int strumCount = strumRequestCount_;
    strumRequestCount_ = 0;
    if (strumCount > 1)
        std::sort(strumRequests_.begin(), strumRequests_.begin() + strumCount,
                  [this](const StrumRequest& left, const StrumRequest& right)
                  {
                      return strumScopeKey(left.channel)
                           < strumScopeKey(right.channel);
                  });
    for (int index = 0; index < strumCount; ++index)
    {
        const auto request = strumRequests_[static_cast<std::size_t>(index)];
        collectStrum(request);
        flushStroke(request.direction, true, inMpeZone(request.channel));
    }

    // Resolve a zero-duration Note On/Off at one sample in the same direction
    // regardless of insertion order. The On must establish ownership before
    // the Off can release it.
    std::sort(pendingNoteOffs_.begin(),
              pendingNoteOffs_.begin() + pendingNoteOffCount_,
              [](const PendingNoteOff& left, const PendingNoteOff& right)
              {
                  return left.note != right.note ? left.note > right.note
                                                 : left.channel < right.channel;
              });
    for (int index = 0; index < pendingNoteOffCount_; ++index)
        sendNoteOff(pendingNoteOffs_[static_cast<std::size_t>(index)]);
    pendingNoteOffCount_ = 0;
}

void Performer::flushStroke(StrokeMode strokeMode, bool strumKey,
                            bool mpeZoneStrum) noexcept
{
    if (pendingNoteOnCount_ == 0)
        return;
    std::sort(pendingNoteOns_.begin(),
              pendingNoteOns_.begin() + pendingNoteOnCount_,
              [](const PendingNoteOn& left, const PendingNoteOn& right)
              {
                  return left.note != right.note ? left.note > right.note
                                                 : left.channel < right.channel;
              });
    // Three or more notes on one sample are a chord nobody can play at once:
    // a strum reaches its strings one after another, low to high on a
    // downstroke and back on the return, and so does a pick's stroke across
    // two. Fingers can pluck two, three or four strings independently (below).
    // A strum within a dotted eighth of
    // the last (strumAlternationBeats) is that return and alternates; after
    // a longer gap the hand starts over with a downstroke, unless a
    // keyswitch has latched a direction (StrokeMode).
    const bool oneChannel = std::all_of(
        pendingNoteOns_.begin(), pendingNoteOns_.begin() + pendingNoteOnCount_,
        [&](const PendingNoteOn& note)
        { return note.channel == pendingNoteOns_[0].channel; });
    // Form the shape before timing the stroke: pitch order can cross string
    // order (C4 on G5, G4 on B8, E4 on open E), and a skipped string still
    // takes the pick one spacing to cross.
    if (pendingNoteOnCount_ >= 2 && oneChannel)
    {
        std::array<int, AcustraEngine::stringCount> chord {};
        int chordCount = 0;
        for (int index = 0; index < pendingNoteOnCount_; ++index)
        {
            const auto& note = pendingNoteOns_[static_cast<std::size_t>(index)];
            // A shape counts physical pitches, not MIDI messages. Extra
            // owners or unreachable keys must not turn a playable shape
            // into an oversized group that loses its string assignment.
            if (!engine_.canSound(note.note, note.channel)
                || (index > 0 && note.note
                    == pendingNoteOns_[static_cast<std::size_t>(index - 1)].note))
                continue;
            if (chordCount == AcustraEngine::stringCount)
            {
                ++chordCount;
                break;
            }
            chord[static_cast<std::size_t>(chordCount++)] = note.note;
        }
        if (chordCount >= 2 && chordCount <= AcustraEngine::stringCount)
            engine_.planChord(chord.data(), chordCount,
                              pendingNoteOns_[0].channel);
    }
    // Only notes the tuning can sound make a stroke: a note no string
    // reaches neither times it (below) nor turns one or two notes into one.
    int soundingNotes = 0;
    if (pendingNoteOnCount_ >= 2 && (oneChannel || mpeZoneStrum))
        for (int index = 0; index < pendingNoteOnCount_; ++index)
        {
            const auto& note = pendingNoteOns_[static_cast<std::size_t>(index)];
            // Duplicate MIDI owners share one physical string; two pitches
            // do not become a three-string stroke because one key repeats.
            if (index > 0
                && note.note == pendingNoteOns_[static_cast<std::size_t>(index - 1)].note
                && note.channel == pendingNoteOns_[static_cast<std::size_t>(index - 1)].channel)
                continue;
            soundingNotes += engine_.canSound(note.note, note.channel) ? 1 : 0;
        }
    // A plectrum reaches one of two strings before the other: of GuitarSet's
    // 1,526 picked two-string groups on adjacent strings
    // (Tools/MeasureTwoStringStrokes.py) 5% sound within 2 ms of each other,
    // the strings a median 13.0 ms apart and 61% low string first. Fingers
    // have a separate bounded pair timing rule; the thumb keeps its timing.
    // This group is simultaneous MIDI or a chord explicitly owned by Gather
    // Chords. With gathering off, distinct event timestamps never join it.
    const bool fingerPair = soundingNotes == 2 && fingerTechnique_
        && strokeMode == StrokeMode::Automatic
        && engine_.performanceRealism().fingerPairs;
    // A latched direction overrides the technique's independent two-finger
    // pluck too: the rear-panel Down/Up modes promise swept chords. Keep
    // ordinary Finger/Thumb singles as plucks; explicit F0/F#0 single-key
    // strokes receive their direction in pickedStroke below.
    const bool forcedDirection = strokeMode == StrokeMode::Down
                              || strokeMode == StrokeMode::Up;
    bool strum = soundingNotes >= 3 || fingerPair || (forcedDirection && soundingNotes == 2)
        || (soundingNotes == 2 && pickTechnique_
            && engine_.performanceRealism().twoStringStrokes);
    // The rest is measured between the strokes' own samples, so no block
    // size can move it. groupedSample_ is still this group's sample
    // wherever it is flushed (handleEvent, endBlock).
    // A group stamped behind the rendered position (an offset that
    // decreased within the block) plays at that position, so its
    // interval is measured from there, never backwards.
    const auto strokeSample = processedSamples_
        + static_cast<std::int64_t>(std::max(std::max(0, groupedSample_), renderedTo_));
    const auto interval = lastStrokeSample_ < 0 ? std::int64_t { 0 }
                                                : strokeSample - lastStrokeSample_;
    const double alternationSeconds = std::min(
        strumRestSeconds, strumAlternationBeats * 60.0 / tempoBpm_);
    const bool restarted = lastStrokeSample_ < 0
        || interval > static_cast<std::int64_t>(alternationSeconds * sampleRate_);
    // Under Pick one hand makes every stroke, and no hand makes two within
    // the chord window: notes that close to its last stroke continue it.
    const bool pickHand = pickTechnique_
        && engine_.performanceRealism().alternatePicking;
    const bool continuedStroke = pickHand && lastStrokeSample_ >= 0
        && interval <= static_cast<std::int64_t>(gatherWindow_);
    // Under Finger, with no direction latched, the thumb and fingers pluck a
    // pair or chord of three or four strings independently: nothing sweeps
    // across it. It neither takes nor moves the strumming hand's alternation.
    bool pinch = false;
    // The strings inside a swept stroke that the chord leaves out: the pick
    // crosses them under the fretting hand that mutes them (muteStroke).
    std::array<int, AcustraEngine::stringCount> mutedDelay {};
    mutedDelay.fill(-1);
    unsigned mutedOwners = 0u;
    float strokeVelocity = 0.0f;
    if (strum)
    {
        // The stroke is timed by the strings it reaches: a note the tuning
        // cannot sound takes no place in it and no part in its speed.
        std::array<bool, sampleGroupCapacity> sounds {};
        std::array<int, sampleGroupCapacity> strings {};
        std::array<bool, AcustraEngine::stringCount> onString {};
        bool completePlan = true;
        int firstString = AcustraEngine::stringCount;
        int lastString = -1;
        int sounding = 0;
        float meanVelocity = 0.0f;
        for (int index = 0; index < pendingNoteOnCount_; ++index)
        {
            const auto& note = pendingNoteOns_[static_cast<std::size_t>(index)];
            sounds[static_cast<std::size_t>(index)]
                = engine_.canSound(note.note, note.channel);
            if (sounds[static_cast<std::size_t>(index)])
            {
                meanVelocity += note.velocity;
                ++sounding;
                const int string = engine_.plannedString(note.note, note.channel);
                strings[static_cast<std::size_t>(index)] = string;
                completePlan &= string >= 0;
                if (string >= 0)
                {
                    firstString = std::min(firstString, string);
                    lastString = std::max(lastString, string);
                    onString[static_cast<std::size_t>(string)] = true;
                }
            }
        }
        if (sounding > 0)
            meanVelocity /= static_cast<float>(sounding);
        const auto chordStrings = static_cast<int>(
            std::count(onString.begin(), onString.end(), true));
        pinch = fingerTechnique_ && strokeMode == StrokeMode::Automatic && completePlan
            && ((engine_.performanceRealism().fingerChords
                 && chordStrings >= 3 && chordStrings <= 4)
                || (fingerPair && chordStrings == 2));
        if (pinch)
        {
            // A pair draws one signed separation; a larger chord draws once
            // per string from the highest down. Duplicated keys share their
            // string's moment; the earliest finger sounds now.
            std::array<int, AcustraEngine::stringCount> lag {};
            int earliest = std::numeric_limits<int>::max();
            const int pairSeparation = fingerPair && chordStrings == 2
                ? engine_.fingerPairSeparationSamples() : 0;
            for (int string = AcustraEngine::stringCount - 1, rank = 0; string >= 0; --string)
                if (onString[static_cast<std::size_t>(string)])
                {
                    lag[static_cast<std::size_t>(string)] = fingerPair && chordStrings == 2
                        ? (rank++ == 0 ? 0 : pairSeparation)
                        : engine_.fingerChordOffsetSamples(rank++, chordStrings);
                    earliest = std::min(earliest, lag[static_cast<std::size_t>(string)]);
                }
            for (int index = 0; index < pendingNoteOnCount_; ++index)
            {
                auto& note = pendingNoteOns_[static_cast<std::size_t>(index)];
                note.pluckDelay = sounds[static_cast<std::size_t>(index)]
                    ? lag[static_cast<std::size_t>(strings[static_cast<std::size_t>(index)])] - earliest
                    : 0;
            }
        }
        else if (!fingerPair)
        {
            if (continuedStroke)
                nextUpstroke_ = lastStrokeUpstroke_;
            else if (restarted)
                nextUpstroke_ = false;
            if (strokeMode != StrokeMode::Automatic)
                nextUpstroke_ = strokeMode == StrokeMode::Up;
            lastStrokeSample_ = strokeSample;
            // A complete fretted shape gives the physical string indices. A
            // larger group or a controller-owned layout has no complete plan:
            // keep its existing note-by-note behaviour.
            // Duplicated keys share one string's place while noteOn retains its
            // ownership/re-pluck handling. The first reached string starts now.
            const int plannedSpan = completePlan
                ? engine_.strumDelaySamples(lastString - firstString, meanVelocity,
                                            lastString - firstString) : 0;
            int strokeSpan = 0;
            for (int index = 0, reached = 0; index < pendingNoteOnCount_; ++index)
            {
                auto& note = pendingNoteOns_[static_cast<std::size_t>(index)];
                if (!sounds[static_cast<std::size_t>(index)])
                {
                    note.pluckDelay = 0;
                    continue;
                }
                const int string = strings[static_cast<std::size_t>(index)];
                const int rank = completePlan
                    ? (nextUpstroke_ ? lastString - string : string - firstString)
                    : (nextUpstroke_ ? reached : sounding - 1 - reached);
                ++reached;
                note.pluckDelay = completePlan
                    ? curvedStrumDelay(string, firstString, lastString,
                                       nextUpstroke_, plannedSpan)
                    : engine_.strumDelaySamples(rank, meanVelocity, sounding - 1);
                strokeSpan = std::max(strokeSpan, note.pluckDelay);
            }
            if (completePlan && engine_.performanceRealism().mutedStrings)
            {
                for (int string = firstString; string <= lastString; ++string)
                    if (onString[static_cast<std::size_t>(string)])
                        mutedOwners |= 1u << string;
                    else
                        mutedDelay[static_cast<std::size_t>(string)] = curvedStrumDelay(
                            string, firstString, lastString, nextUpstroke_, plannedSpan);
            }
            strokeVelocity = meanVelocity;
            const int repeatInterval = restarted || continuedStroke
                ? 0 : static_cast<int>(interval);
            // The strings the pick enters and leaves the chord on, struck more
            // lightly than those between them; a pair has none between.
            const bool edges = completePlan && chordStrings >= 3;
            engine_.beginStrum(strokeSpan, repeatInterval, nextUpstroke_,
                               edges ? (nextUpstroke_ ? lastString : firstString) : -1,
                               edges ? (nextUpstroke_ ? firstString : lastString) : -1);
            // The pick meets each string at a moment of its own about the
            // sweep (strumScatterSamples). That is a time, which the
            // stroke's speed draw does not scale, so it enters the places
            // noteOn and muteStroke scale by that draw divided by it. The
            // earliest string, which can now be any the stroke reaches,
            // sounds at the note-on, and no string is taken past the next
            // stroke's predicted start, which the speed draw keeps clear.
            // Six draws a stroke, one per string, whatever the chord.
            if (completePlan && engine_.performanceRealism().strumScatter)
            {
                std::array<float, AcustraEngine::stringCount> scatter {};
                for (auto& draw : scatter)
                    draw = engine_.strumScatterSamples();
                const float scale = engine_.strumSpeedScale();
                if (scale > 0.0f)
                {
                    std::array<float, AcustraEngine::stringCount> place {};
                    float earliest = std::numeric_limits<float>::max();
                    for (int string = firstString; string <= lastString; ++string)
                    {
                        const auto slot = static_cast<std::size_t>(string);
                        if (!onString[slot] && mutedDelay[slot] < 0)
                            continue;
                        place[slot] = static_cast<float>(curvedStrumDelay(
                                          string, firstString, lastString,
                                          nextUpstroke_, plannedSpan))
                            + scatter[slot] / scale;
                        earliest = std::min(earliest, place[slot]);
                    }
                    const float latest = repeatInterval > 0
                        ? static_cast<float>(repeatInterval - 1) / scale
                        : std::numeric_limits<float>::max();
                    const auto scattered = [&](int string)
                    {
                        return static_cast<int>(protocodus::dsp::math::Lround(std::min(
                            place[static_cast<std::size_t>(string)] - earliest, latest)));
                    };
                    for (int index = 0; index < pendingNoteOnCount_; ++index)
                        if (sounds[static_cast<std::size_t>(index)])
                            pendingNoteOns_[static_cast<std::size_t>(index)].pluckDelay
                                = scattered(strings[static_cast<std::size_t>(index)]);
                    for (int string = firstString + 1; string < lastString; ++string)
                        if (mutedDelay[static_cast<std::size_t>(string)] >= 0)
                            mutedDelay[static_cast<std::size_t>(string)] = scattered(string);
                }
            }
            lastStrokeUpstroke_ = nextUpstroke_;
            nextUpstroke_ = ! nextUpstroke_;
        }
        // A controller-owned or otherwise unplanned pair keeps its original
        // simultaneous scheduling; only a complete ordinary hand gets timing.
        if (fingerPair && !pinch)
            strum = false;
    }
    // Under Pick, a group that is not a strum is one plectrum stroke: down
    // after a rest, the hand's return within the alternation window, and the
    // same stroke still travelling within the chord window of the last.
    // An explicit strum key also names the direction of a one-string stroke,
    // under every technique and independently of automatic-picking realism.
    const bool pickedStroke = !strum
        && (pickHand || strumKey || (pickTechnique_ && forcedDirection))
        && pendingNoteOnCount_ > 0;
    bool pickedUpstroke = continuedStroke ? lastStrokeUpstroke_
                        : !restarted && nextUpstroke_;
    if (strokeMode != StrokeMode::Automatic)
        pickedUpstroke = strokeMode == StrokeMode::Up;
    bool plucked = false;
    for (int index = 0; index < pendingNoteOnCount_; ++index)
    {
        const auto& note = pendingNoteOns_[static_cast<std::size_t>(index)];
        const bool unambiguous = oneChannel
            ? pendingNoteOnCount_ == 1
            : std::count_if(pendingNoteOns_.begin(),
                            pendingNoteOns_.begin() + pendingNoteOnCount_,
                            [&](const PendingNoteOn& other)
                            { return other.channel == note.channel; }) == 1;
        plucked |= playNote(note.note, note.velocity, note.channel,
                            strum ? note.pluckDelay : 0, strum && !pinch, unambiguous,
                            pickedStroke && pickedUpstroke);
        if (note.restruck)
            engine_.noteOff(note.note, note.channel);
    }
    for (int string = 0; string < AcustraEngine::stringCount; ++string)
        if (mutedDelay[static_cast<std::size_t>(string)] >= 0)
            engine_.muteStroke(string, mutedDelay[static_cast<std::size_t>(string)],
                               strokeVelocity, pendingNoteOns_[0].channel, mutedOwners);
    // A connected transition is the fretting hand's, not a stroke.
    if (pickedStroke && plucked)
    {
        if (!continuedStroke)
        {
            lastStrokeUpstroke_ = pickedUpstroke;
            nextUpstroke_ = !pickedUpstroke;
        }
        lastStrokeSample_ = strokeSample;
    }
    pendingNoteOnCount_ = 0;
}

void Performer::sendNoteOff(const PendingNoteOff& note) noexcept
{
    if (note.initiallyUnheld)
    {
        // The engine processes this group's presses before its releases.
        // Match the fret to the key-up even when the host listed it first.
        auto& fret = frets_[static_cast<std::size_t>(note.channel - 1)][static_cast<std::size_t>(note.note)];
        if (fret.holds > 0) --fret.holds;
        if (fret.silent > 0) --fret.silent;
    }
    if (note.pedalMoved)
        engine_.noteOffWithVelocity(note.note, note.channel,
                                    note.sustained, note.releaseVelocity,
                                    note.pedalReleased);
    else
        engine_.noteOffWithVelocity(note.note, note.channel,
                                    note.releaseVelocity);
}

// A key-up waits for the Note Ons of its sample, but a member's string holds
// the bend it was lifted at while it is let go (freezeMemberPitchBend). A
// bend, or a reset of the controllers, that follows the key-up on its sample
// is the controller sending the member home after the key, as MPE controllers
// do, so the key-ups it reaches are let go first, in the order they came.
// One that pairs with a Note On of its sample stays behind it.
void Performer::releaseMemberKeysBeforeBend(int controllerChannel) noexcept
{
    int kept = 0;
    for (int index = 0; index < pendingNoteOffCount_; ++index)
    {
        const auto off = pendingNoteOffs_[static_cast<std::size_t>(index)];
        const bool downNow = frets_[static_cast<std::size_t>(off.channel - 1)]
                                   [static_cast<std::size_t>(off.note)].holds != 0;
        const bool pairedStrum = downNow && std::any_of(
            strumRequests_.begin(), strumRequests_.begin() + strumRequestCount_,
            [this, &off](const StrumRequest& request)
            { return inStrumScope(request.channel, off.channel); });
        const bool pairedOn = pairedStrum || std::any_of(pendingNoteOns_.begin(),
            pendingNoteOns_.begin() + pendingNoteOnCount_,
            [&off](const PendingNoteOn& on)
            { return on.note == off.note && on.channel == off.channel; });
        if (pairedOn || !isLowerZoneMember(off.channel)
            || !channelIsInControllerScope(controllerChannel, off.channel))
            pendingNoteOffs_[static_cast<std::size_t>(kept++)] = off;
        else
            sendNoteOff(off);
    }
    pendingNoteOffCount_ = kept;
}

// A strum key strikes every key held in its scope (the MPE lower zone, or its
// own MIDI channel outside it), at its own velocity.
void Performer::collectStrum(const StrumRequest& request) noexcept
{
    for (int channel = 1; channel <= 16; ++channel)
    {
        if (!inStrumScope(request.channel, channel))
            continue;
        for (int note = 0; note < 128; ++note)
        {
            auto& fret = frets_[static_cast<std::size_t>(channel - 1)][static_cast<std::size_t>(note)];
            if (fret.holds == 0 || pendingNoteOnCount_ == sampleGroupCapacity)
                continue;
            const bool wasSilent = fret.silent == fret.holds;
            if (wasSilent) --fret.silent;
            pendingNoteOns_[static_cast<std::size_t>(pendingNoteOnCount_++)]
                = { note, channel, request.velocity, 0,
                    !wasSilent && engine_.heldString(note, channel) >= 0 };
        }
    }
}

// Zero clears every channel. A held G#-1 is one of the channel's keys, so
// All Notes Off, All Sound Off and a zone change let it go too.
void Performer::clearKeys(int midiChannel) noexcept
{
    std::uint32_t dampKeys = keyswitchDampKeys_;
    for (int channel = 1; channel <= 16; ++channel)
        if (midiChannel == 0 || channel == midiChannel)
        {
            frets_[static_cast<std::size_t>(channel - 1)] = {};
            dampKeys &= ~(1u << (channel - 1));
        }
    if (midiChannel == 0)
        strumRequestCount_ = 0;
    if (dampKeys != keyswitchDampKeys_)
        setDampKeys(dampKeys);
}

// Renders up to the event, then groups it with the other Note Ons and Offs
// of its sample or dispatches it. Returns true when a Note On joined the
// group at its sample.
bool Performer::handleEvent(int eventSample, const std::uint8_t* data,
                            int size, bool independentFret) noexcept
{
    if (groupedSample_ >= 0 && eventSample != groupedSample_)
        flushNoteGroup();
    renderTo(eventSample);
    groupedSample_ = eventSample;

    const auto status = size > 0 ? static_cast<unsigned>(data[0]) & 0xf0u : 0u;
    const int midiChannel = size > 0 ? static_cast<int>(data[0] & 0x0fu) + 1 : 1;
    const bool positiveNoteOn = status == 0x90u && size >= 3
        && (data[2] & 0x7fu) != 0u;
    const bool noteOff = size >= 2
        && (status == 0x80u
            || (status == 0x90u && size >= 3 && (data[2] & 0x7fu) == 0u));
    const int key = size >= 2 ? static_cast<int>(data[1] & 0x7fu) : 0;
    if ((positiveNoteOn || noteOff) && isNoiseKey(key))
    {
        if (positiveNoteOn)
            engine_.triggerGuitarNoise(noiseForKey(key),
                                       static_cast<float>(data[2] & 0x7fu) / 127.0f,
                                       midiChannel);
        return false;
    }
    if ((positiveNoteOn || noteOff) && isKeyswitch(key))
    {
        // A keyswitch is a controller: it acts
        // at once, ahead of its sample's Note Ons, on every channel, and
        // only Damp uses its key-up to lift the hand.
        if (key == keyswitchDamp)
        {
            const auto channelKey = 1u << (midiChannel - 1);
            setDampKeys(positiveNoteOn ? (keyswitchDampKeys_ | channelKey)
                                       : (keyswitchDampKeys_ & ~channelKey));
        }
        else if (positiveNoteOn)
        {
            const int note = key;
            if (note == keyswitchSustain || note == keyswitchUniversalSustain)
                setKeyswitchSustain(!keyswitchSustain_);
            else if (isStrumKey(note))
            {
                strokeMode_ = StrokeMode::Keys;
                const StrumRequest request {
                    note == keyswitchStrumDown ? StrokeMode::Down
                                               : StrokeMode::Up,
                    midiChannel,
                    static_cast<float>(data[2] & 0x7fu) / 127.0f
                };
                const int scope = strumScopeKey(midiChannel);
                int slot = 0;
                while (slot < strumRequestCount_
                       && strumScopeKey(strumRequests_[static_cast<std::size_t>(slot)].channel)
                              != scope)
                    ++slot;
                if (slot < strumRequestCount_)
                    strumRequests_[static_cast<std::size_t>(slot)] = request;
                else if (strumRequestCount_ < static_cast<int>(strumRequests_.size()))
                    strumRequests_[static_cast<std::size_t>(strumRequestCount_++)] = request;
                // Keys of this sample that came before it in its scope are
                // struck by it (collectStrum), not plucked on their own too.
                pendingNoteOnCount_ = static_cast<int>(std::remove_if(
                    pendingNoteOns_.begin(), pendingNoteOns_.begin() + pendingNoteOnCount_,
                    [this, midiChannel](const PendingNoteOn& pending)
                    {
                        if (!inStrumScope(midiChannel, pending.channel)) return false;
                        auto& fret = frets_[static_cast<std::size_t>(pending.channel - 1)]
                                           [static_cast<std::size_t>(pending.note)];
                        if (fret.silent < fret.holds) ++fret.silent;
                        return true;
                    })
                    - pendingNoteOns_.begin());
            }
            else
                strokeMode_ = note == keyswitchDownstroke ? StrokeMode::Down
                            : note == keyswitchUpstroke ? StrokeMode::Up
                                                        : StrokeMode::Automatic;
        }
        return false;
    }
    auto& fret = frets_[static_cast<std::size_t>(midiChannel - 1)][static_cast<std::size_t>(key)];
    if (positiveNoteOn && strokeMode_ == StrokeMode::Keys)
    {
        if (fret.holds == 0 || independentFret)
        {
            ++fret.holds;
            ++fret.silent;
        }
        return false;
    }
    const bool initiallyUnheld = fret.holds == 0;
    if (noteOff)
    {
        if (fret.holds > 0) --fret.holds;
        if (fret.silent > 0)
        {
            // Keep the sounding owner until the last physical input releases.
            --fret.silent;
            return false;
        }
    }
    if (positiveNoteOn)
    {
        if (pendingNoteOnCount_ < sampleGroupCapacity)
        {
            fret.strike(independentFret);
            pendingNoteOns_[static_cast<std::size_t>(pendingNoteOnCount_++)]
                = { static_cast<int>(data[1] & 0x7fu), midiChannel,
                    static_cast<float>(data[2] & 0x7fu) / 127.0f, 0 };
            return true;
        }
        ++droppedEvents_;
    }
    else if (noteOff && pendingNoteOffCount_ < sampleGroupCapacity)
    {
        // A key-up damps its note; its explicit release velocity sets the
        // hand's damping time and optional sound, never a new pluck.
        const bool hasReleaseVelocity = status == 0x80u && size >= 3
            && (data[2] & 0x7fu) != 0u;
        pendingNoteOffs_[static_cast<std::size_t>(pendingNoteOffCount_++)] = {
            static_cast<int>(data[1] & 0x7fu), midiChannel,
            engine_.sustainHolds(midiChannel), false, false,
            hasReleaseVelocity
                ? static_cast<float>(data[2] & 0x7fu) / 127.0f : -1.0f,
            initiallyUnheld
        };
    }
    else
    {
        // Every controller, All Notes/Sound Off (CC123/CC120) included, acts
        // at once, and so before its sample's Note Ons and Offs, which wait
        // for the sample to end (flushNoteGroup): whatever order a host
        // stored them in, a reset ends what was sounding and the notes that
        // start on its sample, a loop's first beat after it, still sound.
        // A key-up waits for its sample's Note Ons, but the pedal meets it
        // in the order the host sent them: one pressed after it does not
        // catch it, and one lifted after it lets it go, whatever the pedal
        // does next on this sample - unless another pedal still holds it (an
        // MPE member's key-up is held by its own pedal or the manager's).
        if (pendingNoteOffCount_ > 0
            && (status == 0xe0u
                || (status == 0xb0u && size >= 3 && (data[1] & 0x7fu) == 121u)))
            releaseMemberKeysBeforeBend(midiChannel);
        dispatchMidiData(data, size);
        if (status == 0xb0u && size >= 3
            && ((data[1] & 0x7fu) == 64u || (data[1] & 0x7fu) == 121u))
        {
            updatePendingSustain(midiChannel);
        }
    }
    return false;
}

void Performer::updatePendingSustain(int controllerChannel) noexcept
{
    for (int index = 0; index < pendingNoteOffCount_; ++index)
    {
        auto& off = pendingNoteOffs_[static_cast<std::size_t>(index)];
        if (controllerChannel != 0
            && !channelIsInControllerScope(controllerChannel, off.channel))
            continue;
        off.pedalMoved = true;
        off.pedalReleased = off.pedalReleased
            || (off.sustained && !engine_.sustainHolds(off.channel));
        off.sustained = off.sustained && engine_.sustainHolds(off.channel);
    }
}

// Finger Lookahead: every Note On queued this block is shown to the engine
// once, before any of the block plays, with the key-ups that come due no
// later than it on any channel, so the engine can tell a finger that will
// be free. Keyswitches, Keys mode (where a key only frets) and a connected
// articulation (CC65 on, or a CC84 queued ahead of it on its channel) are
// left to play as they always do.
void Performer::anticipateHeldNotes() noexcept
{
    for (int index = 0; index < heldCount_; ++index)
    {
        auto& held = held_[static_cast<std::size_t>(index)];
        if (! held.fresh)
            continue;
        held.fresh = false;
        const int note = static_cast<int>(held.bytes[1] & 0x7fu);
        const int channel = static_cast<int>(held.bytes[0] & 0x0fu) + 1;
        if (! fingerLookahead_ || isKeyswitch(note) || isNoiseKey(note)
            || strokeMode_ == StrokeMode::Keys
            || portamentoSwitches_[static_cast<std::size_t>(channel - 1)])
            continue;
        std::array<AcustraEngine::ReleasingKey, AcustraEngine::stringCount> releasing {};
        int releasingCount = 0;
        bool connected = false;
        for (int other = 0; other < heldCount_; ++other)
        {
            const auto& event = held_[static_cast<std::size_t>(other)];
            if (event.tempo || event.gathered || event.size < 3 || event.due > held.due
                || other == index)
                continue;
            const auto status = static_cast<unsigned>(event.bytes[0]) & 0xf0u;
            const int eventChannel = static_cast<int>(event.bytes[0] & 0x0fu) + 1;
            const int data1 = static_cast<int>(event.bytes[1] & 0x7fu);
            const int data2 = static_cast<int>(event.bytes[2] & 0x7fu);
            if (status == 0xb0u && eventChannel == channel && other < index
                && ((data1 == 65 && data2 >= 64) || data1 == 84))
                connected = true;
            // Only a string a key holds now can be freed.
            if ((status == 0x80u || (status == 0x90u && data2 == 0))
                && releasingCount < AcustraEngine::stringCount
                && engine_.heldString(data1, eventChannel) >= 0)
                releasing[static_cast<std::size_t>(releasingCount++)] = { data1, eventChannel };
        }
        if (connected)
            continue;
        engine_.anticipateNoteOn(note, channel,
                                 static_cast<int>(held.due - processedSamples_),
                                 releasing.data(), releasingCount);
    }
}

// A Note On that comes due takes along the Note Ons its channel received
// within the window after it (see endBlock).
void Performer::gatherChord(int first) noexcept
{
    const auto& lead = held_[static_cast<std::size_t>(first)];
    const int channel = static_cast<int>(lead.bytes[0] & 0x0fu) + 1;
    // Keys released on the channel inside the window. A later Note On of
    // one of them stays behind its key-up and ends the chord, as a repeated
    // key does: pulled ahead of it, the key-up (stray when the key's string
    // was already taken by another note) would release the new note while
    // its key is down.
    std::array<std::uint32_t, 4> released {};
    for (int index = first + 1; index < heldCount_; ++index)
    {
        auto& held = held_[static_cast<std::size_t>(index)];
        if (held.due > lead.due + gatherWindow_)
            return;
        if (held.gathered)
            continue;
        if (held.tempo)
            continue;
        const auto status = static_cast<unsigned>(held.bytes[0]) & 0xf0u;
        if (status == 0xb0u && held.size >= 3)
        {
            // Reset, sound/notes off, mono/poly and the RPNs that lay out an
            // MPE zone all change the allocation.
            switch (held.bytes[1] & 0x7fu)
            {
                case 6: case 38: case 65: case 84: case 96: case 97: case 98:
                case 99: case 100: case 101: case 120: case 121:
                case 123: case 124: case 125: case 126: case 127:
                    return;
                default:
                    continue;
            }
        }
        if (held.size < 3 || static_cast<int>(held.bytes[0] & 0x0fu) + 1 != channel)
            continue;
        const int note = static_cast<int>(held.bytes[1] & 0x7fu);
        // A keyswitch or a one-shot noise comes due on its own. Gathering
        // across it preserves both the chord and the separate event.
        if (isKeyswitch(note) || isNoiseKey(note))
            continue;
        const auto noteBit = 1u << (note % 32);
        auto& releasedWord = released[static_cast<std::size_t>(note / 32)];
        if (status == 0x80u || (status == 0x90u && (held.bytes[2] & 0x7fu) == 0u))
        {
            releasedWord |= noteBit;
            continue;
        }
        if (status != 0x90u)
            continue;
        if ((releasedWord & noteBit) != 0u)
            return;
        if (pendingNoteOnCount_ == sampleGroupCapacity
            || std::any_of(pendingNoteOns_.begin(),
                           pendingNoteOns_.begin() + pendingNoteOnCount_,
                           [&](const PendingNoteOn& pending)
                           {
                               return pending.note == note
                                   && pending.channel == channel;
                           }))
            return;
        pendingNoteOns_[static_cast<std::size_t>(pendingNoteOnCount_++)]
            = { note, channel, static_cast<float>(held.bytes[2] & 0x7fu) / 127.0f, 0 };
        // It never reaches handleEvent, which is where a key is noted as
        // held for the strum keys.
        frets_[static_cast<std::size_t>(channel - 1)][static_cast<std::size_t>(note)]
            .strike(held.independentFret);
        held.gathered = true;
    }
}

void Performer::dispatchMidiData(const std::uint8_t* data, int size) noexcept
{
    if (data == nullptr || size < 1)
        return;

    const auto kind = static_cast<unsigned>(data[0]) & 0xf0u;
    const int midiChannel = static_cast<int>(data[0] & 0x0fu) + 1;
    if (kind == 0x90u && size >= 3)
    {
        const auto note = static_cast<int>(data[1] & 0x7fu);
        if ((data[2] & 0x7fu) != 0u)
            playNote(note, static_cast<float>(data[2] & 0x7fu) / 127.0f,
                     midiChannel);
        else
            engine_.noteOff(note, midiChannel);
    }
    else if (kind == 0x80u && size >= 2)
    {
        const bool hasReleaseVelocity = size >= 3 && (data[2] & 0x7fu) != 0u;
        engine_.noteOffWithVelocity(static_cast<int>(data[1] & 0x7fu),
            midiChannel, hasReleaseVelocity
                ? static_cast<float>(data[2] & 0x7fu) / 127.0f : -1.0f);
    }
    else if (kind == 0xe0u && size >= 3)
    {
        const auto raw = static_cast<int>(data[1] & 0x7fu)
                       | (static_cast<int>(data[2] & 0x7fu) << 7);
        const float normalised = raw < 8192
            ? static_cast<float>(raw - 8192) / 8192.0f
            : static_cast<float>(raw - 8192) / 8191.0f;
        rawPitchWheels_[static_cast<std::size_t>(midiChannel - 1)] = normalised;
        refreshPitchBend(midiChannel);
    }
    else if (kind == 0xd0u && size >= 2)
    {
        // MPE channel pressure: the fretting hand's grip on this note's own
        // member channel. Forwarded unconditionally; the engine applies it
        // only on a channel the lower zone actually made a member (see
        // AcustraEngine::mpePressureFor), so it is inert without an MPE zone.
        engine_.setMpePressure(static_cast<float>(data[1] & 0x7fu) / 127.0f,
                               midiChannel);
    }
    else if (kind == 0xb0u && size >= 3)
    {
        const auto controller = data[1] & 0x7fu;
        const auto value = data[2] & 0x7fu;
        static_cast<void>(processRpnController(
            midiChannel, static_cast<int>(controller), static_cast<int>(value)));

        if (controller == 1u)
        {
            // The modulation wheel is the fretting hand's vibrato. Like the
            // bridge hand it is one gesture across the instrument rather than
            // a per-channel setting, and zero is an exact no-op.
            engine_.setVibrato(static_cast<float>(value) / 127.0f);
            vibratoChannel_ = midiChannel;
        }
        else if (controller == 2u)
        {
            // Bridge-hand pressure. It is a playing gesture rather than a
            // construction setting, so it stays a controller and the panel
            // keeps its ten controls. It is global to the instrument: one hand
            // rests across the strings, not per channel.
            engine_.setPalmMutePressure(static_cast<float>(value) / 127.0f);
        }
        else if (controller == 64u)
        {
            engine_.setSustainPedal(value >= 64u, midiChannel);
        }
        else if (controller == 65u)
        {
            const auto channel = static_cast<std::size_t>(midiChannel - 1);
            portamentoSwitches_[channel] = value >= 64u;
            if (!portamentoSwitches_[channel])
                portamentoSources_[channel] = -1;
        }
        else if (controller == 84u)
        {
            portamentoSources_[static_cast<std::size_t>(midiChannel - 1)]
                = static_cast<int>(value);
        }
        else if (controller == 74u)
        {
            // MPE Timbre: where this one note's own member channel met the
            // string. Forwarded unconditionally; the engine reads it only on a
            // lower-zone member channel, at that note's own pluck (see
            // AcustraEngine::initialisePluck), so it is inert without an MPE
            // zone.
            engine_.setMpeTimbre(static_cast<float>(value) / 127.0f, midiChannel);
        }
        else if (controller == 123u || controller >= 124u)
        {
            // MIDI 1.0's own Mono Mode On channel-mode message on the basic
            // channel: value is how many consecutive channels become
            // monophonic voices. M=6 is the standard spelling of "six
            // channels, one voice each", which is why it is the toggle here
            // -- not a message either Roland's GK or Fishman's TriplePlay is
            // documented to transmit (their own manuals describe only the
            // resulting one-string-per-channel layout, not a message that
            // requests it), so today nothing sends this on those rigs; a
            // future control surface or the host's own MIDI editor can. Any
            // other value, including 0, turns the mode back off.
            if (controller == 126u && midiChannel == 1)
                engine_.setStringPerChannelMode(
                    value == static_cast<unsigned>(AcustraEngine::stringCount));
            else if (controller == 127u && midiChannel == 1)
                engine_.setStringPerChannelMode(false);
            // All Notes Off itself, and the four channel-mode messages (Omni
            // Off/On, Mono, Poly), which MIDI 1.0 says also act as it.
            engine_.allNotesOff(midiChannel);
            for (int channel = 1; channel <= 16; ++channel)
                if (channelIsInControllerScope(midiChannel, channel))
                {
                    portamentoSources_[static_cast<std::size_t>(channel - 1)] = -1;
                    clearKeys(channel);
                }
        }
        else if (controller == 120u)
        {
            engine_.allSoundOff(midiChannel);
            for (int channel = 1; channel <= 16; ++channel)
                if (channelIsInControllerScope(midiChannel, channel))
                {
                    portamentoSources_[static_cast<std::size_t>(channel - 1)] = -1;
                    clearKeys(channel);
                }
        }
        else if (controller == 121u)
        {
            resetControllerScope(midiChannel);
        }
    }
}

bool Performer::playNote(int note, float velocity, int channel,
                          int delay, bool strumming,
                          bool unambiguousTransition, bool upstroke) noexcept
{
    const auto index = static_cast<std::size_t>(channel - 1);
    const int source = portamentoSources_[index];
    portamentoSources_[index] = -1;
    if (unambiguousTransition && portamentoSwitches_[index] && source >= 0
        && engine_.transitionNote(source, note, velocity, channel))
        return false;
    const bool sounds = engine_.canSound(note, channel);
    engine_.noteOn(note, velocity, channel, delay, strumming, upstroke);
    return sounds;
}

// RPN parsing follows MIDI 1.0 (and JUCE's MidiRPNDetector, which the
// plug-in used before this layer): CC101/100 select an RPN, CC99/98 an NRPN,
// CC6 sets the value's MSB and clears its LSB, CC38 sets the LSB; a value is
// delivered on every CC6 or CC38 once a parameter and an MSB are known.
bool Performer::processRpnController(int midiChannel, int controller,
                                     int value) noexcept
{
    if (midiChannel < 1 || midiChannel > 16)
        return false;
    auto& state = rpnStates_[static_cast<std::size_t>(midiChannel - 1)];
    const auto byte = static_cast<std::uint8_t>(value);
    switch (controller)
    {
        case 98: case 100:
            state.parameterLsb = byte;
            state.valueMsb = state.valueLsb = 0xff;
            state.nrpn = controller == 98;
            return false;
        case 99: case 101:
            state.parameterMsb = byte;
            state.valueMsb = state.valueLsb = 0xff;
            state.nrpn = controller == 99;
            return false;
        case 6:
            state.valueMsb = byte;
            state.valueLsb = 0xff;
            break;
        case 38:
            state.valueLsb = byte;
            break;
        default:
            return false;
    }
    if (state.parameterMsb >= 0x80 || state.parameterLsb >= 0x80
        || state.valueMsb >= 0x80 || state.nrpn)
        return false;

    const int parameterNumber = (state.parameterMsb << 7) + state.parameterLsb;
    const bool is14BitValue = state.valueLsb < 0x80;
    const int parsedValue = is14BitValue
        ? (state.valueMsb << 7) + state.valueLsb : state.valueMsb;

    const int wholeValue = is14BitValue ? parsedValue / 128 : parsedValue;
    if (parameterNumber == mpeZoneLayoutRpn && midiChannel == 1
        && wholeValue >= 0 && wholeValue <= 15)
    {
        setLowerZoneMemberCount(wholeValue);
        return true;
    }
    if (parameterNumber != 0)
        return false;

    const int cents = is14BitValue ? std::min(parsedValue % 128, 99) : 0;
    const float range = std::clamp(
        static_cast<float>(wholeValue) + 0.01f * static_cast<float>(cents),
        0.0f, 96.0f);
    if (lowerZoneMemberCount_ > 0 && midiChannel == 1)
    {
        lowerMasterPitchBendRange_ = range;
        for (int channel = 1; channel <= lowerZoneMemberCount_ + 1; ++channel)
            refreshPitchBend(channel);
    }
    else if (lowerZoneMemberCount_ > 0 && midiChannel >= 2
             && midiChannel <= lowerZoneMemberCount_ + 1)
    {
        lowerMemberPitchBendRange_ = range;
        for (int channel = 2; channel <= lowerZoneMemberCount_ + 1; ++channel)
            refreshPitchBend(channel);
    }
    else
    {
        conventionalPitchBendRanges_[static_cast<std::size_t>(midiChannel - 1)]
            = range;
        refreshPitchBend(midiChannel);
    }
    return true;
}

void Performer::setLowerZoneMemberCount(int memberCount) noexcept
{
    const int next = std::clamp(memberCount, 0, 15);
    if (next == lowerZoneMemberCount_)
    {
        if (next > 0)
        {
            lowerMasterPitchBendRange_ = 2.0f;
            lowerMemberPitchBendRange_ = 48.0f;
            for (int channel = 1; channel <= next + 1; ++channel)
                refreshPitchBend(channel);
        }
        return;
    }

    const int lastAffected = std::max(next, lowerZoneMemberCount_) + 1;
    for (int channel = 1; channel <= lastAffected; ++channel)
    {
        rawPitchWheels_[static_cast<std::size_t>(channel - 1)] = 0.0f;
        portamentoSwitches_[static_cast<std::size_t>(channel - 1)] = false;
        portamentoSources_[static_cast<std::size_t>(channel - 1)] = -1;
        rpnStates_[static_cast<std::size_t>(channel - 1)] = RpnState {};
        clearKeys(channel);
    }
    if (vibratoChannel_ > 0 && vibratoChannel_ <= lastAffected)
    {
        engine_.setVibrato(0.0f);
        vibratoChannel_ = 0;
    }
    lowerMasterPitchBendRange_ = 2.0f;
    lowerMemberPitchBendRange_ = 48.0f;
    lowerZoneMemberCount_ = next;
    engine_.setLowerZoneMemberCount(next);
    for (int channel = 1; channel <= lastAffected; ++channel)
        refreshPitchBend(channel);
}

bool Performer::isLowerZoneMember(int midiChannel) const noexcept
{
    return lowerZoneMemberCount_ > 0 && midiChannel >= 2
        && midiChannel <= lowerZoneMemberCount_ + 1;
}

bool Performer::inMpeZone(int midiChannel) const noexcept
{
    return lowerZoneMemberCount_ > 0 && midiChannel >= 1
        && midiChannel <= lowerZoneMemberCount_ + 1;
}

int Performer::strumScopeKey(int midiChannel) const noexcept
{
    return inMpeZone(midiChannel) ? 1 : midiChannel;
}

bool Performer::inStrumScope(int strumChannel, int noteChannel) const noexcept
{
    return strumScopeKey(strumChannel) == strumScopeKey(noteChannel);
}

void Performer::refreshPitchBend(int midiChannel) noexcept
{
    if (midiChannel < 1 || midiChannel > 16)
        return;
    float range = conventionalPitchBendRanges_[static_cast<std::size_t>(
        midiChannel - 1)];
    if (lowerZoneMemberCount_ > 0 && midiChannel == 1)
        range = lowerMasterPitchBendRange_;
    else if (isLowerZoneMember(midiChannel))
        range = lowerMemberPitchBendRange_;
    const float bend
        = rawPitchWheels_[static_cast<std::size_t>(midiChannel - 1)] * range;
    engine_.setPitchBend(bend, midiChannel);
}

bool Performer::channelIsInControllerScope(int controllerChannel,
                                           int targetChannel) const noexcept
{
    return lowerZoneMemberCount_ > 0 && controllerChannel == 1
        ? targetChannel >= 1 && targetChannel <= lowerZoneMemberCount_ + 1
        : targetChannel == controllerChannel;
}

void Performer::resetControllerScope(int midiChannel) noexcept
{
    for (int channel = 1; channel <= 16; ++channel)
    {
        if (! channelIsInControllerScope(midiChannel, channel))
            continue;
        rawPitchWheels_[static_cast<std::size_t>(channel - 1)] = 0.0f;
        portamentoSwitches_[static_cast<std::size_t>(channel - 1)] = false;
        portamentoSources_[static_cast<std::size_t>(channel - 1)] = -1;
        rpnStates_[static_cast<std::size_t>(channel - 1)] = RpnState {};
        engine_.setPitchBend(0.0f, channel);
        engine_.setSustainPedal(false, channel);
        // Pressure and timbre back to "never received", the neutral gesture,
        // not to a received zero.
        engine_.setMpePressure(-1.0f, channel);
        engine_.setMpeTimbre(-1.0f, channel);
    }
    // The wheel is one gesture across the instrument, so only a reset that
    // covers the channel which set it takes it back (RP-015 resets CC1).
    if (vibratoChannel_ > 0
        && channelIsInControllerScope(midiChannel, vibratoChannel_))
    {
        engine_.setVibrato(0.0f);
        vibratoChannel_ = 0;
    }
}

void Performer::queueMessage(int sampleOffset, std::uint8_t status, int data1,
                             int data2, int size, bool independentFret) noexcept
{
    const std::array<std::uint8_t, 3> bytes {
        status, static_cast<std::uint8_t>(dataByte(data1)),
        static_cast<std::uint8_t>(dataByte(data2))
    };
    handleMidi(sampleOffset, bytes.data(), size, independentFret);
}

void Performer::noteOn(int sampleOffset, int channel, int note,
                       int velocity, bool independentFret) noexcept
{
    queueMessage(sampleOffset, statusByte(0x90u, channel), note, velocity, 3, independentFret);
}

void Performer::noteOff(int sampleOffset, int channel, int note,
                        int releaseVelocity) noexcept
{
    queueMessage(sampleOffset, statusByte(0x80u, channel), note,
                 releaseVelocity, 3);
}

void Performer::controlChange(int sampleOffset, int channel, int controller,
                              int value) noexcept
{
    queueMessage(sampleOffset, statusByte(0xb0u, channel), controller, value, 3);
}

void Performer::pitchWheel(int sampleOffset, int channel, float position) noexcept
{
    // The inverse of dispatchMidiData's decoding: 8192 is centre, 0 is -1
    // and 16383 is +1. NaN reads as centre.
    const float clamped = position == position
        ? std::clamp(position, -1.0f, 1.0f) : 0.0f;
    const float scaled = 8192.0f
        + clamped * (clamped < 0.0f ? 8192.0f : 8191.0f);
    const int raw = std::clamp(static_cast<int>(scaled + 0.5f), 0, 16383);
    queueMessage(sampleOffset, statusByte(0xe0u, channel), raw & 0x7f,
                 raw >> 7, 3);
}

void Performer::channelPressure(int sampleOffset, int channel, int value) noexcept
{
    queueMessage(sampleOffset, statusByte(0xd0u, channel), value, 0, 2);
}

void Performer::setPitchBendRange(int sampleOffset, int channel, int semitones,
                                  int cents) noexcept
{
    controlChange(sampleOffset, channel, 101, 0);
    controlChange(sampleOffset, channel, 100, 0);
    controlChange(sampleOffset, channel, 6, semitones);
    controlChange(sampleOffset, channel, 38, cents);
    controlChange(sampleOffset, channel, 101, 127);
    controlChange(sampleOffset, channel, 100, 127);
}
} // namespace acustra
