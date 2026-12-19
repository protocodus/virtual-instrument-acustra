// Unit and physical-invariance contracts for the four 2026-12-18 physical-model
// realism mechanisms:
//   C: Free-hand vs palm-anchored pick geometry, palm-heel wound flexural
//      damping, and 300 Hz-3 kHz Parseval radiation power conservation.
//   D: Viscoelastic flesh/plectrum re-pluck contact damping (FingerContact.h).
//   E: Reciprocal orthogonal 2x2 saddle lever polarization rotation
//      (PolarizationRotation.h).
//   F: Wave-impedance axial-tension normal bridge force & 2nd-harmonic saddle
//      break-angle shimmer.
#include "DSP/AcustraEngine.h"
#include "DSP/FingerContact.h"
#include "DSP/PolarizationRotation.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <numeric>
#include <string>
#include <vector>

namespace
{
constexpr double kPi = 3.141592653589793238462643383279502884;
int gFailures = 0;

void expect(bool pass, const std::string& message)
{
    if (!pass)
    {
        ++gFailures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

double bandEnergy(const std::vector<float>& left, const std::vector<float>& right,
                  double rate, double lowHz, double highHz)
{
    // Exact DFT bin sum over the rendered window (Hann-windowed).
    const std::size_t n = left.size();
    if (n < 64)
        return 0.0;
    const int kMin = std::max(1, static_cast<int>(std::ceil(lowHz * double(n) / rate)));
    const int kMax = std::min(static_cast<int>(n / 2) - 1,
                              static_cast<int>(std::floor(highHz * double(n) / rate)));
    // Decimate frequency probe step to ~5 Hz spacing for fast exact evaluation.
    const int step = std::max(1, static_cast<int>(std::round(5.0 * double(n) / rate)));
    double sum = 0.0;
    for (int k = kMin; k <= kMax; k += step)
    {
        const double omega = -2.0 * kPi * double(k) / double(n);
        const auto wStep = std::polar(1.0, omega);
        std::complex<double> phase = 1.0, l {}, r {};
        for (std::size_t i = 0; i < n; ++i)
        {
            const double win = 0.5 - 0.5 * std::cos(2.0 * kPi * double(i) / double(n - 1));
            l += double(left[i]) * win * phase;
            r += double(right[i]) * win * phase;
            phase *= wStep;
        }
        sum += std::norm(l) + std::norm(r);
    }
    return sum;
}

void testMechanismD_FingerContactInvariants()
{
    constexpr std::size_t kCap = 512;
    constexpr int count = 200;
    std::array<double, kCap> wave {}, kept {};

    // Mixed DC + multi-partial test wave.
    constexpr double dcOffset = 0.37;
    for (int j = 0; j < count; ++j)
    {
        const double theta = 2.0 * kPi * double(j) / double(count);
        wave[static_cast<std::size_t>(j)] = dcOffset
            + 0.40 * std::sin(2.0 * theta)   // antinode at x = 0.25 (sin(2*pi*0.25) = 1)
            + 0.35 * std::sin(4.0 * theta)   // node at x = 0.25 (sin(4*pi*0.25) = 0)
            - 0.15 * std::cos(7.0 * theta);
    }

    auto meanOf = [&](const std::array<double, kCap>& a) {
        double s = 0.0;
        for (int j = 0; j < count; ++j)
            s += a[static_cast<std::size_t>(j)];
        return s / double(count);
    };
    const double waveMean = meanOf(wave);

    // 1. Zero DC offset & finiteness across extreme hold values (including tiny
    // holds just above the 1e-12 identity cutoff to stress Miller rescaling).
    for (const double hold : { 0.0, 1.0e-16, 1.0e-12, 1.01e-12, 1.0e-9,
                               1.0e-6, 1.0e-3, 0.1, 1.0, 3.5, 5.6 })
    {
        kept.fill(-999.0);
        acustra::detail::applyFingerContactPeriod(wave, kept, count, 0.25, hold);
        bool finite = true;
        for (int j = 0; j < count; ++j)
            finite = finite && std::isfinite(kept[static_cast<std::size_t>(j)]);
        expect(finite, "FingerContact produced non-finite sample at hold=" + std::to_string(hold));
        const double keptMean = meanOf(kept);
        expect(std::abs(keptMean - waveMean) < 1.0e-13,
               "FingerContact drifted DC mean at hold=" + std::to_string(hold));
    }

    // 2. Exact passthrough at hold == 0 and continuous limit as hold -> 0+.
    acustra::detail::applyFingerContactPeriod(wave, kept, count, 0.25, 0.0);
    for (int j = 0; j < count; ++j)
        expect(kept[static_cast<std::size_t>(j)] == wave[static_cast<std::size_t>(j)],
               "FingerContact hold == 0 was not bit-exact identity");

    acustra::detail::applyFingerContactPeriod(wave, kept, count, 0.25, 1.0e-9);
    double maxDiffTiny = 0.0;
    for (int j = 0; j < count; ++j)
        maxDiffTiny = std::max(maxDiffTiny,
            std::abs(kept[static_cast<std::size_t>(j)] - wave[static_cast<std::size_t>(j)]));
    expect(maxDiffTiny < 1.0e-7,
           "FingerContact discontinuous near hold -> 0+: maxDiff=" + std::to_string(maxDiffTiny));

    // 3. Nodal vs antinodal spatial partial selectivity at position = 0.25, hold = 1.2.
    // Partial n=4 has shift 4 * 0.25 * 200 = 200 (exact integer period -> H_4 == 1.0!).
    // Partial n=2 has shift 2 * 0.25 * 200 = 100 (exact half-period -> H_2 == exp(-2*hold)).
    constexpr double testHold = 1.2;
    acustra::detail::applyFingerContactPeriod(wave, kept, count, 0.25, testHold);
    auto projSin = [&](const std::array<double, kCap>& a, int harmonic) {
        double s = 0.0;
        for (int j = 0; j < count; ++j)
            s += (a[static_cast<std::size_t>(j)] - dcOffset)
               * std::sin(2.0 * kPi * double(harmonic * j) / double(count));
        return 2.0 * s / double(count);
    };
    const double h4Ratio = projSin(kept, 4) / projSin(wave, 4);
    const double h2Ratio = projSin(kept, 2) / projSin(wave, 2);
    const double h2Expected = std::exp(-2.0 * testHold);
    expect(std::abs(h4Ratio - 1.0) < 1.0e-6,
           "Nodal partial n=4 was not preserved: ratio=" + std::to_string(h4Ratio));
    expect(std::abs(h2Ratio - h2Expected) < 1.0e-4,
           "Antinodal partial n=2 missed exp(-2*hold): got " + std::to_string(h2Ratio)
               + ", expected " + std::to_string(h2Expected));

    // 4. Chord-residual delay ring seam continuity & slope-energy passivity.
    std::array<float, 256> ring {};
    for (std::size_t i = 0; i < ring.size(); ++i)
        ring[i] = static_cast<float>(0.3 * std::sin(0.11 * double(i)) + 0.004 * double(i));
    const int writeIdx = 173;
    const float delaySamples = 91.4f;
    const int span = static_cast<int>(std::ceil(delaySamples));
    const auto at = [&](const std::array<float, 256>& buf, int age) -> float {
        return buf[(static_cast<std::size_t>(writeIdx - 1 - age)) & 255u];
    };
    const float y0Before = at(ring, 0);
    const float ySpanBefore = at(ring, span);
    const float yAfterSpanBefore = at(ring, span + 1);
    auto slopeEnergy = [&](const std::array<float, 256>& buf) {
        double e = 0.0;
        for (int age = 0; age < span; ++age)
        {
            const double d = double(at(buf, age + 1)) - double(at(buf, age));
            e += d * d;
        }
        return e;
    };
    const double energyBefore = slopeEnergy(ring);
    std::array<double, 256> sw {}, sk {};
    acustra::detail::conditionViscoelasticHold(ring, writeIdx, delaySamples, 0.23f, 2.5, sw, sk);
    expect(std::abs(at(ring, 0) - y0Before) < 1.0e-6f
               && std::abs(at(ring, span) - ySpanBefore) < 1.0e-6f
               && at(ring, span + 1) == yAfterSpanBefore,
           "conditionViscoelasticHold broke delay-line endpoint seam continuity");
    expect(slopeEnergy(ring) <= energyBefore * (1.0 + 1.0e-5),
           "conditionViscoelasticHold increased slope energy");
}

void testMechanismE_PolarizationRotationReciprocity()
{
    constexpr float hOverA = 0.0081f / 0.0232f;
    constexpr float breakSin = 0.20791169f;
    for (int string = 0; string < 6; ++string)
    {
        const float arm = 0.5f * (static_cast<float>(string) - 2.5f);
        const double slope = acustra::detail::saddlePolarizationSlope(hOverA, breakSin, arm);
        const auto rot = acustra::detail::PolarizationRotation::fromSlope(slope);
        expect(std::abs(rot.cosine * rot.cosine + rot.sine * rot.sine - 1.0) < 1.0e-15,
               "PolarizationRotation lost unit norm");
        const double an = 0.73, ap = -0.41;
        const double fn = rot.normalForce(an, ap);
        const double fp = rot.parallelForce(an, ap);
        expect(std::abs((fn * fn + fp * fp) - (an * an + ap * ap)) < 1.0e-14,
               "PolarizationRotation altered wave power");
        const double backN = rot.normalMotion(fn, fp);
        const double backP = rot.parallelMotion(fn, fp);
        expect(std::abs(backN - an) < 1.0e-14 && std::abs(backP - ap) < 1.0e-14,
               "PolarizationRotation transpose R^T failed exact inverse");
    }
}

void testMechanismC_And_F_EngineBehaviorAndPassivity()
{
    constexpr double rate = 48000.0;
    constexpr int block = 64;

    // 1. Mechanism C: Parseval 300 Hz-3 kHz radiation power conservation lifts
    // 1-3 kHz radiated body power without instability.
    {
        auto renderMidPower = [&](bool conserve) {
            auto engine = std::make_unique<acustra::AcustraEngine>();
            acustra::EngineParameters p;
            p.room = 0.0f;
            engine->setParameters(p);
            auto r = engine->performanceRealism();
            r.radiationPowerConservation = conserve;
            r.frettingPitch = false;
            engine->setPerformanceRealism(r);
            engine->prepare(rate, block);
            engine->setStringPerChannelMode(true);
            engine->noteOn(52, 0.80f, 3); // E3
            std::vector<float> l(24000), rr(24000);
            for (int i = 0; i < 24000; i += block)
                engine->process(l.data() + i, rr.data() + i, block);
            return bandEnergy(l, rr, rate, 1000.0, 3000.0);
        };
        const double eOff = renderMidPower(false);
        const double eOn = renderMidPower(true);
        const double liftDb = 10.0 * std::log10(std::max(eOn, 1e-30) / std::max(eOff, 1e-30));
        expect(liftDb > 0.8 && liftDb < 4.5,
               "Parseval radiation power conservation lift out of physical range: "
                   + std::to_string(liftDb) + " dB");
    }

    // 2. Mechanism F: nonlinear velocity scaling (ff relative shimmer > pp)
    // and 6 s sustained chord passivity + zero DC offset.
    {
        auto relativeShimmerAt = [&](float velocity) {
            std::array<std::vector<float>, 2> outL, outR;
            for (int idx = 0; idx < 2; ++idx)
            {
                auto engine = std::make_unique<acustra::AcustraEngine>();
                acustra::EngineParameters p;
                p.picking = acustra::PickingTechnique::Pick;
                p.room = 0.0f;
                engine->setParameters(p);
                auto r = engine->performanceRealism();
                r.frettingPitch = false;
                r.axialBridgeForceCoupling = (idx == 1);
                engine->setPerformanceRealism(r);
                engine->prepare(rate, block);
                engine->setStringPerChannelMode(true);
                engine->noteOn(40, velocity, 1); // Low E2
                outL[idx].resize(24000);
                outR[idx].resize(24000);
                for (int i = 0; i < 24000; i += block)
                    engine->process(outL[idx].data() + i, outR[idx].data() + i, block);
            }
            double sig2 = 0.0, diff2 = 0.0;
            for (std::size_t i = 0; i < 24000; ++i)
            {
                const double cl = outL[0][i], cr = outR[0][i];
                const double dl = double(outL[1][i]) - cl;
                const double dr = double(outR[1][i]) - cr;
                sig2 += cl * cl + cr * cr;
                diff2 += dl * dl + dr * dr;
            }
            return 10.0 * std::log10(std::max(diff2, 1e-40) / std::max(sig2, 1e-40));
        };
        const double relPp = relativeShimmerAt(0.20f);
        const double relFf = relativeShimmerAt(0.95f);
        // 1.9.84: mechanism F modulates the saddle force by the string's
        // one tension rise dT (the axial observer's, Kirchhoff-Carrier), so
        // its share of the signal is about (dT_ac / T_0)^2. It grows with the
        // stroke (pp at -121.5 dB, ff at -59.2 dB on this E2) and stays far
        // below the note. The 1.9.81-1.9.83 bounds (-28 to -10 dB) were set on
        // a doubled, local-slope tension (AcustraEngine.cpp, mechanism F) and
        // no longer describe it. Bounds: the coupling must act (above
        // -90 dB at ff), grow nonlinearly (+6 dB over pp, unchanged) and stay
        // under the old ceiling (-10 dB).
        constexpr double shimmerFloorDb = -90.0;
        constexpr double pickShimmerCeilingDb = -10.0;
        expect(relFf > relPp + 6.0 && relFf > shimmerFloorDb && relFf < pickShimmerCeilingDb,
               "Mechanism F nonlinear shimmer failed pp->ff scaling: pp="
                   + std::to_string(relPp) + " dB, ff=" + std::to_string(relFf) + " dB");

        // 6-second full 6-string ff chord passivity & decay check with all C+D+E+F enabled.
        auto engine = std::make_unique<acustra::AcustraEngine>();
        acustra::EngineParameters p;
        p.picking = acustra::PickingTechnique::Pick;
        engine->setParameters(p);
        engine->prepare(rate, block);
        const auto opens = acustra::AcustraEngine::openNotes(acustra::Tuning::Standard);
        engine->beginStrum();
        for (int s = 0; s < 6; ++s)
            engine->noteOn(opens[static_cast<std::size_t>(s)], 0.98f, 1, s * 480, true);
        constexpr int totalFrames = 6 * 48000;
        std::array<float, block> l {}, r {};
        double firstSecPower = 0.0, lastSecPower = 0.0, dcSum = 0.0;
        bool allFinite = true;
        for (int offset = 0; offset < totalFrames; offset += block)
        {
            engine->process(l.data(), r.data(), block);
            for (int i = 0; i < block; ++i)
            {
                const float sl = l[static_cast<std::size_t>(i)];
                const float sr = r[static_cast<std::size_t>(i)];
                allFinite = allFinite && std::isfinite(sl) && std::isfinite(sr);
                const double pwr = 0.5 * (double(sl) * sl + double(sr) * sr);
                if (offset + i < 48000)
                    firstSecPower += pwr;
                if (offset + i >= 5 * 48000)
                    lastSecPower += pwr;
                dcSum += 0.5 * (double(sl) + double(sr));
            }
        }
        expect(allFinite, "6 s ff chord produced non-finite samples");
        expect(lastSecPower < 0.15 * firstSecPower,
               "6 s ff chord failed passive decay envelope");
        expect(std::abs(dcSum / double(totalFrames)) < 1.0e-4,
               "6 s ff chord accumulated DC offset");

        engine->reset();
        engine->process(l.data(), r.data(), block);
        float maxAfterReset = 0.0f;
        for (int i = 0; i < block; ++i)
            maxAfterReset = std::max({ maxAfterReset, std::abs(l[static_cast<std::size_t>(i)]),
                                       std::abs(r[static_cast<std::size_t>(i)]) });
        expect(maxAfterReset == 0.0f, "reset() left residual signal in engine");
    }
}

// Mechanism F modulates the force the string presses on the saddle, and the
// under-saddle piezo sits beneath that same saddle: it reads the modulation as
// the body does, as it already reads the axial observer's force. Until 1.9.85
// the term reached only the body, and the Piezo bus was bit for bit the same
// with the coupling on or off.
void testMechanismF_ReachesBothSensors()
{
    constexpr int block = 64;
    constexpr int frames = 24000;
    std::array<std::vector<float>, 2> mainOut, piezoOut;
    for (int idx = 0; idx < 2; ++idx)
    {
        auto engine = std::make_unique<acustra::AcustraEngine>();
        acustra::EngineParameters p;
        p.picking = acustra::PickingTechnique::Pick;
        p.room = 0.0f;
        p.piezoMix = 0.0f;
        engine->setParameters(p);
        auto r = engine->performanceRealism();
        r.frettingPitch = false;
        r.axialBridgeForceCoupling = (idx == 1);
        engine->setPerformanceRealism(r);
        engine->prepare(48000.0, block);
        engine->setStringPerChannelMode(true);
        engine->noteOn(40, 0.95f, 1);
        std::array<float, block> l {}, rr {}, pz {};
        for (int i = 0; i < frames; i += block)
        {
            engine->process(l.data(), rr.data(), acustra::AcustraEngine::OutputBuses { pz.data() }, block);
            mainOut[static_cast<std::size_t>(idx)].insert(mainOut[static_cast<std::size_t>(idx)].end(), l.begin(), l.end());
            piezoOut[static_cast<std::size_t>(idx)].insert(piezoOut[static_cast<std::size_t>(idx)].end(), pz.begin(), pz.end());
        }
    }
    const auto relativeDb = [](const std::vector<float>& off, const std::vector<float>& on)
    {
        double signal = 0.0, difference = 0.0;
        for (std::size_t i = 0; i < off.size(); ++i)
        {
            signal += double(off[i]) * off[i];
            difference += (double(on[i]) - off[i]) * (double(on[i]) - off[i]);
        }
        return 10.0 * std::log10(std::max(difference, 1e-40) / std::max(signal, 1e-40));
    };
    const double mainDb = relativeDb(mainOut[0], mainOut[1]);
    const double piezoDb = relativeDb(piezoOut[0], piezoOut[1]);
    // Both sensors carry the term at a comparable share (Main -59 dB on this
    // ff E2); the piezo's own saddle and preamp shape it, so only an order of
    // magnitude is asked of the match.
    expect(piezoDb > -90.0 && std::abs(piezoDb - mainDb) < 20.0,
           "Mechanism F did not reach the piezo as it reaches the body: Main "
               + std::to_string(mainDb) + " dB, Piezo " + std::to_string(piezoDb) + " dB");
}

} // namespace

int main()
{
    testMechanismD_FingerContactInvariants();
    testMechanismE_PolarizationRotationReciprocity();
    testMechanismC_And_F_EngineBehaviorAndPassivity();
    testMechanismF_ReachesBothSensors();
    if (gFailures == 0)
        std::cout << "All PhysicalRealismUpgradeTests passed\n";
    return gFailures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
