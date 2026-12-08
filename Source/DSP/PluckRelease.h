#pragma once

#include "ProtocodusDSP/Math/Builtins.h"
#include "ProtocodusDSP/Math/FastMath.h"

#include <algorithm>

namespace acustra::detail
{
// Exact analytical periodic steady-state displacement of a unit-height triangle
// anchored at zero at the bridge (t = 0) with apex at `position * period`,
// after the continuous one-pole slip ODE:
//   tau dy/dt + y = ideal_velocity(t),   S(t) = \int_0^t y(u) du.
//
// In the bridge frame the ideal velocity wave is piecewise constant:
//   high =  1 / (position * period)        on [0, apex)
//   low  = -1 / ((1 - position) * period)  on [apex, period)
// with zero mean over [0, period). Evaluating S(t) directly in the bridge
// frame avoids any fractional-sample shift or linear interpolation, so high
// partials keep their exact continuous-time 1 / (1 + j omega tau) rolloff
// with zero grid-dependent treble cut, and tau -> 0 converges continuously to
// the exact unslipped triangle.
class ReleasedTriangle
{
public:
    ReleasedTriangle(double period, double position, double tau) noexcept
        : period_(std::max(period, 1.0))
        , position_(std::clamp(position, 0.01, 0.95))
        , tau_(std::max(tau, 0.0))
        , apex_(position_ * period_)
        , high_(1.0 / apex_)
        , low_(-1.0 / (period_ - apex_))
    {
        if (tau_ > 0.0)
        {
            const double negExpm1Period = -protocodus::dsp::math::Expm1(-period_ / tau_);
            const double negExpm1Tail = -protocodus::dsp::math::Expm1(-(period_ - apex_) / tau_);
            y0_ = negExpm1Period > 0.0
                ? high_ + (low_ - high_) * negExpm1Tail / negExpm1Period
                : 0.0;
            ya_ = high_ + (y0_ - high_) * protocodus::dsp::math::Exp(-apex_ / tau_);
            sa_ = 1.0 + (y0_ - high_) * tau_ * (-protocodus::dsp::math::Expm1(-apex_ / tau_));
        }
        else
        {
            y0_ = low_;
            ya_ = high_;
            sa_ = 1.0;
        }
    }

    [[nodiscard]] double initialVelocity() const noexcept { return y0_; }
    [[nodiscard]] double apexVelocity() const noexcept { return ya_; }

    // Evaluate S(t) for t in [0, period].
    [[nodiscard]] double atTime(double t) const noexcept
    {
        if (tau_ <= 0.0)
        {
            if (t <= apex_)
                return t * high_;
            return 1.0 + (t - apex_) * low_;
        }
        if (t <= apex_)
            return high_ * t + (y0_ - high_) * tau_ * (-protocodus::dsp::math::Expm1(-t / tau_));
        const double dt = t - apex_;
        return sa_ + low_ * dt + (ya_ - low_) * tau_ * (-protocodus::dsp::math::Expm1(-dt / tau_));
    }

    // Evaluate S at arbitrary normalized phase (wrapped to [0, 1)).
    [[nodiscard]] double atPhase(double phase) const noexcept
    {
        const double wrapped = phase - protocodus::dsp::math::Floor(phase);
        return atTime(wrapped * period_);
    }

private:
    double period_ { 1.0 };
    double position_ { 0.5 };
    double tau_ { 0.0 };
    double apex_ { 0.5 };
    double high_ { 2.0 };
    double low_ { -2.0 };
    double y0_ { 0.0 };
    double ya_ { 0.0 };
    double sa_ { 1.0 };
};
} // namespace acustra::detail
