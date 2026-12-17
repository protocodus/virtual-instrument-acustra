// Render annotated performances through the shipping JUCE-free engine.
// Input: ACUSTRA_PERFORMANCE_V1 sample_rate frame_count, then ordered rows
// frame channel midi velocity bend_semitones. Velocity zero means note-off.
// Channels 1-6 fix the played string (lowest to highest); simultaneous note-offs
// precede note-ons. Output is headerless little-endian float32 stereo.
// Optional flags follow the capture/picking positionals; omitting them
// renders the defaults (Standard tuning, Dreadnought, Spruce).
// --observe writes, instead of the output, what the under-saddle piezo's
// chain sees at a stage (getLastPiezoProbe), in volts: piezo_voltage, on both
// channels, the jack where the preamp takes it; piezo_levels the element's
// open-circuit voltage (left) and the jack (right); piezo_stages U1A's input
// (left) and U1B's drive before its output swing (right), both about the
// preamp's 4.5 V bias. Tools/CalibratePiezo.py checks the chain's headroom
// from them. --touch sets the Touch control (default 0.58), and
// --pluck-position the Pluck Position (default 0.28; 0 is at the bridge),
// --room the Room (default 0, the engine's; the plug-in's is 0.5) and
// --output-scale scales the default Output gain (0..1) before protection.
// --piezo-mix sets the Piezo Mix (default 0, the engine's; the plug-in's is 0.2).
// AcustraPerformanceRenderer --piezo-unit [--calibration FILE] renders
// nothing and prints the piezo's force unit the engine uses with that
// calibration (the fitted one by default): newtons per engine force unit and
// the displacement unit in metres it comes from (PiezoDesign item 2), for
// Tools/CalibratePiezo.py.
// AcustraPerformanceRenderer --capture-dips renders nothing and prints the
// centres of the default construction's capture dips at 48 kHz, the
// construction the capture fit's sources are rendered with, for
// Tools/FitCaptureVoicing.py.
#include "DSP/AcustraEngine.h"
#include "CalibrationFile.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <locale>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{
struct Event
{
    std::int64_t frame {};
    int channel {}, note {}, velocity {};
    float bend {};
};
}

int main(int argc, char** argv)
{
    if (argc >= 2 && std::string(argv[1]) == "--piezo-unit")
    {
        try
        {
            auto calibration = acustra::fittedPhysicalCalibration;
            if (argc == 4 && std::string(argv[2]) == "--calibration")
                calibration = acustra::offline::readCalibration(argv[3]);
            else if (argc != 2)
                throw std::runtime_error("usage: --piezo-unit [--calibration FILE]");
            acustra::AcustraEngine engine;
            engine.setPhysicalCalibration(calibration);
            const double newtons = engine.getPiezoNewtonsPerUnit();
            std::cout.imbue(std::locale::classic());
            std::cout.precision(17);
            std::cout << "piezo_newtons_per_unit " << newtons << "\n"
                      << "displacement_metres_per_unit " << newtons / 48000.0 << "\n";
            return 0;
        }
        catch (const std::exception& error)
        {
            std::cerr << error.what() << "\n";
            return 1;
        }
    }
    if (argc == 2 && std::string(argv[1]) == "--capture-dips")
    {
        auto engine = std::make_unique<acustra::AcustraEngine>();
        engine->setParameters(acustra::EngineParameters {});
        engine->prepare(48000.0, 64);
        const auto dips = engine->getCaptureDips();
        std::cout.imbue(std::locale::classic());
        std::cout.precision(9);
        std::cout << "air_mode_hz " << dips.airModeHz << "\n"
                  << "mid_peak_hz " << dips.midPeakHz << "\n";
        return 0;
    }
    if (argc < 3)
    {
        std::cerr << "usage: AcustraPerformanceRenderer EVENTS OUTPUT.f32 "
                     "[stereo_mic|mono_mic|piezo "
                     "finger|pick|thumb] "
                     "[--tuning standard|drop_d|dadgad|open_g] "
                     "[--body-shape parlor|auditorium|dreadnought|jumbo] "
                     "[--body-material spruce|mahogany|maple] "
                     "[--touch 0..1] [--pluck-position 0..1] [--room 0..1] "
                     "[--piezo-mix 0..1] [--exact-intonation 0|1] [--output-scale 0..1] "
                     "[--calibration FILE] "
                     "[--observe piezo_voltage|piezo_levels|piezo_stages]\n";
        return 2;
    }
    try
    {
        acustra::EngineParameters parameters;
        auto calibration = acustra::fittedPhysicalCalibration;
        int optionStart = 3;
        while (optionStart < argc && !std::string(argv[optionStart]).starts_with("--"))
            ++optionStart;
        const int positionalCount = optionStart - 3;
        if (positionalCount != 0 && positionalCount != 2)
            throw std::runtime_error("expected capture and picking");
        if (positionalCount >= 2)
        {
            // Old command lines remain accepted, with the same remap used by
            // the engine; no retired magnetic/individual/ideal signal survives.
            const std::array captures { "stereo_mic", "treble_mic", "bass_mic",
                "saddle_piezo", "magnetic", "upper_mic", "loaded_piezo", "mono_mic", "piezo" };
            constexpr std::array modes { acustra::CaptureType::StereoMic,
                acustra::CaptureType::MonoMic, acustra::CaptureType::MonoMic,
                acustra::CaptureType::Piezo, acustra::CaptureType::Piezo,
                acustra::CaptureType::MonoMic, acustra::CaptureType::Piezo,
                acustra::CaptureType::MonoMic, acustra::CaptureType::Piezo };
            const std::array techniques { "finger", "pick", "thumb" };
            const auto capture = std::find(captures.begin(), captures.end(), std::string(argv[3]));
            const auto technique = std::find(techniques.begin(), techniques.end(), std::string(argv[4]));
            if (capture == captures.end() || technique == techniques.end())
                throw std::runtime_error("unknown capture or picking technique");
            parameters.capture = modes[static_cast<std::size_t>(capture - captures.begin())];
            parameters.picking = static_cast<acustra::PickingTechnique>(technique - techniques.begin());
        }
        bool tuningSeen = false;
        bool shapeSeen = false, woodSeen = false, calibrationSeen = false;
        bool observeSeen = false, touchSeen = false, pluckSeen = false, roomSeen = false;
        bool piezoMixSeen = false, exactIntonationSeen = false, outputScaleSeen = false;
        // 1 holds every contact to its reference pitch, without the
        // fretting finger's own few-cent draw (frettingPitchCents), so a
        // measurement reads the tuning and not the player.
        bool exactIntonation = false;
        // 0: the output; 1: piezo_voltage; 2: piezo_levels; 3: piezo_stages.
        int observation = 0;
        for (int index = optionStart; index < argc; index += 2)
        {
            if (index + 1 >= argc)
                throw std::runtime_error("missing render option value");
            const std::string option(argv[index]), value(argv[index + 1]);
            if (option == "--tuning" && !tuningSeen)
            {
                // The plug-in's Tuning choices, in their order.
                const std::array choices { "standard", "drop_d", "dadgad", "open_g" };
                const auto found = std::find(choices.begin(), choices.end(), value);
                if (found == choices.end())
                    throw std::runtime_error("unknown tuning");
                parameters.tuning = static_cast<acustra::Tuning>(found - choices.begin());
                tuningSeen = true;
            }
            else if (option == "--body-shape" && !shapeSeen)
            {
                const std::array choices { "parlor", "auditorium", "dreadnought", "jumbo" };
                const auto found = std::find(choices.begin(), choices.end(), value);
                if (found == choices.end())
                    throw std::runtime_error("unknown body shape");
                parameters.shape = static_cast<acustra::BodyShape>(found - choices.begin());
                shapeSeen = true;
            }
            else if (option == "--body-material" && !woodSeen)
            {
                const std::array choices { "spruce", "mahogany", "maple" };
                const auto found = std::find(choices.begin(), choices.end(), value);
                if (found == choices.end())
                    throw std::runtime_error("unknown body material");
                parameters.bodyMaterial = static_cast<acustra::BodyMaterial>(found - choices.begin());
                woodSeen = true;
            }
            else if (option == "--observe" && !observeSeen)
            {
                const std::array observations { "piezo_voltage", "piezo_levels", "piezo_stages" };
                const auto found = std::find(observations.begin(), observations.end(), value);
                if (found == observations.end())
                    throw std::runtime_error("unknown observation");
                observation = 1 + static_cast<int>(found - observations.begin());
                observeSeen = true;
            }
            else if (option == "--touch" && !touchSeen)
            {
                std::size_t used = 0;
                const float touch = std::stof(value, &used);
                if (used != value.size() || !(touch >= 0.0f && touch <= 1.0f))
                    throw std::runtime_error("touch must be between 0 and 1");
                parameters.touch = touch;
                touchSeen = true;
            }
            else if (option == "--pluck-position" && !pluckSeen)
            {
                std::size_t used = 0;
                const float position = std::stof(value, &used);
                if (used != value.size() || !(position >= 0.0f && position <= 1.0f))
                    throw std::runtime_error("pluck position must be between 0 and 1");
                parameters.pluckPosition = position;
                pluckSeen = true;
            }
            else if (option == "--room" && !roomSeen)
            {
                std::size_t used = 0;
                const float room = std::stof(value, &used);
                if (used != value.size() || !(room >= 0.0f && room <= 1.0f))
                    throw std::runtime_error("room must be between 0 and 1");
                parameters.room = room;
                roomSeen = true;
            }
            else if (option == "--piezo-mix" && !piezoMixSeen)
            {
                std::size_t used = 0;
                const float mix = std::stof(value, &used);
                if (used != value.size() || !(mix >= 0.0f && mix <= 1.0f))
                    throw std::runtime_error("piezo mix must be between 0 and 1");
                parameters.piezoMix = mix;
                piezoMixSeen = true;
            }
            else if (option == "--output-scale" && !outputScaleSeen)
            {
                std::size_t used = 0;
                const float scale = std::stof(value, &used);
                if (used != value.size() || !(scale >= 0.0f && scale <= 1.0f))
                    throw std::runtime_error("output scale must be between 0 and 1");
                parameters.outputGain *= scale;
                outputScaleSeen = true;
            }
            else if (option == "--calibration" && !calibrationSeen)
            {
                calibration = acustra::offline::readCalibration(value);
                calibrationSeen = true;
            }
            else if (option == "--exact-intonation" && !exactIntonationSeen)
            {
                if (value != "0" && value != "1")
                    throw std::runtime_error("exact intonation must be 0 or 1");
                exactIntonation = value == "1";
                exactIntonationSeen = true;
            }
            else
                throw std::runtime_error("unknown or repeated render option");
        }
        const auto openNotes = acustra::AcustraEngine::openNotes(parameters.tuning);
        std::ifstream input(argv[1]);
        input.imbue(std::locale::classic());
        std::string format;
        int sampleRate {};
        std::int64_t frames {};
        if (!(input >> format >> sampleRate >> frames)
            || format != "ACUSTRA_PERFORMANCE_V1"
            || sampleRate < 8000 || sampleRate > 192000
            || frames < 1 || frames > 60LL * sampleRate)
            throw std::runtime_error("invalid performance header (maximum 60 seconds)");
        std::vector<Event> events;
        while (input >> std::ws && input.peek() != std::char_traits<char>::eof())
        {
            Event event;
            if (!(input >> event.frame >> event.channel >> event.note
                        >> event.velocity >> event.bend)
                || event.frame < 0 || event.frame >= frames
                || event.channel < 1 || event.channel > 6
                || event.velocity < 0 || event.velocity > 127
                || event.note < 0 || event.note > 127
                || !std::isfinite(event.bend) || std::abs(event.bend) > 0.5f
                || (!events.empty() && event.frame < events.back().frame))
                throw std::runtime_error("invalid or unordered performance event");
            const int fret = event.note - openNotes[static_cast<std::size_t>(event.channel - 1)];
            if (fret < 0 || fret > acustra::AcustraEngine::fretCount)
                throw std::runtime_error("performance requests an unplayable string/fret");
            events.push_back(event);
        }
        if (events.empty())
            throw std::runtime_error("performance contains no events");
        if (std::filesystem::exists(argv[2]))
            throw std::runtime_error("output already exists");

        acustra::AcustraEngine engine;
        constexpr int blockSize = 127;
        engine.setPhysicalCalibration(calibration);
        engine.setParameters(parameters);
        if (exactIntonation)
        {
            auto realism = engine.performanceRealism();
            realism.frettingPitch = false;
            engine.setPerformanceRealism(realism);
        }
        engine.prepare(sampleRate, blockSize);
        engine.setStringPerChannelMode(true);
        std::ofstream output(argv[2], std::ios::binary);
        if (!output)
            throw std::runtime_error("could not create output");
        std::array<float, blockSize> left {}, right {};
        std::size_t nextEvent = 0;
        for (std::int64_t frame = 0; frame < frames;)
        {
            while (nextEvent < events.size() && events[nextEvent].frame == frame)
            {
                const auto& event = events[nextEvent++];
                if (event.velocity == 0)
                    engine.noteOff(event.note, event.channel);
                else
                {
                    engine.setPitchBend(event.bend, event.channel);
                    engine.noteOn(event.note, event.velocity / 127.0f, event.channel);
                }
            }
            const auto nextFrame = nextEvent < events.size() ? events[nextEvent].frame : frames;
            const int count = static_cast<int>(std::min<std::int64_t>(blockSize, nextFrame - frame));
            if (observation != 0)
                for (int index = 0; index < count; ++index)
                {
                    // The engine renders identically at any block size.
                    const auto at = static_cast<std::size_t>(index);
                    engine.process(left.data() + at, right.data() + at, 1);
                    const auto probe = engine.getLastPiezoProbe();
                    left[at] = observation == 1 ? probe.jack
                        : observation == 2 ? probe.openCircuit : probe.bufferInput;
                    right[at] = observation == 1 ? probe.jack
                        : observation == 2 ? probe.jack : probe.gainStageDrive;
                }
            else
                engine.process(left.data(), right.data(), count);
            for (int index = 0; index < count; ++index)
                for (float value : { left[static_cast<std::size_t>(index)],
                                     right[static_cast<std::size_t>(index)] })
                {
                    if (!std::isfinite(value))
                        throw std::runtime_error("engine produced non-finite samples");
                    const auto bits = std::bit_cast<std::uint32_t>(value);
                    const std::array<char, 4> bytes {
                        static_cast<char>(bits), static_cast<char>(bits >> 8),
                        static_cast<char>(bits >> 16), static_cast<char>(bits >> 24) };
                    output.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
                }
            frame += count;
        }
        output.close();
        if (output.fail())
            throw std::runtime_error("could not write output");
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
