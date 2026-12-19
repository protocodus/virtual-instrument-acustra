#pragma once

namespace acustra
{

// Offline comparison switches, not performance controls or saved plug-in
// parameters. Production uses the defaults. Configure before prepare(), or
// while stopped: changing these options clears the instrument's sound state.
// Keeping the mechanisms independent makes their audible/CPU contribution
// testable without maintaining separate engine implementations.
struct PerformanceRealism
{
    bool contactRelease { true };
    bool coherentHand { true };
    bool gestureDamping { true };
    // The quieter contacts expose intrinsic-filter retuning discontinuities.
    // Keep their continuity repair independently ablatable as well.
    bool retuneContinuity { true };
    // An upstroke strikes the treble strings harder and the bass strings
    // lighter than a downstroke (AcustraEngine::initialisePluck).
    bool strokeDepth { true };
    // Single picked notes alternate down and up as a plectrum does
    // (Performer::flushNoteGroup).
    bool alternatePicking { true };
    // A released fretted note falls toward the previous fret as the lifting
    // fingertip becomes the string's end (AcustraEngine::beginReleaseFall).
    bool releasePitchFall { true };
    // Under Finger the thumb and fingers pluck a chord of three or four
    // strings together instead of sweeping it
    // (AcustraEngine::fingerChordOffsetSamples).
    bool fingerChords { true };
    // A strum crossing a string inside its span that the chord leaves out
    // gives it a dead stroke under the fretting hand that mutes it
    // (AcustraEngine::muteStroke).
    bool mutedStrings { true };
    // Each string of a swept stroke sounds at its own moment about the
    // sweep, as a pick meets real strings (AcustraEngine::strumScatterSamples).
    bool strumScatter { true };
    // Under Pick two notes on one sample are a stroke across their two
    // strings, swept as a strum is (Performer::flushNoteGroup).
    bool twoStringStrokes { true };
    // A stroke's span grows less than in proportion to the strings it
    // crosses, so a small stroke crosses each string more slowly
    // (AcustraEngine::strumDelaySamples).
    bool strokeSpanLaw { true };
    // A stroke strikes the strings it enters and leaves on more lightly than
    // those between them, and an upstroke tilts its strings by the stroke's
    // own measure (AcustraEngine::strumEdgeGain, initialisePluck).
    bool strokeEdges { true };
    // Restrain the independent pick-contact roughness while retaining the
    // calibrated displacement/velocity release (AcustraEngine::initialisePluck).
    // An authored sound refinement; this is not a measured pick-noise level.
    bool restrainedPickRoughness { true };
    // Keep the room's low end near the stereo centre without changing its
    // mono return, timing or dry microphones. An authored mix refinement.
    bool roomBassCoherence { true };
    // A fretting finger supplies work even when the held string is quiet.
    // The finite work/velocity map is authored, not a measured hand force.
    bool hammerWork { true };
    // A descending connected gesture releases a lateral pluck at the old
    // fret, with its own finite work rather than a downward hammer impact.
    bool pullOffPluck { true };
    // An authored bounded separation for two simultaneous Finger notes,
    // informed by the existing GuitarSet pair analysis (intent is ambiguous).
    bool fingerPairs { true };
    // Winding crossings follow traveled distance; the wrap pitches and
    // branch balance are synthesis priors, not measured string dimensions.
    bool woundRidges { true };
    // Experimental axial-force observer. Its reduced saddle projection is
    // uncalibrated and too faint to establish an audible improvement. Retain
    // it for explicit offline comparisons, not the production default.
    bool longitudinalSqueak { false };
    // Receiver-specific early-reflection distances and microphone patterns.
    bool directionalRoom { true };
    // Correct the high-rate room conversion's unintended spectral loss.
    bool roomRateConversion { true };
    // Keep crossed-but-unused strings under the fretting hand while the
    // associated chord is held, rather than releasing them on a fixed timer.
    bool heldShapeMute { true };
    // Each contact's pitch differs a little, a fretted one's by the fretting
    // finger's own press, within GuitarSet's bounds
    // (AcustraEngine::frettingPitchCents).
    bool frettingPitch { true };
    // Append setup switches so existing positional aggregate initialization
    // preserves the meaning of the older fields.
    // Continuous fixed torso/back and forearm/top contact loss on the body,
    // including while strings are held and after release. A bounded authored
    // posture, not string palm muting or a MIDI note-off envelope.
    bool playerBodyLoading { true };
    // The string's own lengthwise force: the stretch its vibration adds,
    // reaching the saddle down-force through the break angle
    // (AcustraEngine::renderStringAxialForce).
    bool stringAxialForce { true };
    // Carry that force along the string as longitudinal waves, with their
    // resonances. Off, the stretch acts at once along the whole string, a
    // uniform tension with no longitudinal resonance.
    bool axialWaves { true };
    // Match the pad's zero-phase release to the one-pass half-power corner
    // exactly, rather than by the former continuous-time approximation.
    bool matchedPadRelease { true };
    // Make position-shift arrivals audible at the presets' 10% Release
    // Noise setting. Continuous slides and key-up noise keep their levels.
    bool audibleShiftArrivals { true };
    // Scale the contact release arc by the local transverse compliance
    // (p(1 - p) / (p0(1 - p0)))^0.22 so stiffer bridgeward contacts unload
    // faster and more compliant soundhole-ward contacts unload more warmly.
    bool pluckBoundaryCompliance { true };
    // A plectrum's release velocity points the way the pick carried the
    // string, and its own kinetic energy is the fitted share of the pluck's
    // (AcustraEngine::writePickRelease). Off, the direction follows the sign
    // of a sampled cross term, which flips with velocity on some notes.
    bool pickReleaseDirection { true };
    // Hold the measured body's pushing (force) and rocking (moment)
    // radiation to the anechoic flamencas' median where it stands over it,
    // from 300 Hz to 3 kHz (TypicalRadiationData.h). Off, the body radiates
    // both as measured.
    bool typicalRadiation { true };
    // In a line played legato, a key overlapping the last note takes that
    // note's string when no free string is under the hand
    // (AcustraEngine::chooseString). Off, a note never takes a string whose
    // key is down while another serves.
    bool legatoLines { true };
    // A chord still forming (keys inside the chord window) refrets a note
    // that has already sounded when the next key needs its string or the
    // shape leaves one hand; the note is plucked again where the whole shape
    // puts it (AcustraEngine::reshapeFormingChord). Off, a sounded note keeps
    // its string and only attacks not yet struck move, as from 2026-10-02 to
    // 1.9.67.
    bool formingChordMovesSounded { true };
    // A chord (two or more keys on one sample, or still forming) that cannot
    // be held in one hand beside an older chord's keys still down is fretted
    // as if those had been let go: it takes their strings where the hand
    // is, and the notes on the strings it takes end (AcustraEngine::planChord,
    // reshapeFormingChord, takeHandForChord). A key held on its own keeps
    // its string. Off, every key that is down keeps its string, as up to
    // 1.9.68, and a chord change played with the keys overlapping is fretted
    // around the old chord, up the neck.
    bool chordChangeTakesHand { true };
    // Conserve broadband Parseval radiation power across 300 Hz-3 kHz on each
    // pushing (Rh) and rocking (Rm) microphone path when typicalRadiation
    // clamps outlier resonances, preventing a -2 to -3 dB midrange drain.
    bool radiationPowerConservation { true };
    // Mechanism D: Viscoelastic flesh/plectrum hold damping on re-plucked
    // sounding strings (FingerContact.h).
    bool viscoelasticRepluckContact { true };
    // Mechanism E: Reciprocal orthogonal 2x2 polarization basis rotation at the
    // crowned saddle (PolarizationRotation.h).
    bool saddlePolarizationRotation { true };
    // Mechanism F: the string's tension rise modulates its transverse saddle
    // force, (T_0 + dT) * dy/dx, with dT the axial observer's whole-string
    // tension (no separate local tension since 1.9.84).
    bool axialBridgeForceCoupling { true };
};

} // namespace acustra
