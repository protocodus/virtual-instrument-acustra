#include "DSP/AcustraEngine.h"
#include "DSP/MeasuredBodyData.h"
#include "DSP/MeasuredBridgeData.h"
#include "DSP/MeasuredJointBodyData.h"
#include "DSP/SteelBodyBlend.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstring>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

namespace acustra
{
struct AcustraEngineTestAccess
{
    static void sharePickingContact(const AcustraEngine& source, AcustraEngine& target)
    {
        target.pickingGesture_ = source.pickingGesture_;
        target.pickingGestureOriginSample_ = source.pickingGestureOriginSample_;
        target.pickingGestureSample_ = source.pickingGestureSample_;
        target.pickingGestureSeen_ = source.pickingGestureSeen_;
        target.sampleClock_ = source.sampleClock_;
    }
    static auto bridge(const AcustraEngine& e) { return e.bridgeLoad_; }
    static auto bridgeTable(const AcustraEngine& e) { return e.bridgeMobilityTable(); }
    static const auto& voices(const AcustraEngine& e) { return e.voices_; }
    // The phase delay of a string's own reflection off the bridge as the
    // engine's observer (bridgePortMobility) gives it. No string is tuned by
    // it since 1.9.51; the tests that read the observer rely on it matching
    // the bridge that plays.
    static float phase(const AcustraEngine& e, float f, int string)
    {
        const auto port = e.bridgePortMobility(f, string);
        const std::complex<float> normal(static_cast<float>(port.normal.Real()),
                                         static_cast<float>(port.normal.Imag()));
        const float admittance = 1.0f
            / e.voices_[static_cast<std::size_t>(string)].characteristicImpedance;
        const float omega = 2.0f * std::acos(-1.0f) * f / static_cast<float>(e.sampleRate_);
        return -std::arg((admittance - normal) / (admittance + normal)) / omega;
    }
    static bool rebasePending(const AcustraEngine& e)
    { return e.bridgeDerivativesCrossRelease_ || e.bridgeDerivativesCrossConfigure_; }
    static bool bodySettled(const AcustraEngine& e, BodyShape shape)
    { return e.configuredBodyShape_ == shape && e.bodyModelFade_ == 1.0f; }
    static float saddle(const AcustraEngine& e) { return e.saddleHeightRatio(); }
    // Empty every string's parallel-plane loop, so the normal plane alone
    // is read.
    static void silenceParallel(AcustraEngine& e)
    {
        for (auto& voice : e.voices_)
            voice.loops[1].reset();
    }
    static const PhysicalCalibration& calibration(const AcustraEngine& e)
    { return e.physicalCalibration_; }
    static std::array<float, 2> radiationPole(const EngineParameters& p,
                                              const PhysicalCalibration& c, int index, bool playerLoading = true)
    { return AcustraEngine::radiationModePole(p, c, index, playerLoading); }
    static std::array<float, 4> woodFactors(const EngineParameters& p)
    { return AcustraEngine::bodyWoodFactors(p); }
    static std::array<int, 2> bodyCounts(const AcustraEngine& e)
    { return { e.bodyBank_.count, e.bodyBank_.ordered }; }
    static constexpr int continuationSlots = AcustraEngine::radiationContinuationSlots;
    // The radiation bank's microphones for one input sample.
    static auto body(AcustraEngine& e, float force, float moment)
    { return e.renderBody(force, moment); }
    static void loadConstruction(AcustraEngine& e, BodyShape shape, BodyMaterial wood, bool allHeard)
    {
        const auto& c = e.bodyConfigurations_[
            3 * static_cast<std::size_t>(shape) + static_cast<std::size_t>(wood)];
        if (allHeard)
            e.bodyBank_.load(c.modes, c.count, c.ordered);
        else
            e.bodyBank_.load(c.modes, c.count, c.ordered, e.bodyGroupsHeard_);
        e.bodyBank_.captureFilter.configure(e.sampleRate_, c.airModeHz, c.midPeakHz);
    }
    // The body bank's digital pole in slot i, as {real, imaginary}.
    static std::array<double, 2> bodyPole(const AcustraEngine& e, int i)
    { return { e.bodyBank_.poleReal[std::size_t(i)], e.bodyBank_.poleImaginary[std::size_t(i)] }; }
    // The largest pole radius of the body bank's active modes.
    static double bodyPoleRadius(const AcustraEngine& e)
    {
        double worst = 0.0;
        for (int i = 0; i < e.bodyBank_.count; ++i)
            worst = std::max(worst, std::hypot(double(e.bodyBank_.poleReal[std::size_t(i)]),
                                               double(e.bodyBank_.poleImaginary[std::size_t(i)])));
        return worst;
    }
    // The normal port a string drains into: the bridge at its lever arm.
    static std::complex<float> port(const AcustraEngine& e, float f, int string)
    {
        const auto normal = e.bridgePortMobility(f, string).normal;
        return { static_cast<float>(normal.Real()), static_cast<float>(normal.Imag()) };
    }
    // The frequencies of the tuning table's first `ordered` modes: steel's
    // own bridge modes (B's), which sit on their radiation's poles.
    static std::vector<float> ownBridgePoles(const AcustraEngine& e)
    {
        const auto& table = e.bridgeMobilityTable();
        const float rate = static_cast<float>(e.sampleRate_);
        std::vector<float> poles;
        for (int i = 0; i < table.ordered; ++i)
            poles.push_back(rate / std::numbers::pi_v<float> * std::atan(
                table.modes[std::size_t(i)].omega / (2.0f * rate)));
        return poles;
    }
    // Leaves only B's own modes in the tuning table, at full level (each
    // mode's blended residues over its `shares` entry): the bridge B+D would
    // play with this build's Q. The table is a cache keyed on its inputs, so
    // it stays.
    static void keepOwnBridgeOnly(AcustraEngine& e, const std::vector<float>& shares)
    {
        const auto& cached = e.bridgeMobilityTable();
        auto& table = e.bridgeMobilityTable_;
        (void) cached;
        table.count = table.ordered;
        for (int i = 0; i < table.ordered; ++i)
        {
            auto& mode = table.modes[std::size_t(i)];
            const float share = shares[std::size_t(i)];
            mode.heave /= share;
            mode.cross /= share;
            mode.rock /= share;
        }
    }
};
}

namespace
{
int failures = 0;
void expect(bool pass, const char* message)
{
    if (!pass) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
using Engine = acustra::AcustraEngine;
using Access = acustra::AcustraEngineTestAccess;
using Complex = std::complex<double>;
using Matrix = std::array<Complex, 3>;
constexpr double pi = std::numbers::pi;

std::unique_ptr<Engine> freshPrepared(const acustra::EngineParameters& parameters,
                                     double rate, int block)
{
    auto engine = std::make_unique<Engine>();
    engine->setParameters(parameters);
    engine->prepare(rate, block);
    return engine;
}

// The A0 extension belongs to the Original's 90.8 Hz radiation mode and
// its 90.3 Hz joint-body companion. Read their actual digital decay, rather
// than reimplementing the frequency-selection rule, and keep the 83.5 Hz
// joint mode and plate modes on their recorded damping. The anchor places
// that mode at 94.18 Hz (wideSteelAnchorTransform); with Q 23.5 its free
// T60, Q ln(1000) / (pi f), is 0.549 s. Until 2026-10-10 it sat at 84.68 Hz,
// where the same Q gave the 0.610 s the extension was selected at. Its
// rendered transient, read the same way before and after (idle strings off,
// MIDI 60-68), went from 0.50 s at 99.1 Hz, where the saddle's spring to
// ground had moved it, to 0.55 s at 94.3 Hz, among the 0.51-0.65 s medians
// of the Eastman and Martin air transients
// (Docs/research/realism-consolidation-2026-10-02.md,
// Docs/research/saddle-termination-2026-10-10.md).
void testOriginalAirDecayIsLocalized()
{
    namespace d = acustra::detail;
    const auto digitalDecay = [](const Engine& engine, int slot, double rate)
    {
        const auto pole = Access::bodyPole(engine, slot);
        const double radius = std::hypot(pole[0], pole[1]);
        const double frequency = std::atan2(pole[1], pole[0]) * rate / (2.0 * pi);
        const double decay = -rate * std::log(radius);
        return std::array<double, 3> { frequency, pi * frequency / decay,
                                      std::log(1000.0) / decay };
    };
    for (const double rate : { 44100.0, 48000.0, 96000.0 })
    {
        acustra::EngineParameters original;
        auto engine = std::make_unique<Engine>();
        // Verify the independently selected pre-contact air extension;
        // held-player decay is covered by Acustra.PlayerBodyLoading.
        auto realism = engine->performanceRealism();
        realism.playerBodyLoading = false;
        engine->setPerformanceRealism(realism);
        engine->setParameters(original);
        engine->prepare(rate, 64);
        const auto& calibration = Access::calibration(*engine);
        const auto air = digitalDecay(*engine, 0, rate);
        expect(air[0] > 94.1 && air[0] < 94.3,
               "the air decay extension moved the Original's A0 frequency");
        expect(air[2] > 0.54 && air[2] < 0.56,
               "the Original's configured A0 free T60 left the 0.54-0.56 s bracket");
        expect(std::abs(Access::radiationPole(original, calibration, 0, false)[1] - 23.5f)
                   < 2e-5f,
               "the Original's air pole does not have the selected Q of 23.5");
        expect(Access::radiationPole(original, calibration, 1, false)[1]
                   == d::measuredSteelBodyModes[1].q * calibration.bodyQScale,
               "the air decay extension changed the Original's T1 damping");

        if (d::steelBlendJointBodyWeight > 0.0f)
        {
            const int joint = static_cast<int>(d::measuredSteelBodyModes.size());
            const double selectedRatio = 23.5 / d::measuredSteelBodyModes[0].q;
            const auto lowJoint = digitalDecay(*engine, joint, rate);
            const auto airJoint = digitalDecay(*engine, joint + 1, rate);
            const auto plateJoint = digitalDecay(*engine, joint + 2, rate);
            expect(std::abs(airJoint[1]
                       / (d::measuredSteelJointBodyModes[1].q * selectedRatio) - 1.0)
                       < 0.005,
                   "the Original's 90.3 Hz joint companion missed the air Q ratio");
            expect(std::abs(lowJoint[1] / d::measuredSteelJointBodyModes[0].q - 1.0)
                       < 0.005,
                   "the air decay extension changed the 83.5 Hz joint mode");
            expect(std::abs(plateJoint[1] / d::measuredSteelJointBodyModes[2].q - 1.0)
                       < 0.005,
                   "the air decay extension changed the joint T1 damping");
        }

        std::cout << "Original A0 at " << rate << " Hz: " << air[0]
                  << " Hz, free T60 " << air[2] << " s\n";
    }
}

// Read the ACTUAL configured digital section, including float rounding and
// the floor. This does not reuse the engine's analog mode/shape formula.
Matrix mobility(const auto& bridge, double frequency, double rate)
{
    const Complex z = std::polar(1.0, -2*pi*frequency/rate);
    Matrix result { bridge.immediateHeave, bridge.immediateCross,
                    bridge.immediateRock };
    for (std::size_t i = 0; i < bridge.heaveModes.size(); ++i)
    {
        const auto& mode = bridge.heaveModes[i];
        const auto past = (double(mode.numerator1)*z
            + double(mode.numerator2)*z*z)
            / (1.0+double(mode.denominator1)*z+double(mode.denominator2)*z*z);
        result[0] += double(bridge.residueHeave[i])*past;
        result[1] += double(bridge.residueCross[i])*past;
        result[2] += double(bridge.residueRock[i])*past;
    }
    return result;
}

double expectedPhase(const Engine& e, double frequency, int string, double rate)
{
    // A unit force at this string moves the saddle there by the bridge's own
    // mobility at its lever arm: nothing else holds the saddle (the segment
    // behind it ends on the same bridge).
    const auto y = mobility(Access::bridge(e), frequency, rate);
    const double u = (string-2.5)/2;
    const Complex effective = y[0]+2*u*y[1]+u*u*y[2];
    const double port = 1.0/Access::voices(e)[string].characteristicImpedance;
    return -std::arg((port-effective)/(port+effective))/(2*pi*frequency/rate);
}

void testPhaseAndPassivity()
{
    double worstCents = 0, minimumReal = 0;
    std::array<int,5> worstCase {};
    for (int rate : { 8000, 24000, 48000, 96000 })
    {
        acustra::EngineParameters p;
        auto e = std::make_unique<Engine>();
        e->setParameters(p); e->prepare(rate, 64);
        const auto reference = Access::bridge(*e);
        for (int shape = 0; shape < 4; ++shape)
        {
            p.shape = static_cast<acustra::BodyShape>(shape);
            e->setParameters(p);
            // A change inside the previous one's 20 ms bridge fade waits
            // for it to end, so let each settle before reading it.
            std::vector<float> left(64), right(64);
            for (int done = 0; done < rate / 20; done += 64)
                e->process(left.data(), right.data(), 64);
            const auto actual = Access::bridge(*e);
            // The authored high-band floor has no measured geometry
            // map, so even non-native shapes must preserve it exactly.
            const auto last = actual.heaveModes.size()-1;
            expect(actual.heaveModes[last].denominator1
                       == reference.heaveModes[last].denominator1
                && actual.heaveModes[last].denominator2
                       == reference.heaveModes[last].denominator2
                && actual.residueHeave[last] == reference.residueHeave[last],
                "shape changed the unmapped conductance floor");
            for (int string = 0; string < 6; ++string)
                for (int fret : { 0, 7, 19 })
                {
                    const double f = 440*std::exp2(
                        (Access::voices(*e)[string].openMidi+fret-69)/12.0);
                    const double error = std::abs(expectedPhase(*e,f,string,rate)
                        -Access::phase(*e,static_cast<float>(f),string));
                    const double cents = 1200/std::log(2.0)*error*f/rate;
                    if (cents > worstCents)
                    {
                        worstCents = cents;
                        worstCase = {rate,shape,string,fret,
                                     static_cast<int>(std::round(f))};
                    }
                }
            for (int bin = 0; bin < 60; ++bin)
            {
                const auto y = mobility(actual,
                    60*std::pow(std::min(10000.0,.40*rate)/60,bin/59.0),rate);
                for (int string = 0; string < 6; ++string)
                {
                    const double u = (string-2.5)/2;
                    const double real = (y[0]+2*u*y[1]+u*u*y[2]).real();
                    minimumReal = std::min(minimumReal,real);
                    expect(real >= -2e-6,
                           "shaped digital bridge acquired active mobility");
                }
            }
        }
    }
    std::cout << "shape actual-biquad phase error cents=" << worstCents
              << " minimum mobility real=" << minimumReal << " case=";
    for (int field : worstCase) std::cout << field << ',';
    std::cout << '\n';
    // The analytic phase approximation and rounded float biquads already
    // differ by 0.289307 cents in the frozen native-bank baseline. Shape's
    // current worst case is 0.492829 cents. Keep a sub-cent reconstruction
    // budget.
    expect(worstCents < 1.0, "shape's bridge observer differs from its actual digital bridge");
}

// A0 and T1 of the measured bank as the Shape morph reads them: the
// strongest radiating mode below 150 Hz, and between 150 and 260 Hz.
std::array<int, 2> measuredA0AndT1()
{
    const auto& bank = acustra::detail::measuredSteelBodyModes;
    const auto weight = [] (const acustra::detail::MeasuredBodyMode& m)
    {
        return std::hypot(m.leftReal, m.leftImaginary)
             + std::hypot(m.rightReal, m.rightImaginary)
             + std::hypot(m.upperReal, m.upperImaginary);
    };
    std::array<int, 2> index { -1, -1 };
    for (int i = 0; i < static_cast<int>(bank.size()); ++i)
    {
        const auto& mode = bank[std::size_t(i)];
        const int group = mode.frequency < 150.0f ? 0 : mode.frequency < 260.0f ? 1 : -1;
        if (group >= 0 && (index[std::size_t(group)] < 0
                || weight(mode) > weight(bank[std::size_t(index[std::size_t(group)])])))
            index[std::size_t(group)] = i;
    }
    return index;
}

// The strings end on the bridge. The short segment from the saddle crown to
// the pin has both ends on the bridge, so it holds the saddle against
// nothing; until 2026-10-10 it was a spring T/L from the saddle to ground,
// which resonated with the body's mass above each body mode, so the strings'
// conductance peaked at 6 to 34 times the bridge's own 2-5 semitones above
// A0 and T1 (Docs/research/saddle-termination-2026-10-10.md). The port the strings
// are tuned against must stay within 3 times the bridge's own conductance -
// the bound Docs/decisions.md set for any termination on 2026-09-02 - read
// from the configured digital sections at the string's lever arm (mobility
// above), over 60 Hz-3 kHz and from A0 and T1 to 1.6 times them, for every
// Shape at 44.1, 48 and 96 kHz.
void testTheStringsDrainIntoTheBridgeAlone()
{
    const auto [a0, t1] = measuredA0AndT1();
    double worst = 0.0, worstNear = 0.0;
    std::string worstCase;
    for (const double rate : { 44100.0, 48000.0, 96000.0 })
        for (int shape = 0; shape < 4; ++shape)
        {
            acustra::EngineParameters p;
            p.shape = static_cast<acustra::BodyShape>(shape);
            auto e = std::make_unique<Engine>();
            e->setParameters(p);
            e->prepare(rate, 64);
            const auto bridge = Access::bridge(*e);
            const auto& calibration = Access::calibration(*e);
            const double fa0 = Access::radiationPole(p, calibration, a0)[0];
            const double ft1 = Access::radiationPole(p, calibration, t1)[0];
            for (int k = 0; k < 600; ++k)
            {
                const double f = 60.0 * std::pow(3000.0 / 60.0, k / 599.0);
                const auto y = mobility(bridge, f, rate);
                for (int s = 0; s < 6; ++s)
                {
                    const double u = (s - 2.5) / 2;
                    const Complex bare = y[0] + 2.0 * u * y[1] + u * u * y[2];
                    // Where the bridge barely conducts (between modes, a
                    // conductance far under its own reactance) a ratio
                    // reads rounding, not a drain.
                    if (!(bare.real() > 5.0e-5 && bare.real() > 0.02 * std::abs(bare)))
                        continue;
                    const double ratio
                        = Access::port(*e, static_cast<float>(f), s).real() / bare.real();
                    if (ratio > worst)
                    {
                        worst = ratio;
                        worstCase = "shape " + std::to_string(shape) + " at "
                            + std::to_string(rate) + " Hz, string " + std::to_string(s)
                            + ", " + std::to_string(f) + " Hz";
                    }
                    if ((f >= fa0 && f <= 1.6 * fa0) || (f >= ft1 && f <= 1.6 * ft1))
                        worstNear = std::max(worstNear, ratio);
                }
            }
        }
    std::cout << "string port over the bridge's own conductance: worst " << worst
              << " (" << worstCase << "), above A0 and T1 " << worstNear << '\n';
    expect(worst < 3.0 && worstNear < 3.0,
           "a string drains into more than its bridge: a termination in parallel "
           "with the body resonates with it");
}

// The same in the running junction: a note where the spring's false drain
// sat, about 2.5 semitones above A0, loses through the bridge what the
// bridge's own conductance predicts. Per round trip a string of impedance Z
// on a port of conductance G keeps |R|^2 = 1 - 4 Z G of its energy, so its
// fundamental decays 10 log10(e) 4 Z G f0 dB/s faster coupled than on a
// rigid end. The parallel plane and the idle strings are left out, so the
// normal plane's own drain is what is read. With the spring, the Dreadnought's
// G2 lost 5-6 times that.
void testAPartialDrainsAsItsBridgePredicts()
{
    const auto [a0, t1] = measuredA0AndT1();
    (void) t1;
    constexpr double rate = 48000.0;
    acustra::EngineParameters p;
    const double fa0 = Access::radiationPole(p, acustra::fittedPhysicalCalibration, a0)[0];
    const int note = static_cast<int>(std::lround(69.0 + 12.0 * std::log2(fa0 / 440.0) + 2.5));
    const auto decay = [&] (bool coupled, double& f0, double& predicted)
    {
        auto e = std::make_unique<Engine>();
        e->setParameters(p);
        e->prepare(rate, 64);
        e->setSympatheticStringsEnabled(false);
        e->setBridgeCouplingEnabled(coupled);
        e->noteOn(note, 0.72f);
        const int string = std::max(0, e->heldString(note));
        Access::silenceParallel(*e);
        f0 = 440.0 * std::exp2((note - 69) / 12.0);
        const double u = (string - 2.5) / 2;
        const auto y = mobility(Access::bridge(*e), f0, rate);
        const double z = Access::voices(*e)[std::size_t(string)].characteristicImpedance;
        predicted = 10.0 * std::log10(std::exp(1.0)) * 4.0 * z
            * (y[0] + 2.0 * u * y[1] + u * u * y[2]).real() * f0;
        std::vector<double> force;
        for (int n = 0; n < static_cast<int>(1.6 * rate); ++n)
        {
            float l = 0.0f, r = 0.0f;
            e->process(&l, &r, 1);
            force.push_back(e->getLastBridgeReactionForce());
        }
        // The fundamental's level in 100 ms Hann frames every 20 ms, and its
        // slope over 0.3-1.5 s.
        const int frame = static_cast<int>(0.1 * rate);
        std::vector<double> t, level;
        for (int start = static_cast<int>(0.25 * rate); start + frame <= static_cast<int>(force.size());
             start += static_cast<int>(0.02 * rate))
        {
            Complex sum {};
            for (int n = 0; n < frame; ++n)
            {
                const double w = 0.5 - 0.5 * std::cos(2.0 * pi * n / (frame - 1));
                sum += w * force[std::size_t(start + n)]
                     * std::polar(1.0, -2.0 * pi * f0 * (start + n) / rate);
            }
            t.push_back((start + 0.5 * frame) / rate);
            level.push_back(20.0 * std::log10(std::abs(sum) + 1.0e-30));
        }
        double st = 0, sl = 0, stt = 0, stl = 0;
        for (std::size_t i = 0; i < t.size(); ++i)
        {
            st += t[i]; sl += level[i]; stt += t[i] * t[i]; stl += t[i] * level[i];
        }
        const double n = static_cast<double>(t.size());
        return -(n * stl - st * sl) / (n * stt - st * st);
    };
    double f0 = 0.0, predicted = 0.0, unused = 0.0;
    const double coupled = decay(true, f0, predicted);
    const double rigid = decay(false, f0, unused);
    const double drain = coupled - rigid;
    std::cout << "MIDI " << note << " (" << f0 << " Hz, A0 " << fa0 << " Hz): drain "
              << drain << " dB/s through the junction, " << predicted
              << " dB/s from the bridge's own conductance\n";
    expect(drain < 2.0 * predicted + 1.0 && drain > 0.5 * predicted - 1.0,
           "a partial's bridge drain is not the bridge's own conductance");
}

void process(Engine& e, int frames, double* energy = nullptr, float* peak = nullptr);
double sectionFrequency(const auto& mode, double rate);

// The denominators configureBridge builds from a mode's float frequency and
// Steel's own bridge is g21's, the radiation's guitar: every bridge mode that
// is the same resonance as a radiation mode (the generator's twin) takes that
// mode's engine pole, frequency and Q to the float, under every Shape and
// Wood, so a partial on a radiation peak meets the same conductance peak.
// The anchor no longer leaves this bridge as fitted: the wide steel anchor
// and the plate-Q rule move it with the radiation.
void testSteelOwnBridgeSharesTheRadiationPoles()
{
    const auto& twins = acustra::detail::steelBridgeRadiationTwins;
    int paired = 0;
    for (const auto twin : twins) paired += twin >= 0;
    expect(paired == 18, "steel's own bridge does not twin its 18 resolved modes");
    double worst = 0;
    // The live transition starts on the same silent Spruce guitar for each
    // target Wood. Copy its pristine prepared value, including caches, clocks
    // and RNG; do not replace the distinct fresh construction under test.
    std::array<std::unique_ptr<Engine>, 4> liveStarts;
    for (const double rate : {8000.0, 44100.0, 48000.0, 96000.0})
      for (const float qScale : {.05f, 1.0f, 1.8f})
       for (int shape = 0; shape < 4; ++shape)
        for (int wood = 0; wood < 3; ++wood)
        {
            acustra::EngineParameters p;
            p.shape = static_cast<acustra::BodyShape>(shape);
            p.bodyMaterial = static_cast<acustra::BodyMaterial>(wood);
            auto e = std::make_unique<Engine>();
            auto calibration = acustra::fittedPhysicalCalibration;
            calibration.bodyQScale = qScale;
            e->setParameters(p); e->setPhysicalCalibration(calibration); e->prepare(rate, 64);
            const auto bridge = Access::bridge(*e);
            for (std::size_t i = 0; i < twins.size(); ++i)
            {
                if (twins[i] < 0) continue;
                const auto pole = Access::bodyPole(*e, twins[i]);
                const auto& mode = bridge.heaveModes[i];
                if (pole[1] == 0.0)
                {
                    expect(bridge.residueHeave[i] == 0.0f && bridge.residueRock[i] == 0.0f,
                           "a bridge twin rings above its radiation's host-rate cutoff");
                    continue;
                }
                // Coefficients of (z-p)(z-conj(p)), recovered from the
                // actual radiation pole; no prototype frequency/Q formula.
                const std::array<double, 2> expected { -2.0*pole[0],
                    pole[0]*pole[0]+pole[1]*pole[1] };
                worst = std::max({ worst,
                    std::abs(mode.denominator1-expected[0]),
                    std::abs(mode.denominator2-expected[1]) });
                const double immediate = -mode.numerator2/(1.0+mode.denominator2);
                const double dc = immediate + (mode.numerator1+mode.numerator2)
                    /(1.0+mode.denominator1+mode.denominator2);
                const double nyquist = immediate + (-mode.numerator1+mode.numerator2)
                    /(1.0-mode.denominator1+mode.denominator2);
                expect(std::abs(dc) < 1e-10 && std::abs(nyquist) < 1e-10,
                       "a shared mobility mode lost its DC or Nyquist zero");
            }
            if (rate != 48000.0 || qScale != 1.0f) continue;
            // Changing Wood live reaches the bridge as a fresh engine does.
            auto& start = liveStarts[std::size_t(shape)];
            if (!start)
            {
                auto first = p; first.bodyMaterial = acustra::BodyMaterial::Spruce;
                start = freshPrepared(first, 48000, 64);
            }
            auto live = std::make_unique<Engine>(*start);
            live->setParameters(p); process(*live, 64);
            const auto liveBridge = Access::bridge(*live);
            bool same = true;
            for (std::size_t i = 0; i < bridge.heaveModes.size(); ++i)
                same = same && liveBridge.heaveModes[i].denominator1 == bridge.heaveModes[i].denominator1
                            && liveBridge.heaveModes[i].denominator2 == bridge.heaveModes[i].denominator2;
            expect(same, "a live Wood change did not move steel's own bridge");
        }
    std::cout << "steel own bridge twin pole relative error=" << worst << '\n';
    // A one-ulp change of a float frequency or Q moves these by ~1e-7.
    expect(worst < 1e-12, "a twinned bridge mode is not its radiation mode's pole");
}

// Damped oscillation frequency from the actual digital polynomial roots.
double sectionFrequency(const auto& mode, double rate)
{
    const Complex pole = (-mode.denominator1
        + std::sqrt(Complex(mode.denominator1*mode.denominator1-4*mode.denominator2)))/2.0;
    return std::arg(pole)*rate/(2*pi);
}

// Shape moves a bridge bank by the same three class factors (A0 group, T1
// group, plate) as the radiation it belongs to, so each bridge mode must move
// as the radiation mode beside it does: the nearest one in log frequency, on
// the same side of the A0 group's 150 Hz limit. A bridge T1 fitted just over
// its radiation T1 once took the plate factor instead and landed 0.8-1.2
// semitones off it on the other Shapes (audit F9).
void testBridgeModesMoveWithTheirRadiationNeighbours()
{
    using namespace acustra::detail;
    const std::vector<MeasuredBridgeMode> bridgeModes(measuredSteelBridgeModes.begin(),
                                                      measuredSteelBridgeModes.end());
    std::vector<float> radiation;
    for (const auto& m : measuredSteelBodyModes) radiation.push_back(m.frequency);
    double worst = 0;
    int worstShape = -1;
    double worstHz = 0;
    acustra::EngineParameters p;
    const auto anchorShape = p.shape;
    auto anchor = std::make_unique<Engine>();
    anchor->setParameters(p); anchor->prepare(48000, 64);
    const auto anchorBridge = Access::bridge(*anchor);
    for (int shape = 0; shape < 4; ++shape)
    {
        if (static_cast<acustra::BodyShape>(shape) == anchorShape) continue;
        auto q = p; q.shape = static_cast<acustra::BodyShape>(shape);
        auto e = std::make_unique<Engine>();
        e->setParameters(q); e->prepare(48000, 64);
        const auto bridge = Access::bridge(*e);
        for (std::size_t i = 0; i < bridgeModes.size(); ++i)
        {
            const double measured = bridgeModes[i].frequency;
            if (measured > 0.4*48000) continue;
            std::size_t nearest = 0;
            for (std::size_t j = 1; j < radiation.size(); ++j)
                if (std::abs(std::log(radiation[j]/measured))
                    < std::abs(std::log(radiation[nearest]/measured)))
                    nearest = j;
            if ((measured < 150.0) != (radiation[nearest] < 150.0f)) continue;
            const auto designFrequency = [&] (const auto& mode)
            {
                if (steelBridgeRadiationTwins[i] >= 0) return sectionFrequency(mode, 48000);
                const double ratio = (1+mode.denominator1+mode.denominator2)
                                   /(1-mode.denominator1+mode.denominator2);
                return 48000/pi*std::atan(std::sqrt(ratio));
            };
            const double bridgeCents = 1200*std::log2(
                designFrequency(bridge.heaveModes[i])
                / designFrequency(anchorBridge.heaveModes[i]));
            const double radiationCents = 1200*std::log2(
                double(Access::radiationPole(q, Access::calibration(*e), int(nearest))[0])
                / Access::radiationPole(p, Access::calibration(*anchor), int(nearest))[0]);
            const double gap = std::abs(bridgeCents-radiationCents);
            if (gap > worst) { worst = gap; worstShape = shape; worstHz = measured; }
        }
    }
    std::cout << "bridge vs neighbouring radiation shape move, worst cents=" << worst
              << " (steel own, shape " << worstShape << ", " << worstHz << " Hz)\n";
    expect(worst < 0.5, "Shape moved a bridge mode by another class than its radiation neighbour");
}

// The steel blend (SteelBodyBlend.h): on steel's own bridge the bridge is
// B's aligned modes and the joint-pole body's modes below its band, each at
// its share, and on the Original guitar the radiation is g21's
// bank and the joint body's radiation below the band. Every section keeps a
// positive semidefinite residue matrix, so each string's sum stays positive
// real (testPhaseAndPassivity reads the digital bridge, and below for every
// Shape and Wood); here the parts, their levels and a long ring and a
// sustained strum, which must not grow.
void testSteelBlend()
{
    namespace d = acustra::detail;
    const double w = d::steelBlendJointBodyWeight;
    const bool joint = w > 0.0;
    std::size_t jointModes = 0, jointBridge = 0;
    for (const auto& mode : d::measuredSteelJointBodyModes)
        if (joint && mode.frequency < d::steelBlendJointBandHz)
        {
            ++jointModes;
            jointBridge += mode.heave > 0.0f || mode.rock > 0.0f;
        }
    const std::size_t own = d::measuredSteelBridgeModes.size();
    const int body = int(d::measuredSteelBodyModes.size() + jointModes);
    // B's share of its own mode at measured frequency hz: (1 - E) below E's
    // band, whole above it.
    const auto ownShare = [&] (float hz)
    {
        return float(hz < d::steelBlendJointBandHz ? 1.0 - w : 1.0);
    };

    acustra::EngineParameters p;
    auto e = std::make_unique<Engine>();
    e->setParameters(p); e->prepare(48000, 64);
    const auto bridge = Access::bridge(*e);
    const double scale = Access::calibration(*e).bridgeMobilityScale;
    expect(bridge.activeModeCount == int(own + jointBridge) + 1,
           "the blended bridge does not play each part's modes and the plate floor once");
    // Then the slots continuing the radiation above the fitted band.
    expect(Access::bodyCounts(*e)[0] == body + Access::continuationSlots
               && Access::bodyCounts(*e)[1] == int(d::measuredSteelBodyModes.size()),
           "the blended radiation does not play each part, g21's bank in order "
           "first, and its continuation");
    double worstLevel = 0.0, worstDefinite = 0.0;
    const auto level = [&] (std::size_t slot, const d::MeasuredBridgeMode& source, double share)
    {
        const double expected = source.heave * scale * share;
        worstLevel = std::max(worstLevel,
            std::abs(bridge.residueHeave[slot] - expected) / expected);
    };
    for (std::size_t i = 0; i < own; ++i)
        level(i, d::measuredSteelBridgeModes[i],
              ownShare(d::measuredSteelBridgeModes[i].frequency) * d::steelTopMobilityRatio);
    for (std::size_t i = 0, slot = own; i < d::measuredSteelJointBodyModes.size() && joint; ++i)
    {
        const auto& mode = d::measuredSteelJointBodyModes[i];
        if (!(mode.frequency < d::steelBlendJointBandHz) || !(mode.heave > 0.0f || mode.rock > 0.0f))
            continue;
        if (mode.heave > 0.0f)
            level(slot, { mode.frequency, mode.q, mode.heave, mode.cross, mode.rock },
                  w * d::steelJointTopMobilityRatio);
        ++slot;
    }
    for (std::size_t i = 0; i < bridge.heaveModes.size(); ++i)
    {
        const double h = bridge.residueHeave[i], c = bridge.residueCross[i], r = bridge.residueRock[i];
        expect(h >= 0.0 && r >= 0.0, "a blended bridge section has a negative residue");
        // Rank-one sections (h r = c^2) carry float rounding, 1e-7 of h r.
        if (h > 0.0 && r > 0.0)
            worstDefinite = std::min(worstDefinite, (h * r - c * c) / (h * r));
        else
            expect(c == 0.0, "a blended bridge section couples without rocking");
    }
    std::cout << "steel blend: " << bridge.activeModeCount - 1 << " bridge modes, "
              << Access::bodyCounts(*e)[0] << " radiation modes, worst part level error "
              << worstLevel << ", least relative residue determinant " << worstDefinite << '\n';
    expect(worstLevel < 1e-5, "a blended bridge part is not at its share");
    expect(worstDefinite >= -1e-6, "a blended bridge section is not positive semidefinite");

    // At each of B's aligned poles the port must keep at least that mode's
    // share of the conductance B's modes alone give it. The string drains
    // into the bridge itself, so the port is linear in the blend and a
    // passive part in parallel only adds conductance. While a spring to
    // ground stood in parallel (until 2026-10-10) the port was (Y^-1 +
    // K/s)^-1, whose peaks sat at the summed Y's zeros, and another guitar's
    // measured bridge, unaligned, blended in at 0.3 left 0.26-0.49 of it at
    // 100 and 178-190 Hz (Docs/decisions.md); this keeps any termination
    // that is not linear in the bridge from doing that again.
    {
        std::vector<float> shares;
        for (const auto& mode : d::measuredSteelBridgeModes)
            shares.push_back(ownShare(mode.frequency));
        const auto poles = Access::ownBridgePoles(*e);
        std::vector<std::array<float, 6>> blended(poles.size());
        for (std::size_t k = 0; k < poles.size(); ++k)
            for (int s = 0; s < 6; ++s)
                blended[k][std::size_t(s)] = Access::port(*e, poles[k], s).real();
        Access::keepOwnBridgeOnly(*e, shares);
        double worstPort = 1e9; float worstAt = 0.0f;
        for (std::size_t k = 0; k < poles.size(); ++k)
            for (int s = 0; s < 6; ++s)
            {
                const double alone = Access::port(*e, poles[k], s).real();
                if (!(alone > 0.0)) continue;
                const double ratio = blended[k][std::size_t(s)] / alone / shares[k];
                if (ratio < worstPort) { worstPort = ratio; worstAt = poles[k]; }
            }
        std::cout << "steel blend: " << poles.size() << " own-bridge poles, least port "
                  << "conductance over B's alone, per its share, " << worstPort << " at "
                  << worstAt << " Hz\n";
        expect(!poles.empty() && poles.size() == own, "the tuning table does not start with B's own modes");
        expect(worstPort >= 1.0,
               "a blended part pulls the string's drain off one of B's aligned poles");
    }

    // Every Shape and Wood: the digital bridge stays passive at every string
    // (60 Hz to 10 kHz), every bridge section and body mode is stable, and a
    // chord left to ring decays.
    {
        double least = 0.0, largestBody = 0.0, largestBridge = 0.0, worstRing = 0.0;
        for (int shape = 0; shape < 4; ++shape)
            for (int wood = 0; wood < 3; ++wood)
            {
                acustra::EngineParameters q;
                q.shape = static_cast<acustra::BodyShape>(shape);
                q.bodyMaterial = static_cast<acustra::BodyMaterial>(wood);
                q.outputGain = 0.04f;
                auto x = std::make_unique<Engine>();
                x->setParameters(q); x->prepare(48000, 64);
                const auto b = Access::bridge(*x);
                for (int bin = 0; bin < 400; ++bin)
                {
                    const auto y = mobility(b, 60 * std::pow(10000.0 / 60, bin / 399.0), 48000);
                    for (int string = 0; string < 6; ++string)
                    {
                        const double u = (string - 2.5) / 2;
                        least = std::min(least, (y[0] + 2 * u * y[1] + u * u * y[2]).real());
                    }
                }
                for (std::size_t i = 0; i < b.heaveModes.size(); ++i)
                {
                    // Roots of 1 + d1 z^-1 + d2 z^-2.
                    const Complex d1 = b.heaveModes[i].denominator1, d2 = b.heaveModes[i].denominator2;
                    const Complex root = std::sqrt(d1 * d1 - 4.0 * d2);
                    largestBridge = std::max({ largestBridge, std::abs((-d1 + root) / 2.0),
                                               std::abs((-d1 - root) / 2.0) });
                }
                largestBody = std::max(largestBody, Access::bodyPoleRadius(*x));
                for (int note : { 40, 45, 50, 55, 59, 64 }) x->noteOn(note, 1.0f);
                double first = 0.0, last = 0.0;
                process(*x, 48000, &first);
                process(*x, 48000 * 7, nullptr);
                process(*x, 48000, &last);
                worstRing = std::max(worstRing, last / first);
            }
        std::cout << "steel blend, every Shape and Wood: least string mobility real " << least
                  << ", largest bridge pole radius " << largestBridge << ", largest body pole radius "
                  << largestBody << ", ring second 9 over second 1 " << worstRing << '\n';
        expect(least >= -2e-6, "a Shape or Wood made the blended bridge active");
        expect(largestBridge < 1.0 && largestBody < 1.0, "a Shape or Wood made a blended mode unstable");
        expect(worstRing < 0.1, "a Shape or Wood's blended ring did not decay");
    }

    // A full chord left to ring for 20 s and a strum every 250 ms for 20 s:
    // no one-second window louder than every earlier one after the first
    // three, and the sustained level not creeping up.
    for (int sustained = 0; sustained < 2; ++sustained)
    {
        p.outputGain = 0.04f;
        auto ring = std::make_unique<Engine>();
        ring->setParameters(p); ring->prepare(48000, 64);
        const std::array<std::array<int, 6>, 2> chords {{ { 40, 47, 52, 56, 59, 64 },
                                                          { 43, 47, 50, 55, 59, 67 } }};
        std::vector<double> seconds;
        for (int second = 0, strum = 0; second < 20; ++second)
        {
            double energy = 0.0;
            for (int quarter = 0; quarter < 4; ++quarter)
            {
                if ((second == 0 && quarter == 0) || sustained)
                {
                    if (strum > 0)
                        for (int note : chords[std::size_t((strum - 1) % 2)]) ring->noteOff(note);
                    for (int note : chords[std::size_t(strum % 2)]) ring->noteOn(note, sustained ? 0.8f : 1.0f);
                    ++strum;
                }
                process(*ring, 12000, &energy);
            }
            seconds.push_back(energy);
        }
        double rise = 0.0, runningMax = std::max({ seconds[0], seconds[1], seconds[2] });
        for (std::size_t k = 3; k < seconds.size(); ++k)
        {
            rise = std::max(rise, seconds[k] / runningMax);
            runningMax = std::max(runningMax, seconds[k]);
        }
        const double late = sustained ? (seconds[16] + seconds[17] + seconds[18] + seconds[19])
                                          / (seconds[4] + seconds[5] + seconds[6] + seconds[7])
                                      : seconds[19] / runningMax;
        std::cout << "steel blend " << (sustained ? "sustained strums" : "free ring")
                  << ": worst window over the running maximum " << rise
                  << (sustained ? ", seconds 16-20 over 4-8 " : ", last second over loudest ")
                  << late << '\n';
        if (sustained)
            expect(late < 1.25, "the blend's level crept up under sustained strumming");
        else
            expect(rise <= 1.0 && late < 1e-2, "the blend's free ring grew or did not decay");
    }
}

// The joint-pole body's retained modes (E, below its band) under the audit's
// construction-coherence rule (Docs/decisions.md, 2026-09-29): each of them
// that carries a bridge residue must drain the strings on its own radiation
// resonance under every Shape and Wood, at 44.1, 48 and 96 kHz, and a live
// Shape or Wood change must reach the bridge as a fresh engine does. The
// bridge section is prewarped bilinear, the body mode impulse-invariant, so
// each is read back to its analog frequency and Q and compared. Every
// blended section's residue matrix stays positive semidefinite under every
// Shape and Wood (testSteelBlend checks the default), and the strings' port
// stays passive (testSteelBlend, testPhaseAndPassivity).
void testSteelBlendJointBridgeRingsOnItsRadiation()
{
    namespace d = acustra::detail;
    if (!(d::steelBlendJointBodyWeight > 0.0f))
        return;
    const std::size_t own = d::measuredSteelBridgeModes.size();
    // (body slot, bridge slot) for each retained joint mode with a bridge
    // residue: the body's kept modes follow g21's bank, the bridge's follow
    // B's.
    std::vector<std::array<int, 2>> pairs;
    {
        int body = int(d::measuredSteelBodyModes.size()), bridge = int(own);
        for (const auto& mode : d::measuredSteelJointBodyModes)
        {
            if (!(mode.frequency < d::steelBlendJointBandHz)) continue;
            if (mode.heave > 0.0f || mode.rock > 0.0f) pairs.push_back({ body, bridge++ });
            ++body;
        }
    }
    expect(pairs.size() == 8, "the retained joint body no longer drains through 8 bridge modes");
    double worstCents = 0.0, worstQ = 0.0, worstDefinite = 0.0;
    int liveMismatches = 0;
    std::unique_ptr<Engine> liveStart;
    for (int rate : { 44100, 48000, 96000 })
        for (int shape = 0; shape < 4; ++shape)
            for (int wood = 0; wood < 3; ++wood)
            {
                acustra::EngineParameters p;
                p.shape = static_cast<acustra::BodyShape>(shape);
                p.bodyMaterial = static_cast<acustra::BodyMaterial>(wood);
                auto e = std::make_unique<Engine>();
                e->setParameters(p); e->prepare(rate, 64);
                const auto bridge = Access::bridge(*e);
                for (const auto& [bodySlot, bridgeSlot] : pairs)
                {
                    const auto pole = Access::bodyPole(*e, bodySlot);
                    const double radius = std::hypot(pole[0], pole[1]);
                    const double bodyHz = std::atan2(pole[1], pole[0]) * rate / (2.0 * pi);
                    const double bodyQ = -pi * bodyHz / (rate * std::log(radius));
                    const auto& mode = bridge.heaveModes[std::size_t(bridgeSlot)];
                    const double bridgeHz = sectionFrequency(mode, rate);
                    const double bridgeQ = -2.0*pi*bridgeHz
                        / (rate*std::log(mode.denominator2));
                    worstCents = std::max(worstCents, std::abs(1200.0 * std::log2(bridgeHz / bodyHz)));
                    worstQ = std::max(worstQ, std::abs(bridgeQ / bodyQ - 1.0));
                }
                for (std::size_t i = 0; i < bridge.heaveModes.size(); ++i)
                {
                    const double h = bridge.residueHeave[i], c = bridge.residueCross[i],
                                 r = bridge.residueRock[i];
                    expect(h >= 0.0 && r >= 0.0, "a blended bridge section has a negative residue");
                    if (h > 0.0 && r > 0.0)
                        worstDefinite = std::min(worstDefinite, (h * r - c * c) / (h * r));
                }
                if (rate != 48000) continue;
                // Live: from the default Dreadnought/Spruce to this Shape and Wood.
                if (!liveStart)
                    liveStart = freshPrepared(acustra::EngineParameters {}, rate, 64);
                auto live = std::make_unique<Engine>(*liveStart);
                live->setParameters(p); process(*live, 64);
                const auto liveBridge = Access::bridge(*live);
                for (const auto& pair : pairs)
                {
                    const auto slot = std::size_t(pair[1]);
                    liveMismatches += liveBridge.heaveModes[slot].denominator1 != bridge.heaveModes[slot].denominator1
                        || liveBridge.heaveModes[slot].denominator2 != bridge.heaveModes[slot].denominator2
                        || liveBridge.residueHeave[slot] != bridge.residueHeave[slot];
                    const auto a = Access::bodyPole(*live, pair[0]), b = Access::bodyPole(*e, pair[0]);
                    liveMismatches += a[0] != b[0] || a[1] != b[1];
                }
            }
    std::cout << "steel blend joint bridge vs its radiation, every Shape, Wood and rate: worst "
              << worstCents << " cents, worst Q ratio error " << worstQ
              << ", least relative residue determinant " << worstDefinite
              << ", live mismatches " << liveMismatches << '\n';
    expect(worstCents < 0.01, "a retained joint bridge mode left its radiation resonance");
    expect(worstQ < 5e-3, "a retained joint bridge mode's Q left its radiation's");
    expect(worstDefinite >= -1e-6, "a Shape or Wood made a blended bridge section indefinite");
    expect(liveMismatches == 0, "a live Shape or Wood change did not reach the joint body");
}

void process(Engine& e, int frames, double* energy, float* peak)
{
    std::array<float,64> left {}, right {};
    while (frames > 0)
    {
        const int count = std::min(frames,64);
        e.process(left.data(),right.data(),count);
        for (int i = 0; i < count; ++i)
        {
            expect(std::isfinite(left[i]) && std::isfinite(right[i]),
                   "shape transition produced nonfinite audio");
            if (energy) *energy += double(left[i])*left[i]+double(right[i])*right[i];
            if (peak) *peak = std::max(*peak,std::max(std::abs(left[i]),std::abs(right[i])));
        }
        frames -= count;
    }
}

// A string's loop is its own stopped length and nothing else since 1.9.51,
// so a new body changes the bridge under the string and leaves the string
// alone. Until 1.9.50 each loop was also retuned to the new bridge's phase
// and coupled pair here, and this test held that retune.
void testShapeLeavesTheStringsAndTheirTails()
{
    {
        acustra::EngineParameters p;
        auto e = std::make_unique<Engine>();
        e->setParameters(p); e->prepare(48000,64); e->setStringPerChannelMode(true);
        e->noteOn(43,.8f,1); e->noteOn(60,.8f,4);
        process(*e,2400);
        e->noteOn(45,.8f,1); e->noteOn(62,.8f,4);
        process(*e,64);
        const auto before = Access::voices(*e);
        int tailCount = 0;
        for (int i = 0; i < 6; ++i)
            tailCount += before[i].tailActive;
        expect(tailCount == 2,"shape fixture did not retain both repluck tails");
        const float forceBefore = e->getLastBridgeReactionForce();
        p.shape = acustra::BodyShape::Parlor;
        e->setParameters(p);
        const auto& after = Access::voices(*e);
        for (int i = 0; i < 6; ++i)
        {
            expect(after[i].played == before[i].played
                && after[i].midiNote == before[i].midiNote
                && after[i].ownerCount == before[i].ownerCount,
                "shape changed note ownership");
            expect(after[i].loops[0].delay == before[i].loops[0].delay
                && after[i].loops[0].currentDelay == before[i].loops[0].currentDelay,
                "shape reset or jumped the stored string wave");
            expect(after[i].tailActive == before[i].tailActive
                && after[i].tailLoop.delay == before[i].tailLoop.delay
                && after[i].tailDamping == before[i].tailDamping
                && after[i].tailCharacteristicImpedance == before[i].tailCharacteristicImpedance,
                "shape discarded or changed a retained tail's own state");
            expect(after[i].loops[0].targetDelay == before[i].loops[0].targetDelay
                && after[i].loops[1].targetDelay == before[i].loops[1].targetDelay,
                "shape retuned a string whose stopped length did not change");
        }
        // The rebuilt bridge fades its load, so nothing steps at the junction
        // and the bridge derivatives are not carried across one: carried
        // across anyway, they replaced a sample of the bridge's motion with
        // a straight line, a tick of its own (1.9.3).
        expect(!Access::rebasePending(*e),"shape carried the bridge derivatives across a step that is not there");
        process(*e,1);
        // The load change is still not instantaneous bridge motion, nor did
        // the bridge stop: the force carries on, where it once reported
        // none, a one-sample hole heard as a tick (F14).
        expect(std::abs(e->getLastBridgeReactionForce())
                   <= 2.0f*std::abs(forceBefore)+1e-6f
               && (forceBefore == 0.0f || e->getLastBridgeReactionForce() != 0.0f),
               "shape emitted the load change as a force impulse or dropped the force");
        process(*e,9600);
        for (const auto& voice : Access::voices(*e))
            expect(std::abs(voice.loops[0].targetDelay-voice.loops[0].currentDelay)<.02f,
                   "string delay did not stay settled after a shape change");
        e->noteOn(67,.75f,6);
        expect(Access::voices(*e)[5].midiNote == 67,
               "new note did not use the selected shape instrument");
        auto fresh = std::make_unique<Engine>();
        fresh->setParameters(p); fresh->prepare(48000,64);
        fresh->setStringPerChannelMode(true);
        // This comparison isolates construction tuning. The live engine has
        // a moving hand; the fresh engine must use the same actual contact
        // rather than its independent first-pluck posture. Otherwise the
        // physical attack-pitch transient legitimately changes targetDelay.
        Access::sharePickingContact(*e, *fresh);
        fresh->noteOn(67,.75f,6);
        expect(Access::voices(*e)[5].loops[0].targetDelay
                   == Access::voices(*fresh)[5].loops[0].targetDelay,
               "new note retained the previous shape's tuning compensation");
    }
}

// A construction switched under a ringing chord must not tick: above 5 kHz,
// the largest 2 ms RMS in the 100 ms after the switch stays within 6 dB of
// the louder of the two steady settings, or under -95 dBFS where both are
// quieter than that. Rebuilding the bridge used to zero every mode and to
// report no bridge motion for a sample, 20-48 dB over both (audit F14).
// A second later the chord's own sound up there has faded, so a retune's
// flash stands out: each retuned string's pull on the saddle set off at
// full slope, a corner heard as a click 2.2-3.9 dB over both settings at
// 44.1 and 48 kHz; eased in through two stages it stands at most 1.1 dB over
// (AcustraEngine::process), and was held to 2. That 1.1 was read against a
// Finger chord whose every period carried a kink at the bridge (to 1.9.44):
// with it gone the chord stands 8.5 dB lower up there a second on, -92.4 and
// -94.5 dBFS here, and the flash, itself 4 dB lower at -87.9 and -89.9, is
// 4.5 and 4.6 dB over it. Held to 5: the flash did not grow, its cover fell.
// 1.9.47 gave the wound strings the plain steel's bending loss, so what the
// retune shakes loose on them is no longer gone within the window: switching
// back to standard at 44.1 kHz flashes at -82.5 dBFS (was -87.9) over the
// same -92.5 cover, 10.0 dB, still under the chord's own top half a second
// in (-78.8); at 48 kHz it stays 4.5. Held to 10.5.
struct SwitchCase
{
    const char* name;
    acustra::EngineParameters from;
    acustra::EngineParameters to;
    double allowedDb;
    double seconds = 0.5;
};

std::vector<float> renderSwitch(const acustra::EngineParameters& from,
                                const acustra::EngineParameters* to,
                                int rate, double switchAt, double seconds)
{
    auto e = std::make_unique<Engine>();
    e->setParameters(from); e->prepare(rate, 256);
    const int n = static_cast<int>(seconds * rate);
    std::vector<float> mono(static_cast<std::size_t>(n));
    std::array<float, 256> left {}, right {};
    const int switchSample = static_cast<int>(switchAt * rate);
    e->beginStrum();
    const std::array<int, 6> chord { 40, 47, 52, 56, 59, 64 };
    for (std::size_t k = 0; k < chord.size(); ++k)
        e->noteOn(chord[k], 0.8f, 1, static_cast<int>(k) * 300, true);
    for (int pos = 0; pos < n; pos += 256)
    {
        const int count = std::min(256, n - pos);
        if (to != nullptr && switchSample >= pos && switchSample < pos + count)
            e->setParameters(*to);
        e->process(left.data(), right.data(), count);
        for (int i = 0; i < count; ++i)
            mono[static_cast<std::size_t>(pos + i)] = left[static_cast<std::size_t>(i)]
                + right[static_cast<std::size_t>(i)];
    }
    return mono;
}

double highBandPeakDb(const std::vector<float>& x, int rate, double from, double to)
{
    // Fourth-order Butterworth high-pass at 5 kHz, then the largest 2 ms RMS.
    std::array<std::array<double, 5>, 2> section {};
    const std::array<double, 2> qs { 0.54119610, 1.30656296 };
    for (std::size_t k = 0; k < 2; ++k)
    {
        const double w = 2*pi*5000/rate, c = std::cos(w), a = std::sin(w)/(2*qs[k]), a0 = 1+a;
        section[k] = { (1+c)/2/a0, -(1+c)/a0, (1+c)/2/a0, -2*c/a0, (1-a)/a0 };
    }
    std::array<double, 4> z {};
    std::vector<double> y(x.size());
    for (std::size_t i = 0; i < x.size(); ++i)
    {
        double v = x[i];
        for (std::size_t k = 0; k < 2; ++k)
        {
            const auto& b = section[k];
            const double out = b[0]*v + z[2*k];
            z[2*k] = b[1]*v - b[3]*out + z[2*k+1];
            z[2*k+1] = b[2]*v - b[4]*out;
            v = out;
        }
        y[i] = v*v;
    }
    const int window = static_cast<int>(0.002*rate);
    double best = 1e-30;
    for (int start = static_cast<int>(from*rate); start + window <= static_cast<int>(to*rate); start += window/2)
    {
        double sum = 0;
        for (int i = start; i < start + window; ++i) sum += y[static_cast<std::size_t>(i)];
        best = std::max(best, sum/window);
    }
    return 10*std::log10(best);
}

void testConstructionSwitchesDoNotTick()
{
    using acustra::EngineParameters;
    using acustra::BodyShape;
    EngineParameters steel;
    steel.shape = BodyShape::Dreadnought;
    steel.outputGain = 0.2f;
    const auto with = [] (EngineParameters p, auto change) { change(p); return p; };
    const std::vector<SwitchCase> cases {
        { "steel Shape", steel, with(steel, [] (auto& p) { p.shape = BodyShape::Parlor; }), 6.0 },
        { "steel Wood", steel, with(steel, [] (auto& p) { p.bodyMaterial = acustra::BodyMaterial::Maple; }), 6.0 },
        { "steel Tuning", steel, with(steel, [] (auto& p) { p.tuning = acustra::Tuning::Dadgad; }), 6.0 },
        { "steel Tuning a second on", steel, with(steel, [] (auto& p) { p.tuning = acustra::Tuning::Dadgad; }), 5.0, 1.0 },
        { "steel Tuning back a second on", with(steel, [] (auto& p) { p.tuning = acustra::Tuning::Dadgad; }), steel, 10.5, 1.0 },
    };
    double worst = -1e9;
    const char* worstName = "";
    for (int rate : { 44100, 48000 })
        for (const auto& c : cases)
        {
            const double at = std::ceil(c.seconds*rate/256)*256/rate;
            const auto a = renderSwitch(c.from, nullptr, rate, at, at + 0.11);
            const auto b = renderSwitch(c.to, nullptr, rate, at, at + 0.11);
            const auto switched = renderSwitch(c.from, &c.to, rate, at, at + 0.11);
            const double steady = std::max({ highBandPeakDb(a, rate, at, at + 0.1),
                                             highBandPeakDb(b, rate, at, at + 0.1), -95.0 });
            const double excess = highBandPeakDb(switched, rate, at, at + 0.1) - steady;
            if (excess - c.allowedDb > worst) { worst = excess - c.allowedDb; worstName = c.name; }
            expect(excess <= c.allowedDb,
                   (std::string(c.name) + " switched under a chord ticked "
                    + std::to_string(excess) + " dB over its steady sound above 5 kHz").c_str());
        }
    std::cout << "construction switch tick, worst margin over its bound " << worst
              << " dB (" << worstName << ")\n";
}

// Independent windowed Fourier observer. The original pitch search evaluated
// the same Hann weights and a transcendental oscillator for every sample of
// every trial frequency. Keep the identical samples, window, frequencies and
// search, but prepare the window once and advance exp(-j*w*n) by a unit-circle
// recurrence. Re-anchor every 256 samples to bound accumulated roundoff.
// testPitchProbeMatchesDirectFourierSum checks the original direct formula.
class HannPitchProbe
{
public:
    HannPitchProbe(const std::vector<double>& signal, int first, int last, double rate)
        : first_(first), rate_(rate), weighted_(std::size_t(last-first))
    {
        for (int index = first; index < last; ++index)
        {
            const double weight = 0.5 - 0.5*std::cos(2*pi*(index-first)/(last-first));
            weighted_[std::size_t(index-first)] = weight * signal[std::size_t(index)];
        }
    }

    Complex coefficient(double frequency) const
    {
        const double angle = -2*pi*frequency/rate_;
        const Complex step = std::polar(1.0, angle);
        Complex sum {};
        for (std::size_t first = 0; first < weighted_.size(); first += 256)
        {
            auto oscillator = std::polar(1.0, angle*(first_+double(first)));
            const std::size_t last = std::min(first+256, weighted_.size());
            for (std::size_t index = first; index < last; ++index)
            {
                sum += weighted_[index] * oscillator;
                oscillator *= step;
            }
        }
        return sum;
    }

    double power(double frequency) const { return std::norm(coefficient(frequency)); }

private:
    int first_;
    double rate_;
    std::vector<double> weighted_;
};

void testPitchProbeMatchesDirectFourierSum()
{
    struct Case { double rate; int first, count; double frequency; };
    // Include the production one-second / one-second-offset window, a
    // near-Nyquist oscillator, a partial last re-anchor block and a low tone.
    constexpr std::array cases {
        Case { 48000, 48000, 48000, 196.37 },
        Case { 48000, 48000, 48000, 23999.25 },
        Case { 44100, 137, 1001, 1.125 },
        Case { 96000, 50000, 8192, 3147.25 }
    };
    double worst = 0.0;
    for (const auto& c : cases)
    {
        const int last = c.first+c.count;
        std::vector<double> signal(std::size_t(last), 0.0);
        for (int i = c.first; i < last; ++i)
        {
            const double t = double(i-c.first)/c.rate;
            // Incommensurate tones, decay and a deterministic broad-band
            // component expose phase, indexing, window and cancellation errors.
            const unsigned bits = static_cast<unsigned>(i)*1664525u+1013904223u;
            const double noise = double(bits & 65535u)/32768.0-1.0;
            signal[std::size_t(i)] = std::exp(-2.7*t)
                * (0.41*std::sin(2*pi*196.37*t+0.3)
                   + 0.23*std::cos(2*pi*3147.25*t-0.7)) + 0.013*noise;
        }
        const HannPitchProbe probe(signal, c.first, last, c.rate);
        Complex direct {};
        double scale = 0.0;
        for (int i = c.first; i < last; ++i)
        {
            // Deliberately retain the old expression and multiplication order
            // here rather than borrowing the recurrence or its stored window.
            const double w = 0.5-0.5*std::cos(2*pi*(i-c.first)/c.count);
            const double value = w*signal[std::size_t(i)];
            direct += value*std::polar(1.0, -2*pi*c.frequency*i/c.rate);
            scale += std::abs(value);
        }
        const double error = std::abs(probe.coefficient(c.frequency)-direct)
            / std::max(scale, 1e-30);
        worst = std::max(worst, error);
        // L1 normalization remains meaningful at spectral nulls, unlike a
        // relative error divided by a nearly zero Fourier coefficient.
        expect(error < 1e-10, "pitch observer differs from the direct Fourier sum");
    }
    std::cout << "pitch observer recurrence vs direct sum, normalized error " << worst << '\n';
}

// A note near a strong, lossy low bridge or body mode is pulled a few cents
// from its request (README, Known gaps; audit F15): the loop is tuned to
// the bridge's reflection phase at the note, not to the damped pole. Keep
// that within 5 cents on the notes that pull most, measured as sustained
// pitch (1-2 s) against the same note with the bridge decoupled.
double sustainedPitchHz(const acustra::EngineParameters& p, int note, bool coupled)
{
    auto e = std::make_unique<Engine>();
    e->setParameters(p); e->prepare(48000, 256);
    e->setBridgeCouplingEnabled(coupled);
    e->noteOn(note, 0.8f);
    const int n = static_cast<int>(2.0 * 48000);
    std::vector<double> x(static_cast<std::size_t>(n));
    std::array<float, 256> left {}, right {};
    for (int pos = 0; pos < n; pos += 256)
    {
        e->process(left.data(), right.data(), 256);
        for (int i = 0; i < 256 && pos + i < n; ++i)
            x[static_cast<std::size_t>(pos + i)] = double(left[static_cast<std::size_t>(i)])
                + right[static_cast<std::size_t>(i)];
    }
    const int a = 48000, b = n;
    const HannPitchProbe probe(x, a, b, 48000.0);
    const auto power = [&] (double f) { return probe.power(f); };
    const double nominal = 440*std::exp2((note-69)/12.0);
    double best = nominal, bestPower = -1;
    for (int cents = -20; cents <= 20; ++cents)
    {
        const double f = nominal*std::exp2(cents/1200.0);
        const double pw = power(f);
        if (pw > bestPower) { bestPower = pw; best = f; }
    }
    double low = best*std::exp2(-1/1200.0), high = best*std::exp2(1/1200.0);
    for (int step = 0; step < 30; ++step)
    {
        const double m1 = low + 0.382*(high-low), m2 = low + 0.618*(high-low);
        if (power(m1) > power(m2)) high = m2; else low = m1;
    }
    return 0.5*(low+high);
}

void testCoupledPitchPullIsBounded()
{
    struct Case { const char* name; acustra::BodyShape shape; acustra::BodyMaterial wood; int note; };
    const Case cases[] {
        { "steel Jumbo G3", acustra::BodyShape::Jumbo, acustra::BodyMaterial::Spruce, 55 },
    };
    double worst = 0;
    for (const auto& c : cases)
    {
        acustra::EngineParameters p;
        p.shape = c.shape;
        p.bodyMaterial = c.wood;
        const double cents = 1200*std::log2(sustainedPitchHz(p, c.note, true)
                                            / sustainedPitchHz(p, c.note, false));
        std::cout << "coupled pitch pull, " << c.name << ": " << cents << " cents\n";
        worst = std::max(worst, std::abs(cents));
    }
    expect(worst < 5.0, "the bridge pulled a note 5 cents or more from its request");
}

// Note to note, the radiated level of single notes (1 s RMS, E2-C6) is
// rougher than the open recordings': RMS deviation from a seven-note
// neighbourhood 3.0-3.7 dB finger-played against 1.8 (Eastman E1D fingered)
// to 2.4 (Iowa classical mf), the deepest one-note hole 7.8-11.2 dB against
// 4.4-9.3 (audit F40; README Known gaps). It is the measured bodies'
// single-point near-field microphone responses (same-sign modal pairs such
// as g21's 515 and 589 Hz leave an antiresonance under C#5 at the bridge
// microphone), not an engine fault, and it is left as measured; this keeps
// it from getting worse unnoticed. The capture voicing (2026-10-01,
// CaptureVoicingData.h) brought the steel Dreadnought from 3.28 to 2.71 dB
// and its deepest hole from 9.13 to 5.45 dB, and the bounds follow it, so
// a change that undoes that gain fails here.
void testNoteToNoteLevelSpreadIsBounded()
{
    struct Case { const char* name; acustra::BodyShape shape; acustra::BodyMaterial wood; float velocity; };
    const Case cases[] {
        { "steel Dreadnought", acustra::BodyShape::Dreadnought, acustra::BodyMaterial::Spruce, 91.0f/127.0f },
    };
    for (const auto& c : cases)
    {
        acustra::EngineParameters p;
        p.shape = c.shape; p.bodyMaterial = c.wood;
        // All 45 notes begin at the identical silent prepared state. A value
        // copy avoids solving that same setup 45 times while retaining each
        // note's fresh clocks, controllers, RNG and empty wave histories.
        const auto pristine = freshPrepared(p, 48000, 256);
        std::array<double, 45> level {};
        int paritySamples = 0;
        for (int note = 40; note <= 84; ++note)
        {
            auto e = std::make_unique<Engine>(*pristine);
            e->noteOn(note, c.velocity);
            double energy = 0;
            if (note == 40 || note == 64 || note == 84)
            {
                // A genuinely constructed and prepared reference guards the
                // fixture optimization at both register ends and the open E.
                // Compare the complete one-second stereo render byte for byte.
                auto fresh = freshPrepared(p, 48000, 256);
                fresh->noteOn(note, c.velocity);
                std::array<float, 64> left {}, right {}, freshLeft {}, freshRight {};
                bool exact = true;
                for (int done = 0; done < 48000; done += 64)
                {
                    e->process(left.data(), right.data(), 64);
                    fresh->process(freshLeft.data(), freshRight.data(), 64);
                    exact &= std::memcmp(left.data(), freshLeft.data(), sizeof(left)) == 0
                        && std::memcmp(right.data(), freshRight.data(), sizeof(right)) == 0;
                    for (int i = 0; i < 64; ++i)
                    {
                        expect(std::isfinite(left[std::size_t(i)]) && std::isfinite(right[std::size_t(i)]),
                               "shape transition produced nonfinite audio");
                        energy += double(left[std::size_t(i)])*left[std::size_t(i)]
                            + double(right[std::size_t(i)])*right[std::size_t(i)];
                    }
                    paritySamples += 64;
                }
                expect(exact, "a pristine copied note fixture differs from fresh preparation");
            }
            else
                process(*e, 48000, &energy);
            level[static_cast<std::size_t>(note-40)] = 10*std::log10(energy/48000);
        }
        double squares = 0; int count = 0; double hole = 0;
        for (int i = 0; i < 45; ++i)
        {
            double sum = level[static_cast<std::size_t>(i)]; int n = 1;
            for (int j = std::max(0, i-3); j <= std::min(44, i+3); ++j)
                if (j != i) { sum += level[static_cast<std::size_t>(j)]; ++n; }
            if (n >= 4) { const double d = level[static_cast<std::size_t>(i)] - sum/n; squares += d*d; ++count; }
            if (i > 0 && i < 44)
                hole = std::max(hole, 0.5*(level[static_cast<std::size_t>(i-1)]
                    + level[static_cast<std::size_t>(i+1)]) - level[static_cast<std::size_t>(i)]);
        }
        const double rough = std::sqrt(squares/count);
        std::cout << "note-to-note level, " << c.name << ": rough " << rough
                  << " dB, deepest hole " << hole << " dB\n";
        std::cout << "pristine note fixtures vs fresh preparation: " << paritySamples
                  << " stereo frames byte-identical\n";
        expect(rough < 3.2, "note-to-note level grew rougher than 3.2 dB");
        expect(hole < 8.0, "a single note fell 8 dB or more under its neighbours");
    }
}

void testStaticWorkAndRapidChanges()
{
    double minimumWork = 0;
    float maximumPeak = 0;
    for (int rate : { 8000, 48000, 96000 })
        for (int capture = 0; capture < 2; ++capture)
        {
            acustra::EngineParameters p;
            p.capture = capture == 0 ? acustra::CaptureType::StereoMic
                                    : acustra::CaptureType::Piezo;
            for (int shape = 0; shape < 4; ++shape)
            {
                p.shape = static_cast<acustra::BodyShape>(shape);
                auto e = std::make_unique<Engine>(); e->setParameters(p); e->prepare(rate,64);
                for (int note : {40,47,52,55,59,64}) e->noteOn(note,.82f);
                double work = 0;
                for (int n = 0; n < rate/8; ++n)
                {
                    float left,right; e->process(&left,&right,1);
                    work += e->getLastBridgeBodyPower()/rate;
                    minimumWork = std::min(minimumWork,work);
                    expect(std::isfinite(left) && std::isfinite(right),"shaped chord was nonfinite");
                    maximumPeak = std::max(maximumPeak,std::max(std::abs(left),std::abs(right)));
                }
                expect(work>=-1e-12,"static shape body generated net energy");
                for (int next : { 3,0,2,1,3,0 })
                {
                    p.shape = static_cast<acustra::BodyShape>(next);
                    e->setParameters(p); process(*e,64,nullptr,&maximumPeak);
                }
                process(*e,rate/8,nullptr,&maximumPeak);
                expect(Access::bodySettled(*e,acustra::BodyShape::Parlor),
                       "rapid shape changes lost the final body selection");
                e->allSoundOff(); double remaining = 0; process(*e,512,&remaining);
                expect(remaining == 0,"shape changes left sound after panic");
            }
        }
    std::cout << "shape static minimum body work=" << minimumWork
              << " transition/capture peak=" << maximumPeak << '\n';
    expect(minimumWork>=-1e-12,"static shape body work went negative");
    expect(maximumPeak<.89f,"shape changes relied on the output limiter");
}
}

// In-place radix-2 FFT, forward.
void fft(std::vector<Complex>& data)
{
    const std::size_t size = data.size();
    for (std::size_t i = 1, j = 0; i < size; ++i)
    {
        std::size_t bit = size >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j)
            std::swap(data[i], data[j]);
    }
    for (std::size_t length = 2; length <= size; length <<= 1)
    {
        const auto root = std::polar(1.0, -2.0 * pi / double(length));
        for (std::size_t start = 0; start < size; start += length)
        {
            Complex twiddle { 1.0, 0.0 };
            for (std::size_t k = 0; k < length / 2; ++k)
            {
                const auto even = data[start + k];
                const auto odd = data[start + k + length / 2] * twiddle;
                data[start + k] = even + odd;
                data[start + k + length / 2] = even - odd;
                twiddle *= root;
            }
        }
    }
}

// The measured banks stop where their fit stopped (8.1 kHz on the steel
// Jumbo, 11.7 on the Parlor), and above their last mode the radiation used
// to fall 12-25 dB in one third of an octave, its 16 kHz band 23-39 dB under
// its 2-4 kHz level. configureBody continues it statistically at the bank's
// own top-octave density, falling 6 dB per octave (Docs/decisions.md,
// 2026-09-30). For every Shape, Wood and three rates, the body's
// radiation to both microphones, in third octaves from 1 kHz to 16 kHz (or
// the highest whole band under 0.45 fs), falls at most 8 dB from one band to
// the next, and the top band stays within 18 dB of the 2-4 kHz bands (4.9
// and 12.3 dB at worst as shipped). The continuation is built as 48 kHz
// modes and converted to the rate as the measured ones are, so its 8-16 kHz
// bands at 44.1 and 96 kHz stay within 0.3 dB of 48 kHz's (0.16 dB at
// worst; the band edge's measured modes alone moved 0.3-1.1 dB before).
void testRadiationContinuesAboveTheFittedBand()
{
    double worstStep = 0.0, worstTop = 0.0, worstRate = 0.0;
    std::vector<std::vector<double>> at48;
    for (const double rate : { 48000.0, 44100.0, 96000.0 })
        for (int shape = 0; shape < 4; ++shape)
            for (int wood = 0; wood < 3; ++wood)
            {
                acustra::EngineParameters p;
                p.shape = static_cast<acustra::BodyShape>(shape);
                p.bodyMaterial = static_cast<acustra::BodyMaterial>(wood);
                auto e = std::make_unique<Engine>();
                e->setParameters(p);
                e->prepare(rate, 64);
                const std::size_t size = rate > 50000.0 ? 32768 : 16384;
                std::vector<Complex> left(size), right(size);
                for (std::size_t n = 0; n < size; ++n)
                {
                    const auto out = Access::body(*e, n == 0 ? 1.0f : 0.0f, 0.0f);
                    left[n] = out.left;
                    right[n] = out.right;
                }
                fft(left);
                fft(right);
                std::vector<double> levels;
                const double edge = std::exp2(1.0 / 6.0);
                for (int band = 0;; ++band)
                {
                    const double centre = 1000.0 * std::exp2(band / 3.0);
                    if (centre > 16500.0 || centre * edge > 0.45 * rate)
                        break;
                    double power = 0.0;
                    int bins = 0;
                    for (auto bin = static_cast<std::size_t>(std::ceil(centre / edge * size / rate));
                         double(bin) * rate / size < centre * edge; ++bin, ++bins)
                        power += std::norm(left[bin]) + std::norm(right[bin]);
                    levels.push_back(10.0 * std::log10(power / std::max(bins, 1) + 1e-30));
                }
                for (std::size_t band = 1; band < levels.size(); ++band)
                    worstStep = std::max(worstStep, levels[band - 1] - levels[band]);
                const std::size_t construction = std::size_t(shape * 3 + wood);
                if (rate == 48000.0)
                    at48.push_back(levels);
                else
                    // Bands 9-12 are 8-16 kHz.
                    for (std::size_t band = 9; band < std::min(levels.size(), at48[construction].size()); ++band)
                        worstRate = std::max(worstRate,
                            std::abs(levels[band] - at48[construction][band]));
                // Bands 3-6 are 2-4 kHz.
                const double reference = (levels[3] + levels[4] + levels[5] + levels[6]) / 4.0;
                worstTop = std::max(worstTop, reference - levels.back());
            }
    std::cout << "radiation above the fitted band: worst third-octave fall " << worstStep
              << " dB, top band under 2-4 kHz by at most " << worstTop
              << " dB, 8-16 kHz at 44.1/96 kHz within " << worstRate << " dB of 48 kHz\n";
    expect(worstRate < 0.3,
           "the body's radiation above its fitted band moved with the sample rate");
    expect(worstStep < 8.0,
           "the body's radiation fell off a cliff above its fitted band");
    expect(worstTop < 18.0,
           "the body's radiation at 16 kHz is not continued from its fitted band");
}

// Shape moves a plate mode by the equal-thickness law: its frequency goes as
// 1/A and its modal mass as A, so its peak bridge mobility (heave residue over
// frequency) does not depend on the box, nor do its moment and cross terms
// (rock over f^2, cross over f^1.5). Kept residues, the law before
// 2026-10-10, raised the Jumbo's plate-mode mobility peaks by A and lowered
// the Parlor's. The A0 and T1 groups instead take coupled participation.
void testPlateModesKeepTheirPeakMobilityAcrossShapes()
{
    const auto table = [] (acustra::BodyShape shape)
    {
        acustra::EngineParameters p;
        p.shape = shape;
        auto e = std::make_unique<Engine>();
        e->setParameters(p);
        e->prepare(48000, 64);
        return Access::bridgeTable(*e);
    };
    const auto anchor = table(acustra::BodyShape::Dreadnought);
    double worst = 0.0;
    int checked = 0;
    for (const auto shape : { acustra::BodyShape::Parlor, acustra::BodyShape::Auditorium,
                              acustra::BodyShape::Jumbo })
    {
        const auto shaped = table(shape);
        expect(shaped.count == anchor.count, "a Shape changed the bridge's mode count");
        for (int i = 0; i < std::min(anchor.count, shaped.count); ++i)
        {
            const auto& a = anchor.modes[std::size_t(i)];
            const auto& b = shaped.modes[std::size_t(i)];
            const bool shared = i >= int(acustra::detail::steelBridgeRadiationTwins.size())
                || acustra::detail::steelBridgeRadiationTwins[std::size_t(i)] >= 0;
            const auto frequency = [&] (const auto& mode)
            {
                if (!shared) return 48000.0/pi*std::atan(mode.omega/96000.0);
                const Complex analog(-mode.damping, std::sqrt(std::max(0.0,
                    double(mode.omega)*mode.omega-double(mode.damping)*mode.damping)));
                return std::arg((96000.0+analog)/(96000.0-analog))*48000/(2*pi);
            };
            if (frequency(a) < 400.0)
                continue;
            const double ratio = frequency(b) / frequency(a);
            const auto check = [&] (double shapedResidue, double anchorResidue, double power)
            {
                if (shapedResidue == 0.0 && anchorResidue == 0.0)
                    return;
                worst = std::max(worst, std::abs(shapedResidue / std::pow(ratio, power)
                                                 / anchorResidue - 1.0));
                ++checked;
            };
            check(b.heave, a.heave, 1.0);
            check(b.cross, a.cross, 1.5);
            check(b.rock, a.rock, 2.0);

        }
    }
    std::cout << "plate-mode peak mobility across Shapes: " << checked
              << " residues, worst relative change " << worst << '\n';
    expect(checked > 100 && worst < 1.0e-4,
           "a plate mode's peak bridge mobility depends on the Shape");
}

// A symmetric mass-normalized 2x2 stiffness matrix gives the independent
// spectral projector P11 of each coupled mode. The driving-point residue
// in physical displacement is cavitySquared * P11 * V/A^2. This does not
// reuse the production eigenvector normalization or its Shape factors.
std::array<double, 2> lowBridgeProjectors(double plateSquared,
                                        double cavitySquared, double holeSquared)
{
    const double a = plateSquared + cavitySquared, d = holeSquared;
    const double gap = std::hypot(a - d, 2.0 * std::sqrt(cavitySquared * holeSquared));
    const double low = 0.5 * (a + d - gap), high = 0.5 * (a + d + gap);
    return { cavitySquared * (a - high) / (low - high),
             cavitySquared * (a - low) / (high - low) };
}

void testLowBridgeParticipationFollowsTheCoupledBox()
{
    namespace d = acustra::detail;
    constexpr std::array<double, 4> area { .343*.467*.72, .381*.492*.72,
                                          .397*.508*.75, .432*.533*.72 };
    constexpr std::array<double, 4> depth { .108, .105, .111, .124 };
    const auto holeSquared = [&] (int shape)
    {
        constexpr double radius = .1016/2.0;
        return std::pow(343.0/(2.0*pi), 2) * pi*radius*radius
            / (area[std::size_t(shape)]*depth[std::size_t(shape)]*(.003+1.7*radius));
    };
    double worst = 0.0;
    int checked = 0;
    for (int wood = 0; wood < 3; ++wood)
    {
        acustra::EngineParameters p;
        p.bodyMaterial = static_cast<acustra::BodyMaterial>(wood);
        auto reference = std::make_unique<Engine>();
        reference->setParameters(p); reference->prepare(48000, 64);
        const auto baseline = Access::bridgeTable(*reference);
        const double calibration = Access::calibration(*reference).bodyFrequencyScale;
        std::array<std::array<double, 2>, 2> pair;
        for (int bank = 0; bank < 2; ++bank)
            for (int mode = 0; mode < 2; ++mode)
            {
                const int slot = bank == 0 ? mode
                    : int(d::measuredSteelBodyModes.size()) + 1 + mode;
                const auto pole = Access::bodyPole(*reference, slot);
                pair[std::size_t(bank)][std::size_t(mode)]
                    = std::atan2(pole[1], pole[0])*48000/(2*pi*calibration);
            }
        for (int shape : {0, 1, 3})
        {
            p.shape = static_cast<acustra::BodyShape>(shape);
            auto e = std::make_unique<Engine>(); e->setParameters(p); e->prepare(48000, 64);
            const auto shaped = Access::bridgeTable(*e);
            for (int bank = 0; bank < 2; ++bank)
            {
                const double a0 = pair[std::size_t(bank)][0], t1 = pair[std::size_t(bank)][1];
                const double h2 = holeSquared(2), plate2 = a0*a0*t1*t1/h2;
                const double cavity2 = a0*a0+t1*t1-plate2-h2;
                const double areaRatio = area[std::size_t(shape)]/area[2];
                const double depthRatio = depth[std::size_t(shape)]/depth[2];
                const auto before = lowBridgeProjectors(plate2, cavity2, h2);
                const auto after = lowBridgeProjectors(plate2/(areaRatio*areaRatio),
                                                       cavity2/depthRatio, holeSquared(shape));
                const auto check = [&] (int slot, int group)
                {
                    const auto& a = baseline.modes[std::size_t(slot)];
                    const auto& b = shaped.modes[std::size_t(slot)];
                    const double expected = depthRatio/areaRatio
                        * after[std::size_t(group)]/before[std::size_t(group)];
                    for (const auto values : { std::array<double, 2>{a.heave, b.heave},
                                                std::array<double, 2>{a.cross, b.cross},
                                                std::array<double, 2>{a.rock, b.rock} })
                        if (values[0] != 0.0)
                        {
                            worst = std::max(worst, std::abs(values[1]/values[0]/expected-1));
                            ++checked;
                        }
                };
                if (bank == 0)
                    for (std::size_t i = 0; i < d::steelBridgeRadiationTwins.size(); ++i)
                    {
                        const int twin = d::steelBridgeRadiationTwins[i];
                        if (twin == 0 || twin == 1) check(int(i), twin);
                    }
                else
                {
                    int slot = int(d::measuredSteelBridgeModes.size());
                    for (const auto& mode : d::measuredSteelJointBodyModes)
                    {
                        if (mode.frequency >= d::steelBlendJointBandHz) continue;
                        if (mode.heave == 0.0f && mode.rock == 0.0f) continue;
                        if (mode.frequency < 200.0f) check(slot, mode.frequency < 150.0f ? 0 : 1);
                        ++slot;
                    }
                }
            }
        }
    }
    std::cout << "coupled low-mode bridge participation: " << checked
              << " residues, worst relative error " << worst << '\n';
    expect(checked >= 100 && worst < 2e-5,
           "Shape bridge residues omit the coupled eigenprojector or V/A^2 geometry");
}

void testAnchorMapIsSharedAcrossFittedBanks()
{
    namespace d = acustra::detail;
    acustra::EngineParameters p;
    auto e = std::make_unique<Engine>(); e->setParameters(p); e->prepare(48000, 64);
    const auto& calibration = Access::calibration(*e);
    double worst = 0.0;
    int slot = int(d::measuredSteelBodyModes.size());
    for (const auto& mode : d::measuredSteelJointBodyModes)
    {
        if (mode.frequency >= d::steelBlendJointBandHz) continue;
        const auto nearest = std::min_element(d::measuredSteelBodyModes.begin(),
            d::measuredSteelBodyModes.end(), [&] (const auto& a, const auto& b)
            { return std::abs(std::log(a.frequency/mode.frequency))
                   < std::abs(std::log(b.frequency/mode.frequency)); });
        const int index = int(nearest-d::measuredSteelBodyModes.begin());
        // A nearby mode in the other fitted bank must receive the same
        // anchor detune, despite a different row index and row parity.
        const auto g21 = Access::radiationPole(p, calibration, index);
        const auto joint = Access::bodyPole(*e, slot++);
        const double jointHz = std::atan2(joint[1], joint[0])*48000/(2*pi);
        const auto classScale = [] (double frequency, double t1Upper)
        { return frequency > 85 && frequency < 145 ? 109.0/107
               : frequency >= 150 && frequency <= t1Upper ? 1.0 : .9; };
        const double ownUpper = std::sqrt(double(d::measuredSteelBodyModes[1].frequency)
            * d::measuredSteelBodyModes[2].frequency);
        const double jointUpper = std::sqrt(double(d::measuredSteelJointBodyModes[2].frequency)
            * d::measuredSteelJointBodyModes[3].frequency);
        const double ownDetune = g21[0]/(nearest->frequency*classScale(nearest->frequency, ownUpper));
        const double jointDetune = jointHz/(mode.frequency*classScale(mode.frequency, jointUpper));
        worst = std::max(worst, std::abs(jointDetune/ownDetune-1));
    }
    std::cout << "shared frequency-keyed anchor detune relative error=" << worst << '\n';
    expect(worst < 3e-7, "the joint body anchor depends on its fitted row index");
}

void testBodySwitchesPreserveTrailingModeStateBitIdentically()
{
    for (double rate : { 44100.0, 48000.0, 96000.0 })
    {
        auto skipped = std::make_unique<Engine>();
        auto allSlots = std::make_unique<Engine>();
        acustra::EngineParameters p;
        p.shape = acustra::BodyShape::Jumbo;
        p.bodyMaterial = acustra::BodyMaterial::Spruce;
        skipped->setParameters(p);
        allSlots->setParameters(p);
        skipped->prepare(rate, 64);
        allSlots->prepare(rate, 64);

        Access::loadConstruction(*skipped, acustra::BodyShape::Jumbo, acustra::BodyMaterial::Spruce, false);
        Access::loadConstruction(*allSlots, acustra::BodyShape::Jumbo, acustra::BodyMaterial::Spruce, true);

        const auto drive = [&] (int count, std::uint32_t seedOffset)
        {
            std::uint32_t state = 0x13579bdfu + seedOffset;
            for (int n = 0; n < count; ++n)
            {
                state = state * 1664525u + 1013904223u;
                const float f = static_cast<float>(static_cast<std::int32_t>(state)) * 1.0e-10f;
                const float m = 0.25f * f;
                const auto a = Access::body(*skipped, f, m);
                const auto b = Access::body(*allSlots, f, m);
                expect(std::memcmp(&a.left, &b.left, sizeof(float)) == 0
                           && std::memcmp(&a.right, &b.right, sizeof(float)) == 0,
                       "body skipping changed output across construction switches");
            }
        };

        drive(256, 0u);
        // Switch through Parlor (which leaves trailing continuation slots silent)
        // and back to Jumbo; states kept in resting slots must match keeping all slots active.
        Access::loadConstruction(*skipped, acustra::BodyShape::Parlor, acustra::BodyMaterial::Mahogany, false);
        Access::loadConstruction(*allSlots, acustra::BodyShape::Parlor, acustra::BodyMaterial::Mahogany, true);
        drive(256, 1000u);
        Access::loadConstruction(*skipped, acustra::BodyShape::Jumbo, acustra::BodyMaterial::Spruce, false);
        Access::loadConstruction(*allSlots, acustra::BodyShape::Jumbo, acustra::BodyMaterial::Spruce, true);
        drive(512, 2000u);
    }
}

int main()
{
    testLowBridgeParticipationFollowsTheCoupledBox();
    testAnchorMapIsSharedAcrossFittedBanks();
    testBodySwitchesPreserveTrailingModeStateBitIdentically();
    testPlateModesKeepTheirPeakMobilityAcrossShapes();
    testOriginalAirDecayIsLocalized();
    testRadiationContinuesAboveTheFittedBand();
    testSteelOwnBridgeSharesTheRadiationPoles();
    testBridgeModesMoveWithTheirRadiationNeighbours();
    testSteelBlend();
    testSteelBlendJointBridgeRingsOnItsRadiation();
    testPhaseAndPassivity();
    testTheStringsDrainIntoTheBridgeAlone();
    testAPartialDrainsAsItsBridgePredicts();
    testShapeLeavesTheStringsAndTheirTails();
    testStaticWorkAndRapidChanges();
    testConstructionSwitchesDoNotTick();
    testPitchProbeMatchesDirectFourierSum();
    testCoupledPitchPullIsBounded();
    testNoteToNoteLevelSpreadIsBounded();
    std::cout << "Body shape failures=" << failures << '\n';
    return failures == 0 ? 0 : 1;
}
