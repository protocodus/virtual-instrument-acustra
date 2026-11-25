// The approved observer is a constant complex-pressure mixture, not an EQ
// or a change to the vibrating instrument. Its 48 kHz reference predates the
// production implementation; rate checks apply the independent hold mapping.
#include "DSP/AcustraEngine.h"

#include <array>
#include <cmath>
#include <complex>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <set>
#include <string>
#include <vector>

namespace acustra
{
struct AcustraEngineTestAccess
{
    struct Observation
    {
        std::complex<double> pole;
        std::array<std::complex<double>, 4> residue;
    };
    static Observation observation(const AcustraEngine& engine, int shape, int wood, int slot)
    {
        const auto& mode = engine.bodyConfigurations_[3 * shape + wood].modes[slot];
        return { { mode.poleReal, mode.poleImaginary }, {{
            { mode.leftReal, mode.leftImaginary },
            { mode.rightReal, mode.rightImaginary },
            { mode.leftMomentReal, mode.leftMomentImaginary },
            { mode.rightMomentReal, mode.rightMomentImaginary }
        }} };
    }
    static int count(const AcustraEngine& engine, int shape, int wood)
    {
        return engine.bodyConfigurations_[3 * shape + wood].count;
    }
    // The slots g21's own bank fills; the joint body and the continuation follow.
    static int ordered(const AcustraEngine& engine, int shape, int wood)
    {
        return engine.bodyConfigurations_[3 * shape + wood].ordered;
    }
};
}

namespace
{
using Engine = acustra::AcustraEngine;
using Access = acustra::AcustraEngineTestAccess;
using Complex = std::complex<double>;
constexpr double pi = 3.141592653589793238462643383279502884;
int failures = 0;
void expect(bool okay, const std::string& message)
{
    if (!okay)
    {
        ++failures;
        if (failures <= 16) std::cerr << "FAIL: " << message << '\n';
    }
}
struct Reference
{
    int shape {}, wood {}, mode {};
    std::array<Complex, 4> residue {};
};
std::vector<Reference> readReference(const char* path)
{
    std::ifstream input(path);
    if (!input) throw std::runtime_error("cannot read approved observer fixture");
    std::vector<Reference> result;
    std::string line;
    while (std::getline(input, line))
    {
        if (line.empty() || line[0] == '#' || line.rfind("shape,", 0) == 0) continue;
        for (char& c : line) if (c == ',') c = ' ';
        std::istringstream values(line);
        Reference row;
        if (!(values >> row.shape >> row.wood >> row.mode))
            throw std::runtime_error("invalid observer fixture key");
        for (auto& residue : row.residue)
        {
            double real {}, imaginary {};
            if (!(values >> real >> imaginary) || !std::isfinite(real) || !std::isfinite(imaginary))
                throw std::runtime_error("invalid observer fixture residue");
            residue = {real, imaginary};
        }
        std::string extra;
        if (values >> extra || row.shape < 0 || row.shape > 3 || row.wood < 0 || row.wood > 2
            || row.mode < 0 || row.mode >= 160)
            throw std::runtime_error("invalid observer fixture record");
        result.push_back(row);
    }
    if (result.size() != 144) throw std::runtime_error("incomplete approved observer fixture");
    std::array<std::array<int, 3>, 4> counts {};
    std::set<std::array<int, 3>> keys;
    for (const auto& row : result)
    {
        if (!keys.insert({row.shape,row.wood,row.mode}).second)
            throw std::runtime_error("duplicate observer fixture mode");
        ++counts[row.shape][row.wood];
    }
    for (const auto& shape : counts)
        for (int count : shape)
            if (count != 12) throw std::runtime_error("fixture must cover all 12 constructions equally");
    return result;
}

double relativeError(Complex actual, Complex expected)
{
    return std::abs(actual - expected) / std::max(std::abs(expected), 1.0e-12);
}

void testApprovedObservation(const std::vector<Reference>& rows)
{
    auto engine = std::make_unique<Engine>();
    // Frozen approved microphone mixture precedes player-contact damping.
    // Preserve that observation fixture; production loaded rate mapping and
    // calibration-domain checks below remain enabled. It precedes the
    // radiation rule too (rocking 1.9.66, pushing 1.9.70), which scales the
    // measured paths the mixture observes, not the mixture
    // (testRadiationRuleScope).
    auto realism = engine->performanceRealism();
    realism.playerBodyLoading = false;
    realism.typicalRadiation = false;
    engine->setPerformanceRealism(realism);
    engine->prepare(48000, 64);
    double worst = 0.0;
    for (const auto& row : rows)
    {
        const auto actual = Access::observation(*engine, row.shape, row.wood, row.mode);
        for (std::size_t axis = 0; axis < row.residue.size(); ++axis)
        {
            const double error = relativeError(actual.residue[axis], row.residue[axis]);
            worst = std::max(worst, error);
            expect(error < 2.0e-5, "approved force/moment microphone mixture differs at construction "
                + std::to_string(3 * row.shape + row.wood) + ", slot " + std::to_string(row.mode)
                + ", observation " + std::to_string(axis));
        }
    }
    std::cout << "approved observer: " << rows.size() * 4
              << " complex residues, max relative error " << worst << '\n';
}

// The radiation rule (TypicalRadiationData.h) scales g21's force and moment
// observations, never a pole, at every construction. The continuation's
// residues follow the bank's top octave, which g21's modes under 3 kHz
// reach only through their tails.
void testRadiationRuleScope()
{
    auto typical = std::make_unique<Engine>();
    auto measured = std::make_unique<Engine>();
    auto realism = measured->performanceRealism();
    realism.typicalRadiation = false;
    measured->setPerformanceRealism(realism);
    typical->prepare(48000, 64);
    measured->prepare(48000, 64);
    int force = 0, moment = 0;
    for (int shape = 0; shape < 4; ++shape)
        for (int wood = 0; wood < 3; ++wood)
        {
            const int count = Access::count(*typical, shape, wood);
            expect(count == Access::count(*measured, shape, wood)
                       && Access::ordered(*typical, shape, wood) == Access::ordered(*measured, shape, wood),
                   "the radiation rule changed a construction's mode count");
            for (int slot = 0; slot < count; ++slot)
            {
                const auto a = Access::observation(*typical, shape, wood, slot);
                const auto b = Access::observation(*measured, shape, wood, slot);
                expect(a.pole == b.pole, "the radiation rule moved a pole at construction "
                       + std::to_string(3 * shape + wood) + ", slot " + std::to_string(slot));
                if (slot >= Access::ordered(*typical, shape, wood))
                    continue;
                force += (a.residue[0] != b.residue[0]) + (a.residue[1] != b.residue[1]);
                moment += (a.residue[2] != b.residue[2]) + (a.residue[3] != b.residue[3]);
            }
        }
    expect(force > 0 && moment > 0, "the radiation rule left the force or the moment observations");
    std::cout << "radiation rule: " << force << " force and " << moment
              << " moment observations of g21's modes scaled, poles kept\n";
}

void testRateMapping(const std::vector<Reference>& rows)
{
    auto reference = std::make_unique<Engine>();
    reference->prepare(48000, 64);
    auto engine = std::make_unique<Engine>();
    // Re-prepare the same object to catch a frozen/stale observer cache.
    for (double rate : {8000., 24000., 44100., 96000., 192000., 384000., 48000.})
    {
        engine->prepare(rate, 64);
        double worst = 0.0;
        int compared = 0, inactive = 0;
        for (const auto& row : rows)
        {
            // Continuation grid/count follows available bandwidth; it is not
            // the same set of poles at every rate. Its approved 48 kHz values
            // are checked above, without imposing a false all-rate golden.
            if (row.mode >= 141) continue;
            const auto base = Access::observation(*reference, row.shape, row.wood, row.mode);
            const auto actual = Access::observation(*engine, row.shape, row.wood, row.mode);
            if (actual.pole.imag() == 0.0)
            {
                for (const auto value : actual.residue)
                    expect(value == Complex {}, "inactive above-band observation is not zero");
                ++inactive;
                continue;
            }
            const double frequency = std::arg(base.pole) * 48000. / (2. * pi);
            const auto sinc = [frequency] (double fs)
            {
                const double x = pi * frequency / fs;
                return std::sin(x) / x;
            };
            // For a fixed continuous pole s, the held-input residue is
            // proportional to (exp(s/fs)-1)/s. Correct the reference hold's
            // sinc droop separately; the complex observer itself is fixed.
            const Complex scale = (actual.pole - Complex(1.0)) / (base.pole - Complex(1.0))
                * (sinc(48000.) / sinc(rate));
            for (std::size_t axis = 0; axis < row.residue.size(); ++axis)
            {
                // The frozen CSV pins the pre-contact capture above; this
                // cross-rate check follows the production loaded 48 kHz
                // observation, including its continuous-pole correction.
                const double error = relativeError(actual.residue[axis], base.residue[axis] * scale);
                worst = std::max(worst, error);
                expect(error < 2.0e-4, "observer changes with rate beyond the complex hold mapping");
                ++compared;
            }
        }
        std::cout << "observer rate " << rate << ": " << compared << " complex residues, "
                  << inactive << " inactive modes, max relative error " << worst << '\n';
    }
}

void testCalibrationDomain()
{
    // The four low spatial kernels were validated independently on the
    // full continuous-pole rectangle f=45..400 Hz, Q=.05..150. Cover the
    // actual sanitized frequency/Q extrema of every construction so a
    // future physical calibration cannot silently exceed that envelope.
    // Other calibration fields only scale residues/drive; they do not move
    // these pole arguments. The observation must remain finite there too.
    auto engine = std::make_unique<Engine>();
    double minimumFrequency = 1.0e30, maximumFrequency = 0.0;
    double minimumQ = 1.0e30, maximumQ = 0.0;
    int poles = 0;
    for (float frequencyScale : {.96f, 1.04f})
        for (float qScale : {.05f, 1.8f})
            for (float residueTilt : {-6.0f, 6.0f})
                for (float airGain : {.25f, 32.0f})
                {
                    auto calibration = acustra::fittedPhysicalCalibration;
                    calibration.bodyFrequencyScale = frequencyScale;
                    calibration.bodyQScale = qScale;
                    calibration.residueTiltDbPerOctave = residueTilt;
                    calibration.lowBodyModeGain = airGain;
                    engine->setPhysicalCalibration(calibration);
                    engine->prepare(48000, 64);
                    for (int shape = 0; shape < 4; ++shape)
                        for (int wood = 0; wood < 3; ++wood)
                            for (int slot : {0, 1, 133, 134})
                            {
                                const auto actual = Access::observation(*engine, shape, wood, slot);
                                const double frequency = std::arg(actual.pole) * 48000. / (2. * pi);
                                const double q = -pi * frequency / (48000. * std::log(std::abs(actual.pole)));
                                minimumFrequency = std::min(minimumFrequency, frequency);
                                maximumFrequency = std::max(maximumFrequency, frequency);
                                minimumQ = std::min(minimumQ, q);
                                maximumQ = std::max(maximumQ, q);
                                expect(std::isfinite(frequency) && frequency >= 45. && frequency <= 400.
                                           && std::isfinite(q) && q >= .05 && q <= 150.,
                                       "calibrated spatial pole left the validated Green-kernel domain");
                                for (const auto residue : actual.residue)
                                    expect(std::isfinite(residue.real()) && std::isfinite(residue.imag()),
                                           "calibration corner produced a nonfinite observer residue");
                                ++poles;
                            }
                }
    std::cout << "spatial calibration corners: " << poles << " poles, frequency "
              << minimumFrequency << ".." << maximumFrequency << " Hz, Q "
              << minimumQ << ".." << maximumQ << '\n';
}
}

int main(int argc, char** argv)
{
    try
    {
        if (argc != 2) throw std::runtime_error("expected approved fixture path");
        const auto rows = readReference(argv[1]);
        testApprovedObservation(rows);
        testRadiationRuleScope();
        testRateMapping(rows);
        testCalibrationDomain();
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return failures == 0 ? 0 : 1;
}
