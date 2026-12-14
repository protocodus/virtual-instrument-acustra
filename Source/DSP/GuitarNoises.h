#pragma once

#include "ProtocodusDSP/Oscillators/ContactGestures.h"

#include <array>
#include <cstddef>

namespace acustra
{
enum class GuitarNoise
{
    FretMove, PalmKnock, FingerKnock, FistKnock, FingersSlap, PalmSlap, Count
};

// Short external contacts on the guitar. Delegates synthesis to
// protocodus::dsp::oscillators::ContactGestures<12> with Acustra's authored
// gesture profiles.
class GuitarNoises
{
public:
    using Drive = protocodus::dsp::oscillators::ContactGestureDrive;

    void restart() noexcept { gestures_.Restart(); }
    void clear() noexcept { gestures_.Clear(); }
    [[nodiscard]] bool active() const noexcept { return gestures_.Active(); }

    void stopChannels(int firstChannel, int lastChannel) noexcept
    {
        gestures_.StopChannels(firstChannel, lastChannel);
    }

    void trigger(GuitarNoise gesture, float velocity, int channel, double rate) noexcept
    {
        const auto index = static_cast<std::size_t>(gesture);
        if (index >= profiles.size())
            return;
        gestures_.Trigger(profiles[index], velocity, channel, rate);
    }

    [[nodiscard]] Drive render() noexcept { return gestures_.Render(); }

private:
    using Profile = protocodus::dsp::oscillators::ContactGestureProfile;

    // Position is a bounded effective force/moment lever arm into the
    // existing body model, not a measured two-dimensional tap-point map.
    // Winding-ridge rate rises with sliding speed; a slower pass lasts
    // longer and is quieter for comparable finger pressure and travel.
    // See Pakarinen, Penttinen & Bank (2007), "Analysis of handling noises
    // on wound strings". Contact/air levels here are authored, not fitted
    // measurements. Fretting gestures deliberately sit below body strikes.
    static constexpr std::array<Profile, static_cast<std::size_t>(GuitarNoise::Count)> profiles {{
        { 0.2800f, 3050.0f, 0.00048f, 0.00066f, 0.00090f, -0.034f, 0.00f, true,  0, 0.0000f, 0.18f, 0.098f }, // quiet winding movement
        { 0.0082f,  620.0f, 0.0110f,  0.0038f,  0.0015f,   0.036f, 0.00f, false, 0, 0.0000f, 0.18f, 0.098f }, // palm knock, lower bout
        { 0.0016f, 3150.0f, 0.0160f,  0.0028f,  0.0048f,  -0.019f, 0.36f, false, 0, 0.0000f, 0.18f, 0.098f }, // finger knock, upper bout
        { 0.0057f, 1080.0f, 0.0100f,  0.0030f,  0.0022f,   0.075f, 0.23f, false, 0, 0.0000f, 0.18f, 0.098f }, // fist knock, side
        { 0.0018f, 4400.0f, 0.0080f,  0.0022f,  0.0040f,  -0.055f, 0.00f, false, 3, 0.0026f, 0.42f, 0.098f }, // finger slap, upper bout
        { 0.0032f, 2650.0f, 0.0075f,  0.0045f,  0.0028f,   0.052f, 0.00f, false, 1, 0.0024f, 0.36f, 0.098f }, // palm slap, lower bout
    }};

    protocodus::dsp::oscillators::ContactGestures<12> gestures_ {};
};
} // namespace acustra
