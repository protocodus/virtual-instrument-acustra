#pragma once

#include "ProtocodusDSP/Reverbs/AcousticCaptureRoom.h"

namespace protocodus::dsp::reverbs {

struct AcousticCaptureRoomTestAccess
{
    static const auto& leftGains(const AcousticCaptureRoom& r) { return r.tapLeft; }
    static const auto& rightGains(const AcousticCaptureRoom& r) { return r.tapRight; }
    static const auto& absorptionGain(const AcousticCaptureRoom& r) { return r.absorptionGain; }
    static const auto& absorptionPole(const AcousticCaptureRoom& r) { return r.absorptionPole; }
    static const auto& lengths(const AcousticCaptureRoom& r) { return r.lengths; }
    static const auto& sideState(const AcousticCaptureRoom& r) { return r.sideHighpassState; }

    static void isolateReflection(AcousticCaptureRoom& r, std::size_t tap, float left, float right)
    {
        r.tapLeft.fill(0.0f);
        r.tapRight.fill(0.0f);
        r.tapLeft[tap] = left;
        r.tapRight[tap] = right;
        r.earlyCoefficient = r.outputScale = 1.0f;
        r.lateInput = 0.0f;
    }

    template<class Finite>
    static bool stable(const AcousticCaptureRoom& r, Finite finite)
    {
        for (std::size_t i = 0; i < r.absorptionPole.size(); ++i)
            if (!(std::abs(r.absorptionPole[i]) < 1 && r.absorptionGain[i] >= 0
                  && r.absorptionGain[i] / (1 - r.absorptionPole[i]) < 1))
                return false;
        return finite(r.absorptionState) && finite(r.sideHighpassState)
            && finite(r.currentLeft) && finite(r.currentRight)
            && finite(r.earlyLeft) && finite(r.earlyRight) && finite(r.inputState)
            && finite(r.outputScale) && r.outputScale > 0;
    }

    template<class Finite>
    static bool buffersFinite(const AcousticCaptureRoom& r, Finite finite)
    {
        return finite(r.lines) && finite(r.early) && finite(r.diffusers);
    }

    static bool rateConversion(const MultirateCaptureRoom& r) { return r.rateConversion; }
    static int converterLength(const MultirateCaptureRoom& r) { return r.converterLength; }
    static const auto& converterCoefficients(const MultirateCaptureRoom& r)
    {
        return r.converterCoefficients;
    }

    template<class Finite>
    static bool buffersFinite(const MultirateCaptureRoom& r, Finite finite)
    {
        return buffersFinite(static_cast<const AcousticCaptureRoom&>(r), finite)
            && finite(r.converterInput) && finite(r.converterStereo)
            && finite(r.accumulator) && finite(r.previousLeft) && finite(r.previousRight);
    }
};

} // namespace protocodus::dsp::reverbs
