#pragma once

// Viscoelastic flesh and plectrum re-pluck contact damping on a sounding
// string loop period.
//
// When a plucking finger or plectrum lands at fraction `position` (x / L) on
// an already vibrating string and holds it for `hold` dimensionless damping
// time constants (T_hold / tau_contact) before releasing the new stroke, each
// standing-wave partial n is damped according to its spatial amplitude at x:
//   H_n = exp(-hold * (1 - cos(2 * pi * n * position)))
//       = exp(-2 * hold * sin^2(pi * n * position)).
// Partials with a node near the finger (sin(pi * n * x) ~ 0) ring through the
// new attack, while antinodal partials and sharp high-frequency kinks decay
// smoothly into the flesh pad before release.
//
// Over one round-trip period of `count` samples, multiplying partial n by
// exp(-hold * (1 - cos(2 * pi * n * x))) equals circular convolution with the
// modified-Bessel shift series:
//   K(t) = e^-hold I_0(hold) delta(t)
//        + sum_{k>=1} e^-hold I_k(hold) [delta(t - k x P) + delta(t + k x P)].
// Using convex two-tap fractional shifts and normalizing the retained positive
// Bessel weights to unity guarantees:
//   1. Exact DC / constant-offset conservation (sum_d K[d] == 1) for all
//      hold >= 0, including the continuous limit hold -> 0+.
//   2. Non-negative kernel taps (K[d] >= 0), hence strict passivity in both
//      L2 energy and cyclic slope energy for every waveform and fractional
//      contact point.
//
// Header-only C++17, zero <cmath>/<cstring>/<vector>, alignof <= 8.

#include "ProtocodusDSP/Math/Builtins.h"
#include "ProtocodusDSP/Math/FastMath.h"
#include "ProtocodusDSP/Math/Simd.h"

#include <algorithm>
#include <array>
#include <cstddef>

namespace acustra::detail
{

// Minimum finger-string preparation hold duration before release (s)
// [reported]: Chadefaux, Le Carrou, Fabre & Daudet, JASA 131 (2012) 844-855,
// Table II (measured 56-431 ms preparation contact range).
inline constexpr double kMaxFingerHoldSeconds = 0.056;

// Mean partial amplitude decay time constant of a fingertip flesh contact on
// a plucked string (s) [reported]: Laurson, Erkut, Valimaki & Kuuskankare,
// Computer Music Journal 25(3) (2001) (~10 ms flesh contact silencing tau).
inline constexpr double kFleshDampingTauSeconds = 0.010;

// Maximum effective plectrum engagement window before release on a vibrating
// string (s) [estimate]: rapid alternate-picking contact dwell (~15 ms ceiling)
// paired with kPlectrumDampingTauSeconds so full plectrum contact reaches
// hold = 0.015 / 0.007 = 2.143 (e^-a I_0(a) = 0.300 [sibling]: Aculyre /
// Acustra 0.30 mean plectrum wave retention) while approaching 0 continuously
// as inter-onset time -> 0.
inline constexpr double kMaxPlectrumHoldSeconds = 0.015;
inline constexpr double kPlectrumDampingTauSeconds = 0.007; // [sibling]

// Preparatory flesh-pad hold ceiling (30 ms [estimate], within Chadefaux et al.
// 56 ms range) and rate taper: full viscoelastic hold engages on rapid tremolo
// and repeated strokes (<= 100 ms inter-onset), tapering smoothly to a gentle
// 6% tactile seating touch by 320 ms so slow melodic arpeggios keep open HF ring
// while preserving audible re-pluck contact damping.
inline constexpr double kRapidRepeatHoldSeconds = 0.030;
inline constexpr double kRapidRepeatFullSeconds = 0.100;
inline constexpr double kRapidRepeatSlowSeconds = 0.320;
inline constexpr double kSlowPhraseResidualWeight = 0.06;

[[nodiscard]] inline double repluckViscoelasticHold(
    bool plectrum, double elapsedSeconds, float engagement) noexcept
{
    if (!protocodus::dsp::math::IsFinite(elapsedSeconds) || !(elapsedSeconds > 0.0)
        || !protocodus::dsp::math::IsFinite(engagement) || !(engagement > 0.0f))
        return 0.0;
    double rateWeight = kSlowPhraseResidualWeight;
    if (elapsedSeconds <= kRapidRepeatFullSeconds)
        rateWeight = 1.0;
    else if (elapsedSeconds < kRapidRepeatSlowSeconds)
    {
        const double t = (elapsedSeconds - kRapidRepeatFullSeconds)
            / (kRapidRepeatSlowSeconds - kRapidRepeatFullSeconds);
        const double smooth = 1.0 - t * t * (3.0 - 2.0 * t);
        rateWeight = kSlowPhraseResidualWeight
            + (1.0 - kSlowPhraseResidualWeight) * smooth;
    }
    const double clampedEngagement = std::clamp(static_cast<double>(engagement), 0.0, 1.0)
        * rateWeight;
    if (plectrum)
    {
        const double held = std::min(kMaxPlectrumHoldSeconds, elapsedSeconds);
        return (held / kPlectrumDampingTauSeconds) * clampedEngagement;
    }
    const double held = std::min(kRapidRepeatHoldSeconds, elapsedSeconds);
    return (held / kFleshDampingTauSeconds) * clampedEngagement;
}

template <std::size_t Capacity>
inline void applyFingerContactPeriod(
    const std::array<double, Capacity>& wave,
    std::array<double, Capacity>& kept,
    int count,
    double position,
    double hold) noexcept
{
    namespace math = protocodus::dsp::math;
    if (count <= 0 || static_cast<std::size_t>(count) > Capacity)
        return;

    // Continuous identity limit as hold -> 0+ (exact zero DC offset and
    // bit-exact passthrough at hold == 0).
    if (!math::IsFinite(hold) || !(hold > 1.0e-12)
        || !math::IsFinite(position) || !(position > 0.0 && position < 1.0)
        || count < 2)
    {
        for (int j = 0; j < count; ++j)
            kept[static_cast<std::size_t>(j)] = wave[static_cast<std::size_t>(j)];
        return;
    }

    // Relative modified Bessel weights I_k(hold) via Miller's backward
    // recurrence I_{k-1} = I_{k+1} + (2 k / hold) I_k. Rescaling whenever
    // `previous > 1e100` prevents IEEE-754 overflow for arbitrarily small
    // `hold > 1e-12` (`2 * 64 / 1e-12 * 1e100 = 1.28e114 << DBL_MAX`).
    constexpr int maxTerms = 64;
    std::array<double, maxTerms + 1> relativeWeight {};
    double next = 0.0;
    double current = 1.0;
    for (int k = maxTerms; k >= 1; --k)
    {
        double previous = next + (2.0 * static_cast<double>(k) / hold) * current;
        next = current;
        current = previous;
        relativeWeight[static_cast<std::size_t>(k - 1)] = current;
        if (current > 1.0e100)
        {
            constexpr double rescale = 1.0e-100;
            for (int j = k - 1; j <= maxTerms; ++j)
                relativeWeight[static_cast<std::size_t>(j)] *= rescale;
            current *= rescale;
            next *= rescale;
        }
    }

    double fullSum = relativeWeight[0];
    for (int k = 1; k <= maxTerms; ++k)
        fullSum += 2.0 * relativeWeight[static_cast<std::size_t>(k)];
    if (!(fullSum > 0.0) || !math::IsFinite(fullSum))
    {
        for (int j = 0; j < count; ++j)
            kept[static_cast<std::size_t>(j)] = wave[static_cast<std::size_t>(j)];
        return;
    }

    int activeTerms = 0;
    double retainedSum = relativeWeight[0];
    for (int k = 1; k <= maxTerms; ++k)
    {
        const double wk = relativeWeight[static_cast<std::size_t>(k)];
        if (wk < 1.0e-9 * fullSum)
            break;
        activeTerms = k;
        retainedSum += 2.0 * wk;
    }

    // Sparse sorted tap table: at most 1 + 4 * maxTerms = 257 two-tap entries,
    // avoiding an O(Capacity) scratch array and O(count) zero-clearing scan.
    constexpr std::size_t maxRawTaps = static_cast<std::size_t>(1 + 4 * maxTerms);
    std::array<int, maxRawTaps> tapOffset {};
    std::array<double, maxRawTaps> tapWeight {};
    int taps = 0;

    const auto insertTap = [&](int offset, double w) noexcept
    {
        if (!(w > 0.0))
            return;
        int pos = 0;
        while (pos < taps && tapOffset[static_cast<std::size_t>(pos)] < offset)
            ++pos;
        if (pos < taps && tapOffset[static_cast<std::size_t>(pos)] == offset)
        {
            tapWeight[static_cast<std::size_t>(pos)] += w;
            return;
        }
        for (int move = taps; move > pos; --move)
        {
            tapOffset[static_cast<std::size_t>(move)] = tapOffset[static_cast<std::size_t>(move - 1)];
            tapWeight[static_cast<std::size_t>(move)] = tapWeight[static_cast<std::size_t>(move - 1)];
        }
        tapOffset[static_cast<std::size_t>(pos)] = offset;
        tapWeight[static_cast<std::size_t>(pos)] = w;
        ++taps;
    };

    const auto addShift = [&](double offset, double w) noexcept
    {
        double wrapped = offset - static_cast<double>(count)
            * math::Floor(offset / static_cast<double>(count));
        int i0 = static_cast<int>(wrapped);
        double frac = wrapped - static_cast<double>(i0);
        if (i0 >= count)
        {
            i0 = 0;
            frac = 0.0;
        }
        else if (i0 < 0)
        {
            i0 = 0;
            frac = 0.0;
        }
        const int i1 = (i0 + 1 == count) ? 0 : (i0 + 1);
        insertTap(i0, w * (1.0 - frac));
        insertTap(i1, w * frac);
    };

    // Exact unity normalization over retained taps preserves DC identically.
    const double invSum = 1.0 / retainedSum;
    insertTap(0, relativeWeight[0] * invSum);
    const double shift = position * static_cast<double>(count);
    for (int k = 1; k <= activeTerms; ++k)
    {
        const double w = relativeWeight[static_cast<std::size_t>(k)] * invSum;
        addShift(-static_cast<double>(k) * shift, w);
        addShift(static_cast<double>(k) * shift, w);
    }

    for (int j = 0; j < count; ++j)
        kept[static_cast<std::size_t>(j)] = 0.0;

    // Batched 8-tap x 2-sample Double2 circular convolution without modulo in
    // the inner loop.
    constexpr int batch = 8;
    const double* const from = wave.data();
    double* const to = kept.data();
    for (int first = 0; first < taps; first += batch)
    {
        using math::Double2;
        int offset[batch];
        double weightOf[batch];
        Double2 weights[batch];
        for (int t = 0; t < batch; ++t)
        {
            const bool real = first + t < taps;
            offset[t] = tapOffset[static_cast<std::size_t>(real ? first + t : taps - 1)];
            weightOf[t] = real ? tapWeight[static_cast<std::size_t>(first + t)] : 0.0;
            weights[t] = Double2::Splat(weightOf[t]);
        }

        std::ptrdiff_t begin = 0;
        for (int wrapped = 0; wrapped <= batch; ++wrapped)
        {
            const std::ptrdiff_t end = wrapped == batch
                ? static_cast<std::ptrdiff_t>(count)
                : static_cast<std::ptrdiff_t>(count - offset[batch - 1 - wrapped]);
            std::ptrdiff_t stepShift[batch];
            for (int t = 0; t < batch; ++t)
                stepShift[t] = static_cast<std::ptrdiff_t>(
                    offset[t] - (t >= batch - wrapped ? count : 0));

            std::ptrdiff_t j = begin;
            for (; j + 1 < end; j += 2)
            {
                Double2 sum = Double2::Load(to + j);
#if defined(__clang__)
#pragma unroll
#endif
                for (int t = 0; t < batch; ++t)
                    sum = math::MulAdd(sum, weights[t], Double2::Load(from + (j + stepShift[t])));
                sum.Store(to + j);
            }
            if (j < end)
            {
                double sum = to[j];
#if defined(__clang__)
#pragma unroll
#endif
                for (int t = 0; t < batch; ++t)
                    sum += weightOf[t] * from[j + stepShift[t]];
                to[j] = sum;
            }
            begin = end;
        }
    }
}

// Applies viscoelastic flesh/plectrum hold damping to the active period of a
// power-of-two float delay ring (`history`), matching `RepluckCycle`'s window.
template <class History, std::size_t ScratchCapacity>
inline void conditionViscoelasticHold(
    History& history,
    int writeIndex,
    float delaySamples,
    float position,
    double hold,
    std::array<double, ScratchCapacity>& scratchWave,
    std::array<double, ScratchCapacity>& scratchKept) noexcept
{
    namespace math = protocodus::dsp::math;
    const std::size_t size = history.size();
    if (size < 8 || size > ScratchCapacity || (size & (size - 1)) != 0
        || !math::IsFinite(delaySamples) || delaySamples < 3.0f
        || delaySamples > static_cast<float>(size)
        || !math::IsFinite(hold) || !(hold > 1.0e-12)
        || !math::IsFinite(position) || !(position > 0.0f && position < 1.0f))
        return;

    const int length = std::clamp(
        static_cast<int>(math::Ceil(delaySamples)) + 1, 4, static_cast<int>(size) - 2);
    const int span = length - 1; // >= 3 intervals between At(0) and At(span)
    if (span < 2)
        return;

    const std::size_t mask = size - 1;
    const std::size_t cursor = static_cast<std::size_t>(writeIndex) - 1;
    auto* const data = history.data();

    // In Acustra's waveguide loop, `history[0..span]` holds only the pure delay
    // segment while Thiran and dispersion allpasses hold the remaining 3-13% of
    // the round-trip phase, so `At(0) != At(span)`. Decompose `At(age)` into
    // the constant-slope endpoint chord `ell(age)` plus the continuous periodic
    // residual `tilde(age)` (`tilde(0) == tilde(span) == 0`). Because `ell'` is
    // constant, `ell` is orthogonal to every periodic residual in the slope
    // inner product: filtering `tilde` circularly over `span` samples and
    // restoring `ell` preserves exact seam continuity (`kept(span) - kept(0) ==
    // At(span) - At(0)`), exact mean (zero DC offset), and strict passivity in
    // slope energy (`||kept'||_2 <= ||At'||_2`).
    const double y0 = static_cast<double>(data[cursor & mask]);
    const double ySpan = static_cast<double>(data[(cursor - static_cast<std::size_t>(span)) & mask]);
    const double chordSlope = (ySpan - y0) / static_cast<double>(span);

    for (int age = 0; age < span; ++age)
    {
        const double s = static_cast<double>(data[(cursor - static_cast<std::size_t>(age)) & mask]);
        const double chord = y0 + chordSlope * static_cast<double>(age);
        scratchWave[static_cast<std::size_t>(age)] = s - chord;
    }

    applyFingerContactPeriod(scratchWave, scratchKept, span, static_cast<double>(position), hold);

    // Anchor the periodic residual at its endpoints (`r_hat(0) = r_hat(span) = 0`)
    // by subtracting the constant `scratchKept[0]`. In the folded travelling
    // displacement ring (`y(x) = s(D - x/c) - s(x/c)`), a uniform constant offset
    // carries zero physical displacement and zero slope energy while keeping
    // `At(0) == y0` and `At(span) == ySpan` continuous with the adjacent sample
    // `At(span + 1)` already held in the loop's Thiran/dispersion filter states.
    const double r0 = scratchKept[0];
    for (int age = 0; age <= span; ++age)
    {
        const double chord = y0 + chordSlope * static_cast<double>(age);
        const double residual = scratchKept[static_cast<std::size_t>(age == span ? 0 : age)] - r0;
        data[(cursor - static_cast<std::size_t>(age)) & mask] = static_cast<float>(chord + residual);
    }
}

} // namespace acustra::detail
