#pragma once

// Reciprocal orthogonal 2x2 polarization basis rotation at the crowned
// pin-bridge saddle.
//
// Both transverse polarizations of a string share the same characteristic
// impedance Z_0. Rotating their incident wave directions by an orthogonal
// matrix R (R^T R = I) at the saddle preserves wave power:
//   Z_0 * ((c a_n + s a_p)^2 + (-s a_n + c a_p)^2) = Z_0 * (a_n^2 + a_p^2).
// Returning bridge motion (normal heave+roll w_n = x + u_i r and parallel
// crown sway w_p = -(h/a) r) MUST transform by the transpose R^T so that the
// two-port junction remains strictly reciprocal and wave-norm balanced
// (Woodhouse, Acta Acustica 90 (2004) 945-965, Sec. 4.3 [reported]; sibling
// Aculyre PolarizationRotation.h [sibling]).
//
// Per-string effective normal tilt slope tan(phi_i) is derived directly from
// Acustra's published saddle geometry with zero magic numbers [derived]:
//   slope_i = (h / a) * sin(theta_break) * u_i
// where:
//   - h / a = 0.0081 / 0.0232 = 0.34913793 [reported]: Mores (2021) g21 saddle
//     crown height HSaT = 8.1 mm over bridge impact half-spacing a = 23.2 mm.
//   - sin(theta_break) = sin(12 deg) = 0.20791169 [reported]: rear saddle-to-pin
//     break-angle down-bearing projection (Kemp, PLoS ONE 2023).
//   - u_i = 0.5 * (i - 2.5) in [-1.25, +1.25] [reported]: normalized lateral
//     string coordinate along the saddle (Mores Method.pdf Sec. 2b).
//
// Header-only C++17, zero <cmath>, alignof <= 8.

#include "ProtocodusDSP/Math/Builtins.h"

namespace acustra::detail
{

struct PolarizationRotation
{
    double cosine { 1.0 };
    double sine { 0.0 };

    [[nodiscard]] static PolarizationRotation identity() noexcept
    {
        return { 1.0, 0.0 };
    }

    [[nodiscard]] static PolarizationRotation fromSlope(double slope) noexcept
    {
        if (!protocodus::dsp::math::IsFinite(slope) || slope == 0.0)
            return { 1.0, 0.0 };
        const double invNorm = 1.0 / protocodus::dsp::math::Sqrt(1.0 + slope * slope);
        return { invNorm, slope * invNorm };
    }

    // Forward rotation R: string polarization frame -> saddle (normal, parallel) frame.
    [[nodiscard]] double normalForce(double normal, double parallel) const noexcept
    {
        return cosine * normal + sine * parallel;
    }

    [[nodiscard]] double parallelForce(double normal, double parallel) const noexcept
    {
        return cosine * parallel - sine * normal;
    }

    // Transpose rotation R^T: saddle (normal, parallel) motion -> string polarization frame.
    [[nodiscard]] double normalMotion(double normal, double parallel) const noexcept
    {
        return cosine * normal - sine * parallel;
    }

    [[nodiscard]] double parallelMotion(double normal, double parallel) const noexcept
    {
        return sine * normal + cosine * parallel;
    }
};

static_assert(alignof(PolarizationRotation) <= 8,
              "PolarizationRotation alignment must stay <= 8 for Reason Rack");

[[nodiscard]] constexpr double saddlePolarizationSlope(
    float saddleHeightRatio,
    float breakAngleSine,
    float leverArm) noexcept
{
    return static_cast<double>(saddleHeightRatio)
         * static_cast<double>(breakAngleSine)
         * static_cast<double>(leverArm); // [derived]
}

} // namespace acustra::detail
