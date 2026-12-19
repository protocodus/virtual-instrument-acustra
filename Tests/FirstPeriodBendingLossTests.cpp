// The first period's bending sections come from a local fast path
// (Source/DSP/FirstPeriodBendingLoss.h) that shares the searches of the six
// designs. It must give the shared routine's bits: every section's gain, a1,
// a2, n1 and n2 against filters::DesignBendingLoss(factor * 2^-k, ...) for
// k = 6 ... 1, over the arguments the engine really designs with (every
// preset's strings, every fret, detunes across the whole Detune and fretting
// range, 44.1, 48 and 96 kHz) and a dense sweep around them, plus arguments
// outside the fast path's range, which it hands to the shared routine.
#include "DSP/AcustraEngine.h"
#include "DSP/AcustraPresets.h"
#include "DSP/FirstPeriodBendingLoss.h"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace acustra
{
struct AcustraEngineTestAccess
{
    struct Arguments
    {
        double factor;
        double inharmonicity;
        double fundamental;
    };
    // Configure a string as a pluck does and read what firePluck passes to
    // firstPeriodBendingLoss.
    static Arguments pluckArguments(AcustraEngine& engine, int string, int fret,
                                    float detuneCents)
    {
        auto& voice = engine.voices_[static_cast<std::size_t>(string)];
        voice.midiNote = voice.openMidi + fret;
        voice.noteDetuneCents = detuneCents;
        engine.configureVoice(voice, string, voice.midiNote, true);
        return { static_cast<double>(voice.bendingLossFactor),
                 static_cast<double>(voice.dispersionDesignInharmonicity),
                 static_cast<double>(voice.dispersionDesignFrequency) };
    }
};
} // namespace acustra

namespace
{
namespace filters = protocodus::dsp::filters;
using Access = acustra::AcustraEngineTestAccess;

int failures = 0;
long comparisons = 0;

void expect(bool condition, const std::string& message)
{
    if (!condition)
    {
        ++failures;
        if (failures <= 20)
            std::cerr << "FAIL: " << message << '\n';
    }
}

bool sameBits(const filters::LossSectionDesign& a, const filters::LossSectionDesign& b)
{
    const std::array<double, 5> left { a.gain, a.a1, a.a2, a.n1, a.n2 };
    const std::array<double, 5> right { b.gain, b.a1, b.a2, b.n1, b.n2 };
    return std::memcmp(left.data(), right.data(), sizeof left) == 0;
}

// The shared routine, called as the engine called it before the fast path.
std::array<filters::LossSectionDesign, 6> shared(double factor, double inharmonicity,
                                                 double fundamental, double sampleRate)
{
    std::array<filters::LossSectionDesign, 6> sections {};
    double part = 1.0 / 64.0;
    for (auto& section : sections)
    {
        section = filters::DesignBendingLoss(factor * part, inharmonicity, fundamental,
                                             sampleRate);
        part *= 2.0;
    }
    return sections;
}

int designed = 0;

void compare(double factor, double inharmonicity, double fundamental, double sampleRate)
{
    const auto expected = shared(factor, inharmonicity, fundamental, sampleRate);
    const auto actual = acustra::detail::firstPeriodBendingDesigns(
        factor, inharmonicity, fundamental, sampleRate);
    for (std::size_t knot = 0; knot < expected.size(); ++knot)
    {
        designed += expected[knot].a1 != 0.0 ? 1 : 0;
        expect(sameBits(expected[knot], actual[knot]),
               "knot " + std::to_string(knot) + " at factor " + std::to_string(factor)
                   + ", B " + std::to_string(inharmonicity) + ", f0 "
                   + std::to_string(fundamental) + ", rate " + std::to_string(sampleRate));
    }
    ++comparisons;
}

void engineArguments()
{
    // The Detune control's draw spans +-20 cents and the finger's +-3.
    constexpr std::array<float, 9> detunes { -23.0f, -17.5f, -9.0f, -2.5f, 0.0f,
                                             1.5f, 8.0f, 15.5f, 23.0f };
    constexpr std::array<double, 3> rates { 44100.0, 48000.0, 96000.0 };
    std::vector<Access::Arguments> seen;
    for (const double rate : rates)
    {
        for (const auto& preset : acustra::factoryPresets)
        {
            auto engine = std::make_unique<acustra::AcustraEngine>();
            engine->prepare(rate, 256);
            engine->setParameters(acustra::engineParameters(preset));
            for (int string = 0; string < acustra::AcustraEngine::stringCount; ++string)
                for (int fret = 0; fret <= acustra::AcustraEngine::fretCount; ++fret)
                    for (const float detune : detunes)
                    {
                        const auto arguments = Access::pluckArguments(*engine, string, fret,
                                                                      detune);
                        compare(arguments.factor, arguments.inharmonicity,
                                arguments.fundamental, rate);
                        if (detune == 0.0f && rate == 48000.0)
                            seen.push_back(arguments);
                    }
        }
    }
    // A dense sweep around the real arguments: the pitch in 1-cent steps
    // over +-25 cents, and the factor and inharmonicity by +-12%, at each
    // rate.
    for (const auto& arguments : seen)
        for (const double rate : rates)
            for (int cents = -25; cents <= 25; ++cents)
            {
                const double fundamental = arguments.fundamental * std::pow(2.0, cents / 1200.0);
                for (const double scale : { 0.88, 1.0, 1.12 })
                {
                    compare(arguments.factor * scale, arguments.inharmonicity, fundamental, rate);
                    compare(arguments.factor, arguments.inharmonicity * scale, fundamental, rate);
                }
            }
}

void edges()
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();
    // Outside the fast path's range, or no collocation range at all: the
    // shared routine's own answer, whatever it is.
    for (const double factor : { 0.0, -1.0e-3, 1.0e-13, 1.0e-12, 3.0e-4, 1.0e12, 1.0e13, nan, inf })
        for (const double inharmonicity : { 0.0, 1.0e-13, 1.0e-12, 2.0e-5, 1.0e-2, 1.0e12, nan })
            for (const double fundamental : { 0.0, 1.0e-13, 1.0e-12, 82.4, 1318.5, 20000.0,
                                              1.0e12, 1.0e13, nan })
                for (const double rate : { 0.0, 8000.0, 44100.0, 192000.0, 1.0e12, nan })
                    compare(factor, inharmonicity, fundamental, rate);
}
} // namespace

int main()
{
    engineArguments();
    const int realDesigns = designed;
    edges();
    std::cout << comparisons << " argument sets, " << realDesigns
              << " designed sections on the engine's sweep\n";
    // Only to show the sweep exercised designs, not the defaults of a
    // refused design: how many it designs is the model's, not under test.
    expect(realDesigns > 100000, "the sweep designs sections");
    if (failures != 0)
    {
        std::cerr << failures << " failures\n";
        return 1;
    }
    std::cout << "FirstPeriodBendingLoss: all designs bit-identical\n";
    return 0;
}
