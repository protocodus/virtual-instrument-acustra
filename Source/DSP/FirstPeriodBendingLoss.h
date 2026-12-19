#pragma once

#include "ProtocodusDSP/Filters/StringLoss.h"

#include <array>
#include <cstdint>

namespace acustra::detail
{
// The six bending sections of a pluck's first period (firstPeriodBendingLoss
// in AcustraEngine.cpp): filters::DesignBendingLoss(factor * 2^-k,
// inharmonicity, fundamental, sampleRate) for k = 6 ... 1, bit for bit
// (Acustra.FirstPeriodBendingLoss sweeps every string, fret and detune at
// the three rate layouts against the shared routine).
//
// Local fast path, a candidate to promote to dsp-shared-lib
// (ProtocodusDSP/Filters/StringLoss.h). Called one by one, the shared design
// repeats two searches the six share:
// - the highest partial under 0.3 fs, a 48-step bisection that does not read
//   the factor, is the same for all six;
// - BendingLossRate is a product with the factor, so at factor 2^-k f every
//   rate it compares is exactly 2^-k times the rate at f (a power of two
//   scales a normal double without rounding), and the search for the
//   partial whose rate is r at 2^-k f takes the same steps, and returns the
//   same partial, as the search for 2^k r at f. The twelve collocation
//   searches (20 and 160 dB/s at each factor) ask for nine distinct rates,
//   20 dB/s times 2^1 ... 2^9, at the full factor.
// So 18 bisections become 10. Everything after the searches is the shared
// routine's, step for step. Arguments outside the range where those
// products stay normal and finite go to the shared routine itself.
inline std::array<protocodus::dsp::filters::LossSectionDesign, 6> firstPeriodBendingDesigns(
    double factor, double inharmonicity, double fundamental, double sampleRate) noexcept
{
    namespace filters = protocodus::dsp::filters;
    namespace math = protocodus::dsp::math;
    std::array<filters::LossSectionDesign, 6> sections {};
    constexpr double kCollocationLimit = 0.3;
    // Inside 1e-12 ... 1e12 for every argument, every rate the searches form
    // lies between about 1e-38 and 1e136 at any factor 2^-6 f ... f, so all
    // the scaling above is exact (bounds worked from BendingLossRate with
    // partials up to 0.3 sampleRate / fundamental).
    const auto inside = [] (double value) noexcept
    { return value >= 1.0e-12 && value <= 1.0e12; };
    if (!inside(factor) || !inside(inharmonicity) || !inside(fundamental)
        || !inside(sampleRate)
        || !(kCollocationLimit * sampleRate / fundamental > 1.0))
    {
        double part = 1.0 / 64.0;
        for (auto& section : sections)
        {
            section = filters::DesignBendingLoss(factor * part, inharmonicity,
                                                 fundamental, sampleRate);
            part *= 2.0;
        }
        return sections;
    }

    double below = 1.0;
    double above = kCollocationLimit * sampleRate / fundamental;
    for (int iteration = 0; iteration < 48; ++iteration)
    {
        const double middle = 0.5 * (below + above);
        if (filters::StretchedPartial(middle, inharmonicity) * fundamental
            < kCollocationLimit * sampleRate)
            below = middle;
        else
            above = middle;
    }
    const double highest = below;

    // The shared routine's partialAt at the full factor, by the bits of the
    // rate asked for.
    std::array<std::uint64_t, 12> askedBits {};
    std::array<double, 12> found {};
    int askedCount = 0;
    const auto partialAt = [&] (double rate) noexcept {
        const auto bits = math::BitsOf(rate);
        for (int index = 0; index < askedCount; ++index)
            if (askedBits[static_cast<std::size_t>(index)] == bits)
                return found[static_cast<std::size_t>(index)];
        double partial = highest;
        if (!(filters::BendingLossRate(highest, inharmonicity, factor, fundamental) <= rate))
        {
            double lower = 1.0;
            double upper = highest;
            for (int iteration = 0; iteration < 48; ++iteration)
            {
                const double middle = 0.5 * (lower + upper);
                if (filters::BendingLossRate(middle, inharmonicity, factor, fundamental) < rate)
                    lower = middle;
                else
                    upper = middle;
            }
            partial = 0.5 * (lower + upper);
        }
        askedBits[static_cast<std::size_t>(askedCount)] = bits;
        found[static_cast<std::size_t>(askedCount)] = partial;
        ++askedCount;
        return partial;
    };

    constexpr double kDecibelsPerNeper = 8.685889638065035;
    double part = 1.0 / 64.0;
    double scale = 64.0;
    for (auto& section : sections)
    {
        const double knotFactor = factor * part;
        const double upperPartial = partialAt(160.0 / kDecibelsPerNeper * scale);
        const double lowerPartial = math::Min(partialAt(20.0 / kDecibelsPerNeper * scale),
                                              0.5 * upperPartial);
        part *= 2.0;
        scale *= 0.5;
        if (!(lowerPartial >= 1.0) || !(upperPartial > lowerPartial))
            continue;

        // From here on filters::DesignBendingLoss, step for step.
        double target[2] {};
        double s[2] {};
        const double partials[2] { lowerPartial, upperPartial };
        for (int index = 0; index < 2; ++index)
        {
            const double loss = filters::BendingLossRate(partials[index], inharmonicity,
                                                         knotFactor, fundamental)
                              / fundamental;
            target[index] = math::Expm1(2.0 * loss);
            const double halfOmega = math::kPi * fundamental
                                   * filters::StretchedPartial(partials[index], inharmonicity)
                                   / sampleRate;
            const double sinHalf = math::Sin(halfOmega);
            s[index] = sinHalf * sinHalf;
        }

        const double determinant = 64.0 * s[0] * s[1] * (s[1] - s[0]);
        if (!(math::Abs(determinant) > 1.0e-300))
            continue;
        double p = 16.0 * (target[0] * s[1] * s[1] - target[1] * s[0] * s[0]) / determinant;
        double q = 4.0 * (s[0] * target[1] - s[1] * target[0]) / determinant;
        if (q < 0.0)
        {
            q = 0.0;
            p = target[1] / (4.0 * s[1]);
        }
        else if (p < 0.0)
        {
            p = 0.0;
            q = target[1] / (16.0 * s[1] * s[1]);
        }
        if (!(p > 0.0 || q > 0.0) || !math::IsFinite(p) || !math::IsFinite(q))
            continue;

        filters::LossSectionDesign design;
        if (q > 0.0)
        {
            const double disc = p * p - 4.0 * q;
            if (disc >= 0.0)
            {
                const double sqrtDisc = math::Sqrt(disc);
                const auto first = filters::detail::InsideUnitCircleRoot(
                    (-p + sqrtDisc) / (2.0 * q), 0.0);
                const auto second = filters::detail::InsideUnitCircleRoot(
                    (-p - sqrtDisc) / (2.0 * q), 0.0);
                design.a1 = -(first.re + second.re);
                design.a2 = first.re * second.re - first.im * second.im;
            }
            else
            {
                const double sqrtNeg = math::Sqrt(-disc);
                const auto first = filters::detail::InsideUnitCircleRoot(
                    -p / (2.0 * q), sqrtNeg / (2.0 * q));
                design.a1 = -2.0 * first.re;
                design.a2 = first.re * first.re + first.im * first.im;
            }
        }
        else
        {
            const auto root = filters::detail::InsideUnitCircleRoot(-1.0 / p, 0.0);
            design.a1 = -root.re;
            design.a2 = 0.0;
        }

        design.gain = 1.0 + design.a1 + design.a2;
        if (!math::IsFinite(design.gain) || !(design.gain > 0.0)
            || !(math::Abs(design.a2) < 1.0)
            || !(math::Abs(design.a1) < 1.0 + design.a2))
            continue;
        section = design;
    }
    return sections;
}
} // namespace acustra::detail
