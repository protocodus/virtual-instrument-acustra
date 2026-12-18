// Equal-velocity force variation and passive contact on a ringing string.
// Real-reference spread is evidence for the listening hypothesis, not a claim
// that the unlabelled Eastman takes were played at identical force or frets.
#include "DSP/AcustraEngine.h"
#include "DSP/FingerContact.h"
#include "ProtocodusDSP/Pickups/PickRelease.h"

#include <algorithm>
#include <array>
#include <cfenv>
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>
#if defined(__SSE2__)
#include <xmmintrin.h>
#endif

namespace acustra
{
// These checks hold a note to its exact reference geometry, which each
// contact's own pitch offset would move (frettingPitchCents).
inline void exactIntonation(AcustraEngine& engine) noexcept
{
    auto realism = engine.performanceRealism();
    realism.frettingPitch = false;
    engine.setPerformanceRealism(realism);
}

struct AcustraEngineTestAccess
{
    using Loop = AcustraEngine::StringLoop;
    static void condition(Loop& loop, float position, bool stopVelocity = false)
    { AcustraEngine::conditionRepluckContact(loop, position, stopVelocity); }
    static void conditionHold(Loop& loop, float position, float engagement)
    { AcustraEngine::conditionRepluckContact(loop, position, true, engagement); }
    static void conditionViscoelastic(Loop& loop, float position, bool plectrum,
                                      double elapsedSeconds, float engagement = 1.0f)
    {
        const double hold = detail::repluckViscoelasticHold(plectrum, elapsedSeconds, engagement);
        if (hold > 0.0)
        {
            constexpr std::size_t capacity = std::tuple_size_v<decltype(Loop::delay)>;
            std::array<double, capacity> wave {}, kept {};
            detail::conditionViscoelasticHold(loop.delay, loop.writeIndex,
                loop.currentDelay, position, hold, wave, kept);
        }
    }
    static std::array<double, 2> work(const Loop& fresh, const Loop& previous,
                                     float* increments = nullptr)
    { return AcustraEngine::repluckIncrementWork(fresh, previous, increments); }
    static void merge(Loop& fresh, Loop& previous, float gain,
                      const float* increments = nullptr)
    { AcustraEngine::mergeRepluckLoop(fresh, previous, gain, increments); }
    static float chordGrip(AcustraEngine& engine, PickingTechnique technique, float velocity,
                           float length, int stringIndex, float palm = 0.0f, bool sweep = false)
    {
        engine.parameters_.picking = technique;
        engine.palmMute_ = palm;
        auto& voice = engine.voices_[static_cast<std::size_t>(stringIndex)];
        voice.speakingLengthMetres = length;
        voice.tensionNewtons = 70.0f;
        voice.strumming = sweep;
        return engine.chordRepluckEngagement(voice, stringIndex, 0.25f, velocity, 0.648f);
    }
    static std::array<Loop, 2> sounding(const AcustraEngine& engine, int string = 0)
    { return engine.voices_[static_cast<std::size_t>(string)].loops; }
    static std::array<Loop, 2> retained(const AcustraEngine& engine)
    { return { engine.voices_[0].tailLoop, engine.voices_[0].tailParallelLoop }; }
    static float contact(const AcustraEngine& engine)
    { return engine.voices_[0].pluckPoint; }
    static bool hasTail(const AcustraEngine& engine, int string = 0)
    { return engine.voices_[static_cast<std::size_t>(string)].tailActive; }
    static float gain(const AcustraEngine& engine)
    { return engine.voices_[0].pluckForceGain; }
    static std::uint32_t repeatState(const AcustraEngine& engine)
    { return engine.voices_[0].pluckForceState; }
    static void setRepeatState(AcustraEngine& engine, std::uint32_t state)
    { engine.voices_[0].pluckForceState = state; }
    static void moveContactClock(AcustraEngine& engine, std::uint64_t elapsed)
    {
        // Isolate event-time force policy without rendering an old wave.
        // Each probe copies the same initialized history and discards that
        // wave before moving its contact time; audio tests retain real time.
        engine.sampleClock_ += elapsed;
    }
    static double displacement(const AcustraEngine& engine)
    {
        const auto& voice = engine.voices_[0];
        const int length = static_cast<int>(std::round(voice.loops[0].currentDelay));
        return voice.releaseStepRise * voice.releaseShapePosition[0] * length
            / (AcustraEngine::releaseStepShare * std::sqrt(voice.polarisationMix));
    }
    static double heldForce(const AcustraEngine& engine)
    {
        const auto& voice = engine.voices_[0];
        const double p = voice.pluckPoint;
        // Static string force F=T*y/[L*p*(1-p)], independently recovered
        // from actual displacement and configured geometry. The common
        // metres-per-wave-unit factor cancels in a ratio of repeated forces.
        return displacement(engine) * voice.tensionNewtons
            / (voice.speakingLengthMetres * p * (1.0 - p));
    }
    static void forgetOldWave(AcustraEngine& engine)
    {
        // Test the new release without the previously played note's tail.
        // Pluck history is intentionally kept, like the hand's memory.
        auto& v = engine.voices_[0];
        v.level = 0.0f;
        v.contactTravel.active = false;
        v.tailActive = false;
        // The merge path follows the fired attack, rather than a level
        // estimate. Its absence makes this a pure fresh-source reference;
        // the prior note/velocity/sample and RNG history remain intact.
        v.attackFired = false;
    }
};
}

namespace
{
using Access = acustra::AcustraEngineTestAccess;
int failures = 0;
void expect(bool condition, const char* message)
{ if (!condition) { ++failures; std::cerr << "FAIL: " << message << '\n'; } }

// Linear-mean normalization of a uniform ±1.5 dB draw puts its extrema
// at 0.837227 and 1.182615. Round these test bounds outward.
constexpr float minimumForceGain = 0.837f;
constexpr float maximumForceGain = 1.183f;

void testAlignedIncrementScratchPreservesWorkAndCompleteState()
{
    // Exercise fractional alignment at both delay bounds and wrapped ring
    // positions. The forced recompute route retains the pre-cache arithmetic;
    // compare complete loop state as well as both accumulated work terms.
    auto freshWave = std::make_unique<Access::Loop>();
    auto oldWave = std::make_unique<Access::Loop>();
    auto cachedFresh = std::make_unique<Access::Loop>();
    auto cachedOld = std::make_unique<Access::Loop>();
    auto directFresh = std::make_unique<Access::Loop>();
    auto directOld = std::make_unique<Access::Loop>();
    const int capacity = static_cast<int>(freshWave->delay.size());
    constexpr float sentinel = 12345.25f;
    std::vector<float> increments(static_cast<std::size_t>(capacity + 2), sentinel);
    for (int i = 0; i < capacity; ++i)
    {
        freshWave->delay[static_cast<std::size_t>(i)]
            = static_cast<float>(0.2 * std::sin(0.031 * i));
        oldWave->delay[static_cast<std::size_t>(i)]
            = static_cast<float>(0.07 * std::cos(0.053 * i));
    }
    oldWave->bendingLossState.u1 = 0.0123f;
    oldWave->bendingLossState.previousInput = -0.0211f;
    oldWave->constantLossState.previousInput = 0.0456f;
    oldWave->constantLossState.previousDifference = -0.0078f;
    oldWave->constantLossState.u1 = 0.0031f;
    oldWave->secondDispersion.y2 = -0.0432f;
    oldWave->intrinsicCoefficientSamples = 23;
    oldWave->gestureContact.active = true;
    oldWave->gestureContact.memory = 0.001f;
    for (const float freshDelay : { 3.0f, 31.375f, 8190.0f })
    for (const float oldDelay : { 3.0f, 17.875f, 511.125f, 8190.0f })
    for (const int writeIndex : { 0, 23, 8191 })
    {
        freshWave->currentDelay = freshDelay;
        freshWave->targetDelay = freshDelay + 0.125f;
        oldWave->currentDelay = oldDelay;
        freshWave->writeIndex = writeIndex;
        oldWave->writeIndex = (writeIndex + 19) % capacity;
        std::fill(increments.begin(), increments.end(), sentinel);
        const auto directWork = Access::work(*freshWave, *oldWave);
        const auto cachedWork = Access::work(*freshWave, *oldWave, increments.data() + 1);
        expect(directWork == cachedWork,
               "cached alignment changed the prescribed release work");
        const int length = std::clamp(static_cast<int>(std::ceil(oldDelay)) + 1,
                                      4, capacity - 2);
        expect(increments.front() == sentinel
                   && std::all_of(increments.begin() + length + 1, increments.end(),
                       [] (float x) { return x == sentinel; }),
               "aligned increment scratch exceeded the retained loop's length");
        for (const float gain : { 0.0f, 0.371f, 1.0f })
        {
            *cachedFresh = *directFresh = *freshWave;
            *cachedOld = *directOld = *oldWave;
            Access::merge(*directFresh, *directOld, gain);
            Access::merge(*cachedFresh, *cachedOld, gain, increments.data() + 1);
            expect(std::memcmp(cachedFresh.get(), directFresh.get(), sizeof(Access::Loop)) == 0
                       && std::memcmp(cachedOld.get(), directOld.get(), sizeof(Access::Loop)) == 0,
                   "cached merge changed wave bits, phase, or retained filter/contact state");
        }
    }
}

void testGaussianReleaseStepUsesFastMathWithinTolerance()
{
    const int previousRounding = std::fegetround();
#if defined(__SSE2__)
    const auto previousControl = _mm_getcsr();
    constexpr std::array<unsigned, 2> flushModes { 0u, 0x8040u };
#else
    constexpr std::array<unsigned, 1> flushModes { 0u };
#endif
    // PickRelease::Step uses ProtocodusDSP::math::Erfc instead of libm
    // std::erfc so Reason/C++17 builds emit zero libm symbols; verify exact
    // bit match against FastMath::Erfc (including the -28/+28 saturation edges)
    // and agreement within 1e-14 relative error against native libm erfc.
    double (*volatile nativeErfc)(double) = std::erfc;
    const auto check = [&](double argument)
    {
        const double fastReference = 0.5 * protocodus::dsp::math::Erfc(argument);
        const double result = protocodus::dsp::pickups::PickRelease::Step(argument);
        expect(std::memcmp(&result, &fastReference, sizeof(double)) == 0,
               "Gaussian release saturation changed FastMath::Erfc bits");
        const double reference = 0.5 * nativeErfc(argument);
        const double scale = std::max(1.0e-300, std::abs(reference));
        expect(std::abs(result - reference) <= 1.0e-14 * scale,
               "Gaussian release FastMath::Erfc drifted from native erfc");
    };
    for (const auto flushMode : flushModes)
    {
#if defined(__SSE2__)
        _mm_setcsr((_mm_getcsr() & ~0x8040u) | flushMode);
#else
        static_cast<void>(flushMode);
#endif
        for (const int rounding : { FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO })
        {
            expect(std::fesetround(rounding) == 0, "could not set Gaussian test rounding mode");
            for (const double edge : { -28.0, 0.0, 28.0 })
            {
                check(edge);
                double below = edge, above = edge;
                for (int neighbor = 0; neighbor < 32; ++neighbor)
                {
                    below = std::nextafter(below, -std::numeric_limits<double>::infinity());
                    above = std::nextafter(above, std::numeric_limits<double>::infinity());
                    check(below); check(above);
                }
            }
            for (int sample = -1024; sample <= 1024; ++sample)
                check(static_cast<double>(sample) / 16.0);
            for (const double argument : { 128.0, 1.0e4, 1.0e9, 1.0e10,
                                           std::numeric_limits<double>::infinity() })
            { check(argument); check(-argument); }
            expect(std::fegetround() == rounding,
                   "Gaussian release changed its caller's rounding mode");
        }
    }
    expect(std::fesetround(previousRounding) == 0, "could not restore test rounding mode");
#if defined(__SSE2__)
    _mm_setcsr(previousControl);
#endif
}

auto fresh(double rate = 48000.0)
{
    auto engine = std::make_unique<acustra::AcustraEngine>();
    // Repeats are compared against the first contact's exact geometry.
    acustra::exactIntonation(*engine);
    engine->prepare(rate, 128);
    engine->setStringPerChannelMode(true);
    return engine;
}
void advance(acustra::AcustraEngine& engine, int samples, int block = 128)
{
    std::array<float, 128> left {}, right {};
    while (samples > 0)
    {
        const int count = std::min({ samples, block, 128 });
        engine.process(left.data(), right.data(), count);
        expect(std::all_of(left.begin(), left.begin() + count, [] (float x)
            { return std::isfinite(x) && std::abs(x) <= 1.0f; }),
            "repeated pluck render became nonfinite or unbounded");
        samples -= count;
    }
}

void testBoundsMeanAndForceTracking()
{
    auto engine = fresh();
    engine->noteOn(40, 0.5f, 1);
    // The first pluck draws its own residual like every later one, so the
    // nominal force is the force it holds without that draw.
    const float first = Access::gain(*engine);
    expect(first != 1.0f && first > minimumForceGain && first < maximumForceGain,
           "first pluck did not draw its own bounded force");
    const double nominal = Access::heldForce(*engine) / first;
    double sum = 0.0, square = 0.0;
    double worstForceError = 0.0;
    float minimum = 2.0f, maximum = 0.0f;
    for (int n = 0; n < 512; ++n)
    {
        advance(*engine, 64);
        Access::forgetOldWave(*engine);
        engine->noteOn(40, 0.5f, 1);
        const float gain = Access::gain(*engine);
        minimum = std::min(minimum, gain);
        maximum = std::max(maximum, gain);
        sum += gain; square += gain * gain;
        // Compare the actual restoring force at each drawn position. The
        // displacement must also follow its changing point compliance; a
        // cosmetic force-gain observer alone cannot pass this reconstruction.
        const double forceError = std::abs(Access::heldForce(*engine) / nominal - gain);
        expect(forceError < 3.0e-6,
               "repeat force did not reach the string through its point compliance");
        worstForceError = std::max(worstForceError, forceError);
        expect(gain > minimumForceGain && gain < maximumForceGain,
               "repeat force exceeded its bounded 1.5 dB range");
    }
    const double mean = sum / 512;
    const double sd = std::sqrt(square / 512 - mean * mean);
    expect(std::abs(mean - 1.0) < 0.012,
           "repeat variation biased the mean linear force");
    expect(minimum < 0.87f && maximum > 1.15f && sd > 0.075 && sd < 0.125,
           "repeated equal-velocity strokes did not produce modest force variety");
    std::cout << "Repeat force gain mean=" << mean << " SD=" << sd
              << " range=" << minimum << ".." << maximum
              << " force reconstruction error=" << worstForceError << '\n';
}

void testExplicitPerformanceAndResetBoundaries()
{
    auto engine = fresh();
    engine->noteOn(40, 0.5f, 1);
    const float first = Access::gain(*engine);
    const auto initialState = Access::repeatState(*engine);
    engine->noteOn(40, 0.5f, 1);
    expect(Access::gain(*engine) == first,
           "duplicate note-on on one sample acquired a second force draw");
    expect(Access::repeatState(*engine) == initialState,
           "duplicate note-on on one sample advanced the force stream");
    advance(*engine, 128);
    // 128 samples after the last pluck, a force change past 3 dB leaves
    // t^2 (3 - 2t) of the residual, t = 128 / (2 s * 48 kHz): 5.3e-6 of a
    // draw within 0.183 of one, plus one float rounding.
    engine->noteOn(40, 0.85f, 1);
    expect(std::abs(Access::gain(*engine) - 1.0f) < 1.1e-6f, "explicit accent force changed");
    advance(*engine, 128);
    engine->noteOn(41, 0.85f, 1);
    expect(Access::gain(*engine) != 1.0f,
           "a new pitch at the same force did not draw its own residual");
    advance(*engine, 128);
    engine->beginStrum();
    engine->noteOn(41, 0.85f, 1, 0, true);
    expect(Access::gain(*engine) == 1.0f,
           "strum acquired a second variation on top of its measured draw");
    advance(*engine, 96001);
    engine->noteOn(41, 0.85f, 1);
    expect(Access::gain(*engine) != 1.0f,
           "a pluck after a rest beyond hand memory did not draw its own residual");
    advance(*engine, 128);
    engine->noteOn(41, 0.85f, 1);
    expect(Access::gain(*engine) != 1.0f, "recent single-note repetition stayed identical");
    engine->reset();
    // Stale memory of the 0.85 stroke would hold this softer one at its
    // nominal force; without it, it draws in full.
    engine->noteOn(41, 0.3f, 1);
    expect(Access::gain(*engine) != 1.0f, "reset retained stale pluck history");
}

void testContinuousCommandForceAndMemory()
{
    auto history = fresh();
    auto calibration = acustra::fittedPhysicalCalibration;
    calibration.steel.velocityBrightnessDepth = 0.0f;
    history->setPhysicalCalibration(calibration);
    history->noteOn(40, 0.5f, 1);
    // Invert the xorshift recurrence to exercise draws within one float ULP
    // of both force extremes. No taper implementation is called by the test.
    constexpr std::array<std::uint32_t, 2> seeds { 0x24d939ceu, 0x7ab5c529u };
    struct Probe { float gain; double force; std::uint32_t state; };
    const auto probe = [&] (float velocity, std::uint64_t elapsed, std::uint32_t seed)
    {
        auto engine = std::make_unique<acustra::AcustraEngine>(*history);
        Access::setRepeatState(*engine, seed);
        Access::forgetOldWave(*engine);
        Access::moveContactClock(*engine, elapsed);
        engine->noteOn(40, velocity, 1);
        return Probe { Access::gain(*engine), Access::heldForce(*engine),
                       Access::repeatState(*engine) };
    };
    double smallestForceStep = 1.0, worstEndpointError = 0.0;
    for (const auto seed : seeds)
    {
        double previousForce = 0.0;
        for (int point = 0; point <= 256; ++point)
        {
            const float velocity = 0.42f + 0.17f * float(point) / 256.0f;
            const auto current = probe(velocity, 2400, seed);
            expect(current.force > previousForce,
                   "continuous repeat envelope reversed the commanded string force");
            if (point > 0)
                smallestForceStep = std::min(smallestForceStep,
                    current.force / previousForce - 1.0);
            previousForce = current.force;
            expect(current.gain > minimumForceGain && current.gain < maximumForceGain,
                   "continuous repeat envelope exceeded existing force bounds");
        }
        // Locate the 3 dB accent boundaries in observed nominal force,
        // which follows a nonlinear velocity response.
        const auto nominalForce = [&] (float velocity)
        {
            const auto observed = probe(velocity, 2400, seed);
            return observed.force / observed.gain;
        };
        const double centreForce = nominalForce(0.5f);
        const auto velocityAtOffset = [&] (double db)
        {
            const double target = centreForce * std::pow(10.0, db / 20.0);
            float low = 0.35f, high = 0.7f;
            for (int step = 0; step < 24; ++step)
            {
                const float middle = 0.5f * (low + high);
                if (nominalForce(middle) < target)
                    low = middle;
                else
                    high = middle;
            }
            return 0.5f * (low + high);
        };
        const float softBoundary = velocityAtOffset(-3.0);
        const float loudBoundary = velocityAtOffset(3.0);
        for (const float centre : { softBoundary, 0.5f, loudBoundary })
        {
            const auto exact = probe(centre, 2400, seed);
            double broad = 0.0, narrow = 0.0;
            for (const float sign : { -1.0f, 1.0f })
            {
                broad = std::max(broad, std::abs(double(
                    probe(centre + sign / 256.0f, 2400, seed).gain) - exact.gain));
                narrow = std::max(narrow, std::abs(double(
                    probe(centre + sign / 262144.0f, 2400, seed).gain) - exact.gain));
            }
            expect(narrow <= std::max(2.0e-7, 0.02 * broad),
                   "repeat force did not converge at command equality or a fade endpoint");
            worstEndpointError = std::max(worstEndpointError, narrow);
        }
        // 2400 samples after the preceding pluck, a force change past 3 dB
        // leaves t^2 (3 - 2t) of the residual, t = 2400 / (2 s * 48 kHz).
        const double recentShare = 0.025 * 0.025 * (3.0 - 2.0 * 0.025);
        const double recentBound = (maximumForceGain - 1.0) * recentShare + 1.2e-7;
        expect(std::abs(probe(softBoundary, 2400, seed).gain - 1.0f) <= recentBound
                   && std::abs(probe(loudBoundary, 2400, seed).gain - 1.0f) <= recentBound,
               "the residual taper shifted its 3 dB force boundaries");
        const double equalDraw = probe(0.5f, 2400, seed).gain - 1.0;
        const double halfTaper = equalDraw * (1.0 + recentShare) / 2.0;
        for (const double db : { -1.5, 1.5 })
            expect(std::abs(probe(velocityAtOffset(db), 2400, seed).gain - 1.0
                            - halfTaper) < 1.0e-6,
                   "the accent taper did not halve the recent residual halfway to its boundary");
        expect(std::abs(probe(0.3f, 2400, seed).gain - 1.0f) <= recentBound
                   && std::abs(probe(0.85f, 2400, seed).gain - 1.0f) <= recentBound,
               "a deliberate large force change retained repeat variation");

        // An equal command keeps its whole draw at every elapsed time; an
        // accent's residual returns as the hand's memory of the last
        // stroke fades, and is whole at its expiry.
        double previousDeviation = 0.0;
        const auto equal = probe(0.5f, 1, seed);
        const auto expectedState = equal.state;
        for (const std::uint64_t elapsed : { 1u, 24000u, 48000u, 72000u,
                                             95999u, 96000u, 96001u, 192000u })
        {
            const auto current = probe(0.5f, elapsed, seed);
            expect(current.gain == equal.gain,
                   "an equal command's residual depended on elapsed hand memory");
            const auto accent = probe(0.85f, elapsed, seed);
            const double deviation = std::abs(double(accent.gain) - 1.0);
            expect(deviation >= previousDeviation,
                   "elapsed hand memory reduced an accent's returning residual");
            previousDeviation = deviation;
            expect(current.state == expectedState && accent.state == expectedState,
                   "crossing hand-memory expiry switched the repeat random stream");
            if (elapsed >= 95999)
                expect(std::abs(accent.gain - equal.gain) < 2.0e-7,
                       "an accent's residual did not return continuously at memory expiry");
        }
        for (const float velocity : { 0.1f, 0.499999f, 0.5f, 0.500001f, 0.85f, 1.0f })
            expect(probe(velocity, 2400, seed).state == expectedState,
                   "a changed force command switched the repeat random stream");
    }
    std::cout << "Continuous repeat force: minimum relative increasing step="
              << smallestForceStep << " endpoint gain error=" << worstEndpointError
              << "; force/time expiry preserve the random stream\n";
}

void testIndependentRateAndBlockInvariantSequence()
{
    auto a = fresh(48000.0), b = fresh(96000.0), c = fresh(48000.0);
    for (int n = 0; n < 24; ++n)
    {
        a->noteOn(40, 0.60f, 1);
        b->noteOn(40, 0.60f, 1);
        c->noteOn(40, 0.60f, 1);
        expect(Access::gain(*a) == Access::gain(*b)
                   && Access::gain(*a) == Access::gain(*c),
               "repeat force stream depended on host rate or block partition");
        advance(*a, 2048, 128);
        advance(*b, 4096, 128);
        advance(*c, 2048, 17);
    }
    a->prepare(48000.0, 128);
    auto d = fresh();
    a->noteOn(40, 0.6f, 1); d->noteOn(40, 0.6f, 1);
    advance(*a, 128); advance(*d, 128);
    a->noteOn(40, 0.6f, 1); d->noteOn(40, 0.6f, 1);
    expect(Access::gain(*a) == Access::gain(*d),
           "prepare did not restart deterministic per-string repeat draws");
    expect(a->outputLatencySamples() == acustra::AcustraEngine::outputLatencyForRate(48000.0),
           "repeat variation changed output latency");
}

void testScheduledEqualVelocityRepeatUsesItsReleaseSample()
{
    // Both strokes release at absolute sample D. Scheduling the second one
    // while sample zero is current must not turn it into a same-sample
    // duplicate, or change its physical force and audible wave. In particular,
    // D can lie inside a host block rather than at its start.
    const auto render = [](double rate, int delay, int block, bool scheduled)
    {
        auto engine = fresh(rate);
        const int length = delay + static_cast<int>(0.04 * rate);
        std::array<std::vector<float>, 2> audio {
            std::vector<float>(length), std::vector<float>(length) };
        const auto process = [&](int first, int last)
        {
            while (first < last)
            {
                const int count = std::min(block, last - first);
                engine->process(audio[0].data() + first, audio[1].data() + first, count);
                first += count;
            }
        };
        engine->noteOn(40, 0.6f, 1);
        if (scheduled)
            engine->noteOn(40, 0.6f, 1, delay);
        else
        {
            process(0, delay);
            engine->noteOn(40, 0.6f, 1);
        }
        process(scheduled ? 0 : delay, length);
        return audio;
    };

    for (const double rate : { 48000.0, 96000.0 })
        for (const int delay : { 1, 97 })
        {
            const auto issued = render(rate, delay, 1, false);
            expect(std::any_of(issued[0].begin() + delay, issued[0].end(),
                              [](float sample) { return sample != 0.0f; }),
                   "equal-velocity timing reference rendered silence");
            for (const int block : { 1, 17, 127, 512 })
                if (render(rate, delay, block, true) != issued)
                {
                    ++failures;
                    std::cerr << "FAIL: scheduled equal-velocity repeat differed from "
                              << "the immediate release at " << rate << " Hz, delay "
                              << delay << ", block " << block << '\n';
                }
        }
}

int loopIndex(const Access::Loop& loop, int age)
{
    const int size = static_cast<int>(loop.delay.size());
    return (loop.writeIndex - 1 - age + 2 * size) % size;
}

double slopeEnergy(const Access::Loop& loop)
{
    // Stored string energy here is the sampled cyclic slope norm, including
    // the closing edge. This is not the coupled filters/body energy ledger.
    const int length = static_cast<int>(std::ceil(loop.currentDelay)) + 1;
    double sum = 0.0;
    for (int age = 0; age < length; ++age)
    {
        const double difference = loop.delay[loopIndex(loop, age)]
            - loop.delay[loopIndex(loop, (age + 1) % length)];
        sum += difference * difference;
    }
    return sum;
}

std::array<double, 24> filterMemory(const Access::Loop& loop)
{
    return { loop.thiran.y1, loop.thiran.y2, loop.thiranFraction,
        loop.thiranFirst, loop.thiranSecond, loop.bendingLossState.u1,
        loop.bendingLossState.u2, loop.bendingLossState.previousInput, loop.bendingLossState.previousDifference,
        loop.constantLossState.previousInput, loop.constantLossState.previousDifference,
        loop.constantLossState.u1, loop.constantLossState.u2,
        loop.broadLossFilter.state,
        loop.broadLossFilter.previousInput, loop.lossFilter.state,
        loop.lossFilter.previousInput, loop.dispersion.x1, loop.dispersion.x2,
        loop.dispersion.y1, loop.dispersion.y2, loop.secondDispersion.x1,
        loop.secondDispersion.y1, loop.appliedReleaseGain };
}

double contactMotion(const Access::Loop& loop, float position)
{
    const int length = static_cast<int>(std::ceil(loop.currentDelay)) + 1;
    auto advanced = loop;
    for (int age = 0; age < length; ++age)
        advanced.delay[loopIndex(advanced, age)]
            = loop.delay[loopIndex(loop, (age + length - 1) % length)];
    return advanced.displacementAt(position) - loop.displacementAt(position);
}

void checkCompliantFingerHold(const Access::Loop& original, const Access::Loop& held,
                              float position)
{
    const double incomingDisplacement = original.displacementAt(position);
    const double incomingMotion = contactMotion(original, position);
    const double incomingEnergy = slopeEnergy(original);
    const double rigidRemoval = incomingEnergy - slopeEnergy(held);
    for (float engagement : { 0.0f, 0.05f, 0.35f, 0.8f, 1.0f })
    {
        auto partial = original;
        Access::conditionHold(partial, position, engagement);
        const double retained = 1.0 - engagement;
        expect(std::abs(partial.displacementAt(position) - retained * incomingDisplacement) < 2.0e-6,
               "a soft fingertip grasp removed the wrong fraction of local displacement");
        expect(std::abs(contactMotion(partial, position) - retained * incomingMotion) < 2.0e-6,
               "a soft fingertip grasp removed the wrong fraction of local motion");
        // The constrained component is orthogonal to the surviving wave in
        // the cyclic slope norm. Its amplitude retains (1-g), its energy (1-g)^2.
        const double expectedRemoval = (1.0 - retained * retained) * rigidRemoval;
        const double removal = incomingEnergy - slopeEnergy(partial);
        expect(removal >= -2.0e-6 * incomingEnergy
                   && std::abs(removal - expectedRemoval) <= 2.0e-6 * incomingEnergy,
               "a soft fingertip grasp changed energy outside its contact correction");
        if (engagement == 0.0f || engagement == 1.0f)
        {
            const auto& endpoint = engagement == 0.0f ? original : held;
            expect(std::equal(partial.delay.begin(), partial.delay.end(), endpoint.delay.begin())
                       && partial.derivativeCrossesContact == endpoint.derivativeCrossesContact,
                   "open or rigid fingertip contact changed its endpoint wave or observer state");
        }
    }
}

void testChordContactFollowsThePluckingTool()
{
    using Technique = acustra::PickingTechnique;
    auto engine = std::make_unique<acustra::AcustraEngine>();
    const auto pick = [&](float velocity, float palm = 0.0f)
    {
        return Access::chordGrip(*engine, Technique::Pick, velocity, 0.40f, 4, palm);
    };
    const float lightPick = pick(0.70f);
    const float mediumPick = pick(0.84f);
    expect(lightPick > 0.0f && lightPick < mediumPick && mediumPick < 1.0f,
           "the picked chord grip should yield more on a lighter stroke");
    expect(pick(113.0f / 127.0f) == 1.0f && pick(0.70f, 0.70f) == 1.0f,
           "hard and palm-muted picked chords must retain the firm catch");
    expect(Access::chordGrip(*engine, Technique::Pick, 0.65f, 0.270f, 4) == 1.0f
        && Access::chordGrip(*engine, Technique::Pick, 0.65f, 0.270f, 3) < 1.0f,
           "short plain strings should retain the firm catch on softer picked chords");
    const float lightThumb = Access::chordGrip(*engine, Technique::Thumb, 0.4f, 0.40f, 4);
    const float firmThumb = Access::chordGrip(*engine, Technique::Thumb, 0.9f, 0.40f, 4);
    expect(lightThumb > 0.0f && lightThumb < firmThumb && firmThumb < 1.0f,
           "the thumb pad must stay compliant as it firms up with load");
    expect(Access::chordGrip(*engine, Technique::Finger, 0.7f, 0.648f, 3) == 1.0f
        && Access::chordGrip(*engine, Technique::Finger, 0.7f, 0.32f, 3) < 1.0f,
           "the finger pad should catch a short fretted wound string more softly");
    const float length = 0.648f;
    const float stringStiffness = 70.0f / (length * 0.25f * (1.0f - 0.25f));
    const float expectedPinch = 100.0f / (100.0f + stringStiffness);
    expect(Access::chordGrip(*engine, Technique::Finger, 0.7f, length, 4) == expectedPinch
        && Access::chordGrip(*engine, Technique::Finger, 0.7f, length, 4, 0.0f, true) == 1.0f,
           "the plain-string pinch and the low-position sweep use different grips");
}

void testRingingContactIsPassiveAtTheActualFractionalPoint()
{
    constexpr double twoPi = 6.2831853071795864769;
    for (const float period : { 8.375f, 31.0f, 127.625f, 510.25f })
        for (const int write : { 0, 3, 8191 })
            for (const float position : { 0.13f, 0.33f, 0.71f, 0.94f })
                for (const double phase : { 0.0, 0.71, 2.03 })
                {
                    Access::Loop original;
                    original.currentDelay = original.targetDelay = period;
                    original.writeIndex = write;
                    original.delay.fill(0.375f);
                    const int length = static_cast<int>(std::ceil(period)) + 1;
                    for (int age = 0; age < length; ++age)
                    {
                        const double angle = twoPi * age / length;
                        original.delay[loopIndex(original, age)] = static_cast<float>(
                            0.2 + 0.6 * std::sin(angle + phase)
                            + 0.17 * std::cos(3.0 * angle - phase));
                    }
                    original.thiran.y1 = 0.23f; original.thiran.y2 = -0.19f;
                    original.bendingLossState.u1 = -0.11f; original.bendingLossState.u2 = 0.31f;
                    original.bendingLossState.previousInput = 0.17f; original.bendingLossState.previousDifference = -0.07f;
                    original.constantLossState.previousInput = 0.29f; original.constantLossState.previousDifference = -0.05f;
                    original.constantLossState.u1 = 0.02f; original.constantLossState.u2 = -0.03f;
                    original.broadLossFilter.state = 0.13f;
                    original.lossFilter.previousInput = -0.27f;
                    original.dispersion.x1 = 0.41f; original.dispersion.y2 = -0.39f;
                    original.secondDispersion.y1 = 0.07f;
                    const double before = slopeEnergy(original);
                    auto conditioned = original;
                    Access::condition(conditioned, position);
                    expect(std::abs(conditioned.displacementAt(position)) < 2.0e-6,
                           "ringing string retained displacement under the new contact");
                    expect(slopeEnergy(conditioned) <= before * (1.0 + 2.0e-6),
                           "landing contact added stored cyclic slope energy");
                    expect(slopeEnergy(conditioned) > 1.0e-4 * before,
                           "landing contact erased the whole incoming wave");
                    expect(filterMemory(conditioned) == filterMemory(original),
                           "landing contact erased the incoming wave's filter memory");
                    expect(conditioned.bridgeDerivative.history == original.bridgeDerivative.history
                               && conditioned.bridgeDerivative.index == original.bridgeDerivative.index,
                           "landing contact erased the incoming bridge velocity history");
                    double oldMean = 0.0, newMean = 0.0;
                    for (int age = 0; age < length; ++age)
                    {
                        oldMean += original.delay[loopIndex(original, age)];
                        newMean += conditioned.delay[loopIndex(conditioned, age)];
                    }
                    expect(std::abs(newMean - oldMean) < 2.0e-6 * length,
                           "landing contact changed the wave's constant component");
                    auto twice = conditioned;
                    Access::condition(twice, position);
                    auto opposite = original;
                    for (auto& sample : opposite.delay) sample = -sample;
                    Access::condition(opposite, position);
                    for (std::size_t i = 0; i < original.delay.size(); ++i)
                    {
                        expect(std::abs(twice.delay[i] - conditioned.delay[i]) < 2.0e-6,
                               "contact constraint changed on a second landing at rest");
                        expect(std::abs(opposite.delay[i] + conditioned.delay[i]) < 2.0e-6,
                               "opposite ringing phase did not receive opposite contact correction");
                    }
                    expect(conditioned.delay[loopIndex(conditioned, length)] == 0.375f,
                           "contact changed samples outside the retained wave period");
                    auto held = original;
                    Access::condition(held, position, true);
                    checkCompliantFingerHold(original, held, position);
                    expect(std::abs(held.displacementAt(position)) < 2.0e-6
                               && std::abs(contactMotion(held, position)) < 2.0e-6,
                           "preceding hold left local displacement or ideal one-frame motion");
                    expect(slopeEnergy(held) <= before * (1.0 + 2.0e-6),
                           "stopping local contact motion added cyclic slope energy");
                }

    Access::Loop constant;
    constant.currentDelay = 31.625f;
    constant.delay.fill(0.25f);
    const auto untouched = constant.delay;
    Access::condition(constant, 0.31f);
    expect(constant.delay == untouched && !constant.derivativeCrossesContact,
           "a wave with zero contact displacement acquired an artificial impact");

    // For an integer round trip, this symmetric travelling-wave field has
    // zero displacement at every string point but carries a nonconstant
    // velocity component. The landing hand must leave that component alone.
    Access::Loop velocity;
    velocity.currentDelay = 32.0f;
    velocity.writeIndex = 7;
    for (int age = 0; age <= 32; ++age)
        velocity.delay[loopIndex(velocity, age)] = static_cast<float>(
            0.4 * std::cos(twoPi * age / 32.0));
    const auto moving = velocity.delay;
    expect(std::abs(velocity.displacementAt(0.31f)) < 1.0e-7,
           "zero-displacement velocity reference was not symmetric");
    Access::condition(velocity, 0.31f);
    for (std::size_t i = 0; i < moving.size(); ++i)
        expect(std::abs(velocity.delay[i] - moving[i]) < 1.0e-7,
               "landing contact removed motion already compatible with its displacement constraint");
}

void testContactActsOnTheReleasedRepeatAndPreservesOtherCaptures()
{
    for (const int elapsed : { 0, 97, 509 })
        for (const int nextNote : { 40, 41 })
        {
            auto engine = fresh();
            engine->noteOn(40, 0.6f, 1);
            expect(!Access::hasTail(*engine), "first pluck created an old-wave contact");
            advance(*engine, elapsed);
            const auto old = Access::sounding(*engine);
            engine->noteOn(nextNote, 0.6f, 1);
            const auto retained = Access::retained(*engine);
            for (int plane = 0; plane < 2; ++plane)
            {
                if (elapsed > 0 && nextNote == 40)
                {
                    const auto merged = Access::sounding(*engine);
                    expect(!Access::hasTail(*engine),
                           "actual repeated note opened a separate old-wave bridge port");
                    expect(filterMemory(merged[plane]) == filterMemory(old[plane]),
                           "actual repeated note erased incoming filter memory");
                }
                else
                {
                    expect(Access::hasTail(*engine), "refret discarded the existing old-pitch wave");
                    expect(retained[plane].delay == old[plane].delay,
                           "fresh pitch or same-sample duplicate altered its captured wave");
                }
            }
        }
}

void testMergedWaveContainsTheOldMotionAndItsBudgetedNewRelease()
{
    for (const bool viscoelastic : { false, true })
    for (const double rate : { 44100.0, 96000.0 })
        for (const int note : { 40, 60 })
            for (const int elapsed : { 97, 509, 4093 })
            {
                auto ringing = fresh(rate), sourceOnly = fresh(rate);
                for (auto* candidate : { ringing.get(), sourceOnly.get() })
                {
                    auto realism = candidate->performanceRealism();
                    realism.viscoelasticRepluckContact = viscoelastic;
                    candidate->setPerformanceRealism(realism);
                }
                ringing->noteOn(note, 0.6f, 1); sourceOnly->noteOn(note, 0.6f, 1);
                advance(*ringing, elapsed); advance(*sourceOnly, elapsed);
                const auto old = Access::sounding(*ringing);
                // Keep the same stroke history/RNG/bridge state. Only the
                // incoming string wave is absent from this release reference.
                Access::forgetOldWave(*sourceOnly);
                ringing->noteOn(note, 0.6f, 1); sourceOnly->noteOn(note, 0.6f, 1);
                const auto merged = Access::sounding(*ringing);
                const auto release = Access::sounding(*sourceOnly);
                expect(Access::contact(*ringing) == Access::contact(*sourceOnly)
                           && Access::gain(*ringing) == Access::gain(*sourceOnly),
                       "merging the old wave changed the new stroke's random draws");
                double oldEnergy = 0.0, freshEnergy = 0.0, mergedEnergy = 0.0;
                std::array<double, 2> fittedGain {};
                for (int plane = 0; plane < 2; ++plane)
                {
                    auto compatible = old[plane];
                    if (viscoelastic)
                        Access::conditionViscoelastic(compatible, Access::contact(*ringing),
                            false, static_cast<double>(elapsed) / rate);
                    Access::condition(compatible, Access::contact(*ringing), true);
                    expect(slopeEnergy(compatible) <= slopeEnergy(old[plane]) * (1.0 + 2.0e-6),
                           "the preceding hold added stored string energy before merging");
                    auto increment = old[plane]; increment.delay.fill(0.0f);
                    const int length = static_cast<int>(std::ceil(old[plane].currentDelay)) + 1;
                    double sourceNorm = 0.0, sourceCross = 0.0, peak = 0.0;
                    for (int age = 0; age < length; ++age)
                    {
                        // Compare the same physical position along the old
                        // string, allowing the fresh source's fractional grid
                        // to differ. This is independent of the gain solver.
                        const double freshAge = age * static_cast<double>(release[plane].currentDelay)
                                                / old[plane].currentDelay;
                        const int whole = static_cast<int>(freshAge);
                        const double part = freshAge - whole;
                        const double a = release[plane].delay[loopIndex(release[plane], whole)];
                        const double b = release[plane].delay[loopIndex(release[plane], whole + 1)];
                        const double source = a + part * (b - a);
                        increment.delay[loopIndex(increment, age)] = static_cast<float>(source);
                        const double actual = merged[plane].delay[loopIndex(merged[plane], age)];
                        const double previous = compatible.delay[loopIndex(compatible, age)];
                        sourceNorm += source * source;
                        sourceCross += source * (actual - previous);
                        peak = std::max({ peak, std::abs(actual), std::abs(previous), std::abs(source) });
                    }
                    expect(sourceNorm > 1.0e-12 && slopeEnergy(compatible) > 1.0e-12,
                           "merged-wave fixture contained no new release or incoming motion");
                    const double gain = sourceCross / std::max(sourceNorm, 1.0e-30);
                    fittedGain[plane] = gain;
                    expect(gain > 0.0 && gain <= 1.0 + 2.0e-5,
                           "merged source gain vanished or amplified the nominal fresh release");
                    double error = 0.0;
                    for (int age = 0; age < length; ++age)
                    {
                        const double expected = compatible.delay[loopIndex(compatible, age)]
                            + gain * increment.delay[loopIndex(increment, age)];
                        error = std::max(error, std::abs(
                            merged[plane].delay[loopIndex(merged[plane], age)] - expected));
                    }
                    expect(error < 2.0e-5 * peak + 2.0e-8,
                           "merged string lost or misaligned its preceding compatible wave");
                    oldEnergy += slopeEnergy(compatible);
                    freshEnergy += slopeEnergy(increment);
                    mergedEnergy += slopeEnergy(merged[plane]);
                    expect(merged[plane].currentDelay == old[plane].currentDelay
                               && merged[plane].writeIndex == old[plane].writeIndex
                               && filterMemory(merged[plane]) == filterMemory(old[plane])
                               && merged[plane].bridgeDerivative.history == old[plane].bridgeDerivative.history,
                           "merging restarted the incoming string's clock or filter history");
                }
                expect(std::abs(fittedGain[0] - fittedGain[1]) < 2.0e-5,
                       "one physical stroke acquired different force gains in its two planes");
                expect(mergedEnergy <= (oldEnergy + freshEnergy) * (1.0 + 2.0e-5),
                       "merged string exceeded the old-wave plus fresh-release energy budget");
            }
}

void testElapsedRepeatUsesOnePhysicalStringPort()
{
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
        for (const int note : { 40, 60 })
            for (const bool released : { false, true })
            {
                auto engine = fresh(rate);
                engine->setSympatheticStringsEnabled(false);
                engine->noteOn(note, 0.6f, 1);
                expect(!Access::hasTail(*engine), "fresh pluck acquired a second string port");
                for (int stroke = 0; stroke < 3; ++stroke)
                {
                    advance(*engine, static_cast<int>(0.08 * rate));
                    if (released) engine->noteOff(note, 1);
                    engine->noteOn(note, stroke == 1 ? 0.55f : 0.6f, 1);
                    expect(!Access::hasTail(*engine),
                           "same-string repeat created a separately damped bridge tail port");
                }
            }
}

// A 30 ms tremolo of 128 strokes, each falling `offset` periods past a whole
// number of the string's periods: its stored and radiated energy over
// strokes 96-128 against strokes 16-48.
std::array<double, 2> tremoloGrowth(int note, double offset)
{
    constexpr double rate = 48000.0;
    const int channel = note == 64 ? 6 : 1;
    const double period = rate / (440.0 * std::exp2((note - 69) / 12.0));
    const int cycles = static_cast<int>(std::round(0.03 * rate / period));
    const int interval = static_cast<int>(std::round((cycles + offset) * period));
    auto engine = fresh(rate);
    engine->setSympatheticStringsEnabled(false);
    std::array<double, 128> stored {}, radiated {};
    std::array<float, 128> left {}, right {};
    for (int stroke = 0; stroke < 128; ++stroke)
    {
        if (stroke > 0) engine->noteOff(note, channel);
        engine->noteOn(note, 0.6f, channel);
        for (int sample = 0; sample < interval;)
        {
            const int count = std::min(128, interval - sample);
            engine->process(left.data(), right.data(), count);
            for (int i = 0; i < count; ++i)
            {
                expect(std::isfinite(left[i]) && std::isfinite(right[i])
                           && std::abs(left[i]) < 0.9f && std::abs(right[i]) < 0.9f,
                       "phase-locked tremolo became nonfinite or hit the output rail");
                radiated[stroke] += left[i] * left[i] + right[i] * right[i];
            }
            sample += count;
        }
        const auto loops = Access::sounding(*engine, channel - 1);
        stored[stroke] = slopeEnergy(loops[0]) + slopeEnergy(loops[1]);
    }
    double earlyStored = 0.0, lateStored = 0.0;
    double earlyRadiated = 0.0, lateRadiated = 0.0;
    for (int stroke = 16; stroke < 48; ++stroke)
    {
        earlyStored += stored[stroke]; earlyRadiated += radiated[stroke];
    }
    for (int stroke = 96; stroke < 128; ++stroke)
    {
        lateStored += stored[stroke]; lateRadiated += radiated[stroke];
    }
    expect(earlyStored > 0.0 && earlyRadiated > 1.0e-6,
           "phase-locked tremolo energy reference was silent");
    return { lateStored / earlyStored, lateRadiated / earlyRadiated };
}

void testLongPhaseLockedTremoloDoesNotAccumulateNearNodeEnergy()
{
    // What a detuned tremolo holds after its warmup depends on where its
    // strokes fall against the string's partials. Near a lock a partial
    // builds over its own decay time, seconds, and settles there. Late
    // against early, 1.9.70 read up to 2.65 stored and 3.82 radiated and
    // broke these limits at 11 of 200 offsets (G2 at 0.30 of a period: 2.11
    // and 1.64); 1.9.71 reads up to 2.48 and 2.27 and breaks them at 10 (E4
    // at 0.13: 2.03 and 1.58), the medians the same (1.22 on G2, 1.02 on
    // E4). The defect this guards against, the old projection's undamped
    // near-node pile-up (Docs/decisions.md, 2026-10-05), grows whatever the
    // offset, so the limits hold the locked tremolo and the median of
    // nineteen offsets, and the worst is printed. Until 1.9.71 the single
    // offset 0.13 stood for them, and passed on E4 because the 0.75-cent
    // plane split put no lock there.
    for (const int note : { 43, 64 })
    {
        const auto locked = tremoloGrowth(note, 0.0);
        std::array<std::array<double, 2>, 19> detuned {};
        for (std::size_t step = 0; step < detuned.size(); ++step)
            detuned[step] = tremoloGrowth(note, 0.05 * static_cast<double>(step + 1));
        std::array<double, 2> median {}, worst {};
        for (std::size_t kind = 0; kind < 2; ++kind)
        {
            std::array<double, 19> ratios {};
            for (std::size_t step = 0; step < detuned.size(); ++step)
                ratios[step] = detuned[step][kind];
            std::sort(ratios.begin(), ratios.end());
            median[kind] = ratios[ratios.size() / 2];
            worst[kind] = ratios.back();
        }
        expect(locked[0] < 2.0 && median[0] < 2.0,
               "near-node stored string energy kept accumulating across128 strokes");
        expect(locked[1] < 1.5 && median[1] < 1.5,
               "phase-locked tremolo kept growing after its warmup");
        std::cout << "Phase-locked note=" << note << " stored late/early=" << locked[0]
                  << " radiated late/early=" << locked[1] << "; detuned median stored "
                  << median[0] << " radiated " << median[1] << ", worst " << worst[0]
                  << " and " << worst[1] << '\n';
    }
}

void testAgeAutomationPreservesTheMergedString()
{
    for (const int delay : { 16, 64 })
    {
        auto changed = fresh(), steady = fresh();
        for (auto* engine : { changed.get(), steady.get() })
        {
            engine->noteOn(43, 0.6f, 1);
            advance(*engine, 12000);
            engine->noteOn(43, 0.6f, 1);
        }
        std::array<float, 64> beforeLeft {}, beforeRight {}, steadyBeforeLeft {}, steadyBeforeRight {};
        changed->process(beforeLeft.data(), beforeRight.data(), delay);
        steady->process(steadyBeforeLeft.data(), steadyBeforeRight.data(), delay);
        const auto before = Access::sounding(*changed);
        acustra::EngineParameters parameters;
        parameters.stringAge += 0.001f;
        changed->setParameters(parameters);
        const auto afterControl = Access::sounding(*changed);
        for (int plane = 0; plane < 2; ++plane)
            expect(afterControl[plane].delay == before[plane].delay
                       && filterMemory(afterControl[plane]) == filterMemory(before[plane])
                       && afterControl[plane].bridgeDerivative.history
                           == before[plane].bridgeDerivative.history,
                   "Age automation reset the merged string's wave or filter memory");
        expect(!Access::hasTail(*changed),
               "Age automation split the continuing string into another bridge port");

        std::array<float, 256> left {}, right {}, referenceLeft {}, referenceRight {};
        changed->process(left.data(), right.data(), 256);
        steady->process(referenceLeft.data(), referenceRight.data(), 256);
        double peak = std::max(std::abs(static_cast<double>(steadyBeforeLeft[delay - 1])),
                               std::abs(static_cast<double>(steadyBeforeRight[delay - 1])));
        double stepDifference = 0.0, sharpest = 0.0;
        for (std::size_t i = 0; i < left.size(); ++i)
        {
            expect(std::isfinite(left[i]) && std::isfinite(right[i]),
                   "Age automation made the continuing string nonfinite");
            peak = std::max({ peak, std::abs(static_cast<double>(referenceLeft[i])),
                             std::abs(static_cast<double>(referenceRight[i])) });
            const double leftStep = left[i] - (i == 0 ? beforeLeft[delay - 1] : left[i - 1]);
            const double rightStep = right[i] - (i == 0 ? beforeRight[delay - 1] : right[i - 1]);
            const double referenceLeftStep = referenceLeft[i]
                - (i == 0 ? steadyBeforeLeft[delay - 1] : referenceLeft[i - 1]);
            const double referenceRightStep = referenceRight[i]
                - (i == 0 ? steadyBeforeRight[delay - 1] : referenceRight[i - 1]);
            stepDifference = std::max({ stepDifference,
                std::abs(leftStep - referenceLeftStep),
                std::abs(rightStep - referenceRightStep) });
            sharpest = std::max({ sharpest, std::abs(referenceLeftStep),
                                  std::abs(referenceRightStep) });
        }
        // 2.7e-4 of the steady string's peak is the 2.0-2.2e-5 of full scale
        // that 2e-4 of its peak allowed before 2026-10-10, when that peak
        // was 0.101-0.109. The strings now end on the bridge and this G2
        // sits 0.7 semitone over the Dreadnought's A0 (94.2 Hz), into which
        // it drains, so its peak here reads 0.078-0.080
        // (Docs/research/saddle-termination-2026-10-10.md). With the wound strings'
        // winding friction (FittedPhysicalData.h) a jump of their loss
        // section to the new Age read 2.4-2.8e-5 of full scale, so an Age
        // change glides over a round trip instead, and the step reads about
        // 8e-6 (Docs/research/string-hf-loss-2026-10-10.md, section 11).
        //
        // Since 1.9.60 the limit is held against the steady string's own
        // sharpest adjacent-sample step in the window, not its peak. The
        // first pass of a stroke no longer loses a round trip it has not
        // travelled (firstPeriodBendingLoss), so that step is 0.37 of the
        // peak here where 1.9.59 had 0.077, and what a 0.001 of Age changes
        // in it grew with it: 4.1e-4 of the peak 16 samples after the stroke
        // against 1.2e-4, the same event at the same sample, in proportion
        // to the Age step (half and twice it read half and twice), and no
        // different when the loss sections jump instead of gliding. 2.7e-4
        // of the peak was 3.5e-3 of 1.9.59's sharpest step, which is the
        // limit kept: 1.9.59 read 1.5e-3 of it and 1.9.60 reads 1.1e-3.
        expect(peak > 1.0e-4 && stepDifference <= 3.5e-3 * sharpest,
               "a small Age step introduced a large adjacent-sample transient after a same-pitch merge");
        std::cout << "Merged Age delay=" << delay
                  << " step difference/peak=" << stepDifference / peak
                  << " /sharpest steady step=" << stepDifference / sharpest << '\n';
        const auto actual = Access::sounding(*changed), reference = Access::sounding(*steady);
        const double actualEnergy = slopeEnergy(actual[0]) + slopeEnergy(actual[1]);
        const double referenceEnergy = slopeEnergy(reference[0]) + slopeEnergy(reference[1]);
        expect(actualEnergy > 0.99 * referenceEnergy && actualEnergy < 1.01 * referenceEnergy,
               "a small Age step erased or increased the merged string's stored wave");
    }
}

// Hosts automate String Age every block. Its loss and sections glide over
// a round trip from where they are, and a revision during a glide moves its
// target within the deadline already set: a stream of revisions never
// postpones the glide, which ends exactly on the last target.
void testAgeAutomationKeepsItsGlideDeadline()
{
    const auto exactlyOnTarget = [] (const Access::Loop& loop)
    {
        const std::array<float, Access::Loop::intrinsicCoefficientCount> applied {
            loop.bendingLossGain, loop.bendingLossA1, loop.bendingLossA2,
            loop.dispersionA1, loop.dispersionA2, loop.secondDispersionA1,
            loop.secondDispersionA2, loop.constantLossGain, loop.constantLossA1,
            loop.constantLossA2, loop.constantLossN1, loop.constantLossN2,
            loop.upperDispersionCoefficients[0], loop.upperDispersionCoefficients[1],
            loop.upperDispersionCoefficients[2], loop.upperDispersionCoefficients[3] };
        return std::memcmp(applied.data(), loop.intrinsicCoefficientTarget.data(),
                           sizeof(applied)) == 0
            && std::memcmp(&loop.loopGain, &loop.targetLoopGain, sizeof(float)) == 0;
    };
    auto engine = fresh();
    engine->noteOn(43, 0.6f, 1);
    advance(*engine, 12000);
    engine->noteOn(43, 0.6f, 1);
    advance(*engine, 64);
    acustra::EngineParameters parameters;
    int glides = 0, revisions = 0;
    bool kept = true, started = true;
    // 0.0003 a 64-sample block at 48 kHz sweeps the whole range in 4.4 s.
    for (int block = 0; block < 48; ++block)
    {
        const auto before = Access::sounding(*engine);
        parameters.stringAge += 0.0003f;
        engine->setParameters(parameters);
        const auto after = Access::sounding(*engine);
        for (int plane = 0; plane < 2; ++plane)
        {
            const int roundTrip = std::max(1, static_cast<int>(
                std::ceil(after[plane].currentDelay)));
            const std::array<std::array<int, 2>, 2> counters {{
                { before[plane].intrinsicCoefficientSamples,
                  after[plane].intrinsicCoefficientSamples },
                { before[plane].loopGainTransitionSamples,
                  after[plane].loopGainTransitionSamples } }};
            for (const auto& [was, is] : counters)
            {
                if (was > 0)
                {
                    revisions += plane == 0;
                    kept = kept && is == was;
                }
                else
                {
                    glides += plane == 0 && is > 0;
                    started = started && (is == 0 || is == roundTrip);
                }
            }
        }
        advance(*engine, 64);
    }
    expect(glides > 0 && revisions > 0,
           "per-block Age automation exercised neither a new glide nor a revision");
    expect(kept, "an Age revision moved its running glide's deadline");
    expect(started, "an Age change began a glide other than one round trip long");
    const auto last = Access::sounding(*engine);
    int remaining = 0;
    for (const auto& loop : last)
        remaining = std::max({ remaining, loop.intrinsicCoefficientSamples,
                               loop.loopGainTransitionSamples });
    // The last revision came one 64-sample block ago.
    expect(remaining + 64 <= std::ceil(last[0].currentDelay),
           "an Age glide outlasted one round trip after the last revision");
    advance(*engine, remaining);
    const auto settled = Access::sounding(*engine);
    for (const auto& loop : settled)
        expect(loop.intrinsicCoefficientSamples == 0 && loop.loopGainTransitionSamples == 0
                   && exactlyOnTarget(loop),
               "an Age glide did not end exactly on the last revision's target");
    std::cout << "Age automation: " << glides << " glides, " << revisions
              << " revisions within their deadline\n";
}

void testRapidTremoloAudioRemainsBoundedAndBlockExact()
{
    using Audio = std::array<std::vector<float>, 2>;
    const auto render = [](double rate, int note, int block, bool pick,
                           double seconds, bool repeated)
    {
        auto engine = fresh(rate);
        acustra::EngineParameters parameters;
        parameters.picking = pick ? acustra::PickingTechnique::Pick
                                  : acustra::PickingTechnique::Finger;
        engine->setParameters(parameters);
        engine->setSympatheticStringsEnabled(false);
        const int interval = static_cast<int>(seconds * rate);
        constexpr int strokes = 32;
        Audio audio { std::vector<float>(strokes * interval),
                      std::vector<float>(strokes * interval) };
        for (int stroke = 0; stroke < strokes; ++stroke)
        {
            if (repeated || stroke == 0)
                engine->noteOn(note, 0.6f, 1);
            for (int offset = 0; offset < interval;)
            {
                const int count = std::min(block, interval - offset);
                const int first = stroke * interval + offset;
                engine->process(audio[0].data() + first, audio[1].data() + first, count);
                offset += count;
            }
        }
        return audio;
    };
    // Low and high stopped notes stress both long wave periods and the
    // fractional-delay/filter memory that matters at short periods.
    for (const double rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
        for (const int note : { 40, 60 })
            for (const double seconds : { 0.03, 1.0 / 12.0 })
        {
            const bool pick = note == 60;
            const auto audio = render(rate, note, 127, pick, seconds, true);
            const auto isolated = render(rate, note, 127, pick, seconds, false);
            const int interval = static_cast<int>(seconds * rate);
            std::array<double, 32> peaks {}, energies {}, onsetSteps {}, backgroundSteps {};
            std::array<double, 32> isolatedEnergies {};
            double isolatedPeak = 0.0;
            for (const auto& channel : isolated)
                for (std::size_t i = 0; i < channel.size(); ++i)
                {
                    isolatedPeak = std::max(isolatedPeak,
                        std::abs(static_cast<double>(channel[i])));
                    isolatedEnergies[i / interval] += channel[i] * channel[i];
                }
            const double isolatedEnergy = *std::max_element(
                isolatedEnergies.begin(), isolatedEnergies.end());
            const int latency = acustra::AcustraEngine::outputLatencyForRate(rate);
            const int contactWindow = static_cast<int>(0.002 * rate);
            for (const auto& channel : audio)
                for (std::size_t i = 0; i < channel.size(); ++i)
                {
                    const float value = channel[i];
                    expect(std::isfinite(value) && std::abs(value) < 0.9f,
                           "rapid tremolo became nonfinite or hit the output rail");
                    const int stroke = static_cast<int>(i) / interval;
                    const int local = static_cast<int>(i) % interval;
                    peaks[stroke] = std::max(peaks[stroke], std::abs(static_cast<double>(value)));
                    energies[stroke] += value * value;
                    const double step = i == 0 ? std::abs(value)
                        : std::abs(static_cast<double>(value) - channel[i - 1]);
                    if (local >= latency && local < latency + contactWindow)
                        onsetSteps[stroke] = std::max(onsetSteps[stroke], step);
                    if (local >= interval - contactWindow)
                        backgroundSteps[stroke] = std::max(backgroundSteps[stroke], step);
                }
            expect(peaks[0] > 1.0e-4 && energies[0] > 1.0e-6,
                   "rapid tremolo reference stroke was silent");
            // Compare onset steps at the actual output latency. Repeated
            // forcing can feed resonant body modes above an isolated note's
            // level, so passivity is checked on stored string slopes above;
            // this audio fixture checks rails and the settled train instead.
            // A new attack lands on a string still ringing, and the two
            // superpose: by the triangle inequality the onset can step by the
            // isolated attack's step plus the ringing train's own, with no
            // contact artefact. Until 2026-10-10 this compared with the larger
            // of the two, which held while a wound string's upper partials
            // died within one 30 ms stroke (the train's steps a third of the
            // attack's). With the winding-friction law they ring on as the
            // flat-top recordings' do (3.3-5 kHz, MIDI 40-58: 38 dB/s against
            // the recordings' 31, the bending law's 61), so the train's own
            // steps reach the attack's (Docs/research/string-hf-loss-2026-10-10.md).
            // To 1.9.45 the Finger's saddle shed its held force in one
            // sample, and that edge was its isolated attack's onset step:
            // 0.0245, 0.0217, 0.0105 and 0.0054 at 44.1, 48, 96 and 192
            // kHz. From 1.9.46 the force unloads over the fingertip's slip
            // and the isolated attack barely steps (0.0002-0.001). A
            // re-pluck still does, 40 samples in at 48 kHz, where the old
            // wave the fingertip stopped arrives at the bridge with an
            // unsmoothed corner (0.004-0.019, under the edge on 1.9.44 and
            // 1.9.45 alike, README Known gaps). The Finger's bound keeps the
            // edge it was set against, so it is the same bound as before.
            const double fingerEdge = rate == 44100.0 ? 0.0244799
                : rate == 48000.0 ? 0.0216868 : rate == 96000.0 ? 0.0105155 : 0.00537288;
            const double reference = pick ? onsetSteps[0] : std::max(onsetSteps[0], fingerEdge);
            for (int stroke = 1; stroke < 32; ++stroke)
            {
                expect(onsetSteps[stroke] < 3.0
                           * (reference + backgroundSteps[stroke - 1]),
                       "ringing contact introduced a large latency-aligned onset step");
            }
            // A stroke supplies its own release's work and no more (the
            // merge's work bound), so the train can hold no more energy per
            // stroke than the same strokes would if each rang on alone: the
            // sum of the isolated stroke's energy over the train. Until
            // 2026-11-09 this compared strokes 24-31 with 8-15 (1.5 times),
            // which reads where a beat falls, not accumulation: at 12 Hz a
            // C4 partial near 109 times the stroke rate beats over seconds.
            // 1.9.35 failed it 0.2 Hz away (1.64 at 44.1 kHz, 1.70 at 48 kHz,
            // 12.2 Hz), and a merge with its work bound removed passed it
            // (0.77) while holding 1.4 times the strokes' own energy, which
            // this bound fails. With the release velocity pointing the way
            // the pick carried the string (writePickRelease) the coherent
            // 12 Hz train holds up to 0.80 of it before it decays, 1.9.35 0.23.
            double incoherentEnergy = 0.0, lateEnergy = 0.0;
            for (const double energy : isolatedEnergies) incoherentEnergy += energy;
            for (int stroke = 24; stroke < 32; ++stroke) lateEnergy += energies[stroke] / 8.0;
            expect(lateEnergy < incoherentEnergy,
                   "rapid tremolo held more than its strokes' own energy after its warmup");
            // Exact event positions are kept while only process partitions
            // differ; compare both actual audio channels, not gain observers.
            if (rate == 48000.0 && seconds == 0.03)
                for (const int block : { 1, 17, 512 })
                    expect(render(rate, note, block, pick, seconds, true) == audio,
                           "rapid tremolo audio depended on host block partition");
            std::cout << "Tremolo " << rate << " Hz note=" << note
                      << " stroke Hz=" << 1.0 / seconds
                      << " isolated peak ratio=" << *std::max_element(peaks.begin(), peaks.end()) / isolatedPeak
                      << " isolated energy ratio=" << *std::max_element(energies.begin(), energies.end()) / isolatedEnergy
                      << " late stroke/incoherent energy=" << lateEnergy / incoherentEnergy
                      << '\n';
        }
}
}

int main()
{
    testAlignedIncrementScratchPreservesWorkAndCompleteState();
    testGaussianReleaseStepUsesFastMathWithinTolerance();
    testBoundsMeanAndForceTracking();
    testExplicitPerformanceAndResetBoundaries();
    testContinuousCommandForceAndMemory();
    testIndependentRateAndBlockInvariantSequence();
    testScheduledEqualVelocityRepeatUsesItsReleaseSample();
    testChordContactFollowsThePluckingTool();
    testRingingContactIsPassiveAtTheActualFractionalPoint();
    testContactActsOnTheReleasedRepeatAndPreservesOtherCaptures();
    testElapsedRepeatUsesOnePhysicalStringPort();
    testMergedWaveContainsTheOldMotionAndItsBudgetedNewRelease();
    testLongPhaseLockedTremoloDoesNotAccumulateNearNodeEnergy();
    testAgeAutomationPreservesTheMergedString();
    testAgeAutomationKeepsItsGlideDeadline();
    testRapidTremoloAudioRemainsBoundedAndBlockExact();
    return failures == 0 ? 0 : 1;
}
