// Independent ODE quadrature, Fourier spectrum, and engine integration checks for PluckRelease.
#include "DSP/AcustraEngine.h"
#include "ProtocodusDSP/Pickups/ContinuousPluckRelease.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <iostream>
#include <memory>
#include <vector>

namespace acustra
{
struct AcustraEngineTestAccess
{
    static std::vector<float> continuousSlipLine(AcustraEngine& engine, int length,
                                                   float position, int modes,
                                                   double tauSamples, float aperture)
    {
        auto& loop = engine.voices_[0].loops[0];
        loop.reset();
        engine.writeContinuousSlipTriangle(loop, length, 1.0f, position, modes,
                                           tauSamples, aperture);
        std::vector<float> result(static_cast<std::size_t>(length));
        for (int sample = 0; sample < length; ++sample)
            result[static_cast<std::size_t>(sample)]
                = loop.delay[static_cast<std::size_t>(AcustraEngine::maximumDelaySamples - sample - 1)];
        return result;
    }

    static std::vector<float> staticPickRelease(AcustraEngine& engine, int length,
                                                float position, float aperture,
                                                float velocityShare, double slipPole)
    {
        auto& loop = engine.voices_[0].loops[0];
        loop.reset();
        engine.writePickRelease(loop, length, 0.25f, position, aperture, 1,
                                velocityShare, slipPole, 0.0f);
        std::vector<float> result(static_cast<std::size_t>(length));
        for (int sample = 0; sample < length; ++sample)
            result[static_cast<std::size_t>(sample)]
                = loop.delay[static_cast<std::size_t>(AcustraEngine::maximumDelaySamples - sample - 1)];
        return result;
    }

    static std::vector<float> staticPickBendingIncrement(AcustraEngine& engine, int length,
                                                         float position, float aperture,
                                                         double width, double slipPole)
    {
        auto& loop = engine.voices_[0].loops[0];
        loop.reset();
        engine.applyPickBendingCompliance(loop, length, 1.0f, position, aperture,
                                          width, slipPole);
        std::vector<float> result(static_cast<std::size_t>(length));
        for (int sample = 0; sample < length; ++sample)
            result[static_cast<std::size_t>(sample)]
                = loop.delay[static_cast<std::size_t>(AcustraEngine::maximumDelaySamples - sample - 1)];
        return result;
    }
};
} // namespace acustra

namespace
{
constexpr double pi = 3.1415926535897932384626433832795;
int failures = 0;

void expect(bool condition, const char* message)
{
    if (!condition)
    {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

// Independent analytical ODE integration of tau dy/dt + y = target over dt.
double advanceContinuousOnePole(double y, double target, double dt, double tau)
{
    if (tau <= 0.0)
        return target;
    const double e = std::exp(-dt / tau);
    return target + (y - target) * e;
}

std::complex<double> dftHarmonic(const std::vector<float>& line, int n)
{
    const int length = static_cast<int>(line.size());
    std::complex<double> sum {};
    for (int sample = 0; sample < length; ++sample)
        sum += static_cast<double>(line[static_cast<std::size_t>(sample)])
             * std::polar(1.0, -2.0 * pi * n * sample / length);
    return sum / static_cast<double>(length);
}

void testReleasedTriangleOdeAndBoundary()
{
    double worstPeriodicError = 0.0;
    double worstClosureError = 0.0;
    double worstQuadratureError = 0.0;
    double worstSmallTauError = 0.0;

    for (const double period : { 12.37, 36.71, 64.0, 127.85, 365.42 })
        for (const double position : { 0.08, 0.23, 0.45, 0.77 })
            for (const double tau : { 0.0, 0.45, 0.80786, 3.25 })
            {
                const protocodus::dsp::pickups::ReleasedTriangle tri(period, position, tau);
                const double apex = position * period;
                const double high = 1.0 / apex;
                const double low = -1.0 / (period - apex);

                const double y0 = tri.InitialVelocity();
                const double ya = advanceContinuousOnePole(y0, high, apex, tau);
                const double yEnd = advanceContinuousOnePole(ya, low, period - apex, tau);
                if (tau > 0.0)
                {
                    const double periodicErr = std::abs(yEnd - y0);
                    worstPeriodicError = std::max(worstPeriodicError, periodicErr);
                    expect(periodicErr < 1.0e-12,
                           "ReleasedTriangle did not satisfy periodic steady state y(P) == y(0)");
                }

                expect(tri.AtTime(0.0) == 0.0, "ReleasedTriangle was nonzero at bridge t=0");
                const double closureErr = std::abs(tri.AtTime(period));
                worstClosureError = std::max(worstClosureError, closureErr);
                expect(closureErr < 1.0e-12,
                       "ReleasedTriangle did not close to zero at t=period");

                // Independent 2-point Gauss-Legendre quadrature (4th-order accurate) of
                // exact y(t) integrated from 0 to each evaluation point.
                double state = y0;
                double numS = 0.0;
                constexpr int subSteps = 64;
                constexpr double g0 = 0.5 - 0.28867513459481288225;
                constexpr double g1 = 0.5 + 0.28867513459481288225;
                const int samples = static_cast<int>(std::floor(period));
                for (int s = 0; s < samples; ++s)
                {
                    double t = static_cast<double>(s);
                    const double end = static_cast<double>(s + 1);
                    while (t < end)
                    {
                        const bool first = t < apex;
                        const double target = first ? high : low;
                        const double boundary = first ? apex : period;
                        const double next = std::min(end, boundary);
                        const double dt = (next - t) / subSteps;
                        for (int step = 0; step < subSteps; ++step)
                        {
                            const double yA = advanceContinuousOnePole(state, target, g0 * dt, tau);
                            const double yB = advanceContinuousOnePole(state, target, g1 * dt, tau);
                            numS += 0.5 * (yA + yB) * dt;
                            state = advanceContinuousOnePole(state, target, dt, tau);
                        }
                        t = next;
                    }
                    const double err = std::abs(tri.AtTime(end) - numS);
                    worstQuadratureError = std::max(worstQuadratureError, err);
                    expect(err < 1.0e-9,
                           "ReleasedTriangle disagreed with independent ODE quadrature");
                }
            }

    // Limit tau -> 0 matches unslipped triangle.
    const protocodus::dsp::pickups::ReleasedTriangle unslipped(200.0, 0.237, 0.0);
    const protocodus::dsp::pickups::ReleasedTriangle tinyTau(200.0, 0.237, 1.0e-9);
    for (int i = 0; i < 200; ++i)
    {
        const double err = std::abs(tinyTau.AtTime(i) - unslipped.AtTime(i));
        worstSmallTauError = std::max(worstSmallTauError, err);
    }
    expect(worstSmallTauError < 1.0e-8, "ReleasedTriangle failed to converge as tau -> 0");

    std::cout << "PluckRelease ODE: periodic err=" << worstPeriodicError
              << ", closure=" << worstClosureError
              << ", quadrature=" << worstQuadratureError
              << ", tau->0=" << worstSmallTauError << '\n';
}

std::complex<double> exactAliasedSpectrum(int n, int length, double pos, double tau)
{
    std::complex<double> sum {};
    for (int alias = -64; alias <= 64; ++alias)
    {
        const int k = n + alias * length;
        if (k == 0)
            continue;
        const double wk = 2.0 * pi * k;
        const std::complex<double> triK
            = (1.0 - std::polar(1.0, -wk * pos)) / (wk * wk * pos * (1.0 - pos));
        sum += triK / std::complex<double>(1.0, wk * tau / length);
    }
    return sum;
}

void testEngineWrittenSlipMatchesExactSpectrum()
{
    using Access = acustra::AcustraEngineTestAccess;
    auto engine = std::make_unique<acustra::AcustraEngine>();
    engine->prepare(48000.0, 64);

    // Check high partials across fractional pluck positions (including half-sample apexes)
    // and periods around N=200, tau=0.8 samples — matching the regime where linear
    // interpolation of a shifted grid introduced > 5-10 dB high-frequency rolloff.
    double worstHighPartialDbError = 0.0;
    for (const int length : { 199, 200, 201 })
        for (const float pos : { 0.1375f, 0.2125f, 0.37123f, 0.5f })
        {
            const double tau = 0.8;
            const auto line = Access::continuousSlipLine(*engine, length, pos, 1, tau, 1.0e-9f);
            expect(line[0] == 0.0f, "writeContinuousSlipTriangle was nonzero at bridge sample 0");
            for (const int n : { 1, 5, 25, 51, 75, 91 })
            {
                const std::complex<double> actual = dftHarmonic(line, n);
                const std::complex<double> expected = exactAliasedSpectrum(n, length, pos, tau);
                if (std::abs(expected) < 1.0e-6)
                    continue;
                const double dbErr = std::abs(20.0 * std::log10(
                    std::abs(actual) / std::abs(expected)));
                worstHighPartialDbError = std::max(worstHighPartialDbError, dbErr);
                expect(dbErr < 0.01,
                       "writeContinuousSlipTriangle high partial deviated from exact continuous slip");
            }
        }

    // Harmonic modes > 1: surviving multiples of `modes` preserve exact continuous slip,
    // while non-multiples cancel.
    const auto harmonicLine = Access::continuousSlipLine(*engine, 240, 0.217f, 3, 1.25, 1.0e-9f);
    for (int n = 1; n <= 36; ++n)
    {
        const double mag = std::abs(dftHarmonic(harmonicLine, n));
        if (n % 3 != 0)
            expect(mag < 1.0e-6, "modes > 1 did not cancel non-harmonic partial");
        else
        {
            const std::complex<double> expected = exactAliasedSpectrum(n, 240, 0.217, 1.25);
            const double dbErr = std::abs(20.0 * std::log10(mag / std::abs(expected)));
            expect(dbErr < 0.01, "modes > 1 harmonic partial deviated from exact slip spectrum");
        }
    }

    // Verify slipContinuousPeriod inside applyPickBendingCompliance matches its
    // exact continuous piecewise-linear steady-state transfer function:
    //   H(e^{j w}) = (c0 + c1 e^{-j w}) / (1 - b e^{-j w}),
    // where b = exp(-1/tau), alpha = tau*(1 - b), c0 = 1 - alpha, c1 = alpha - b.
    constexpr double bendTau = 2.4;
    const double slipPole = std::exp(-1.0 / bendTau);
    const double alpha = bendTau * (1.0 - slipPole);
    const double c0 = 1.0 - alpha;
    const double c1 = alpha - slipPole;
    const auto unslippedBend = Access::staticPickBendingIncrement(
        *engine, 2048, 0.23f, 0.01f, 0.02, 0.0);
    const auto slippedBend = Access::staticPickBendingIncrement(
        *engine, 2048, 0.23f, 0.01f, 0.02, slipPole);
    double worstBendSlipError = 0.0;
    const double bendFund = std::abs(dftHarmonic(unslippedBend, 1));
    for (int n = 1; n <= 40; ++n)
    {
        const std::complex<double> before = dftHarmonic(unslippedBend, n);
        const std::complex<double> after = dftHarmonic(slippedBend, n);
        const std::complex<double> zInv = std::polar(1.0, -2.0 * pi * n / 2048.0);
        const std::complex<double> hPwl = (c0 + c1 * zInv) / (1.0 - slipPole * zInv);
        const std::complex<double> expected = before * hPwl;
        const double relErr = std::abs(after - expected) / bendFund;
        worstBendSlipError = std::max(worstBendSlipError, relErr);
        expect(relErr < 1.0e-6,
               "slipContinuousPeriod in applyPickBendingCompliance deviated from exact PWL transfer");
    }

    // Sample-rate invariance of writePickRelease across 44.1-192 kHz up to high partials.
    constexpr double periodSec = 0.006;
    constexpr double tauSec = 0.00004;
    const std::array<double, 4> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    std::array<std::vector<double>, 4> partialLevels;
    for (std::size_t r = 0; r < rates.size(); ++r)
    {
        engine->prepare(rates[r], 64);
        const int len = static_cast<int>(std::round(periodSec * rates[r]));
        const double tau = tauSec * rates[r];
        const double pole = std::exp(-1.0 / tau);
        const auto rel = Access::staticPickRelease(*engine, len, 0.213f, 0.004f, 0.0f, pole);
        for (const int n : { 1, 4, 12, 24 })
            partialLevels[r].push_back(std::abs(dftHarmonic(rel, n)));
    }
    double worstRateSpreadDb = 0.0;
    for (std::size_t r = 1; r < rates.size(); ++r)
        for (std::size_t idx = 0; idx < partialLevels[0].size(); ++idx)
        {
            const double spreadDb = std::abs(20.0 * std::log10(
                partialLevels[r][idx] / partialLevels[0][idx]));
            worstRateSpreadDb = std::max(worstRateSpreadDb, spreadDb);
            expect(spreadDb < 0.05,
                   "writePickRelease partial varied across sample rates");
        }

    // Vanishing slip (tau -> 0, e.g. tau = 1e-8 samples) converges continuously to the
    // unslipped path (slipPole == 0) with zero grid-interpolation treble cut.
    engine->prepare(48000.0, 64);
    const auto zeroSlip = Access::continuousSlipLine(*engine, 200, 0.213f, 1, 0.0, 0.005f);
    const auto tinySlip = Access::continuousSlipLine(*engine, 200, 0.213f, 1, 1.0e-8, 0.005f);
    const auto zeroWritePick = Access::staticPickRelease(*engine, 200, 0.213f, 0.005f, 0.0f, 0.0);
    double maxResidual = 0.0;
    for (int s = 0; s < 200; ++s)
    {
        maxResidual = std::max(maxResidual, std::abs(
            static_cast<double>(zeroSlip[static_cast<std::size_t>(s)])
            - static_cast<double>(tinySlip[static_cast<std::size_t>(s)])));
        maxResidual = std::max(maxResidual, std::abs(
            0.25 * static_cast<double>(zeroSlip[static_cast<std::size_t>(s)])
            - static_cast<double>(zeroWritePick[static_cast<std::size_t>(s)])));
    }
    expect(maxResidual < 1.0e-6,
           "continuous slip path did not converge to slipPole == 0 limit");

    std::cout << "PluckRelease engine: worst high-partial err=" << worstHighPartialDbError
              << " dB, bend slip err=" << worstBendSlipError
              << ", rate spread=" << worstRateSpreadDb
              << " dB, zero-slip limit=" << maxResidual << '\n';
}
} // namespace

int main()
{
    testReleasedTriangleOdeAndBoundary();
    testEngineWrittenSlipMatchesExactSpectrum();
    if (failures == 0)
        std::cout << "PluckRelease tests passed\n";
    return failures == 0 ? 0 : 1;
}
