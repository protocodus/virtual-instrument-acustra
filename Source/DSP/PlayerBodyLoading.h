#pragma once

#include "ProtocodusDSP/Modal/StringBody.h"

namespace acustra::detail
{
// Fixed playing-posture loss, added to the already calibrated body modes.
// These two bounded frequency envelopes approximate torso/back contact and
// forearm/top contact. Their magnitudes and bands are authored, not fitted
// tissue parameters or measured mode-shape participation. Suppress the
// mainly-air band and roll off above the structural band to preserve the
// existing high-frequency drain. See Docs/research/player-contact-2026-10-20.md.
//
// Independent passive losses add as inverse Q. Existing pole frequencies
// and mechanical residues stay fixed, so each positive-real bridge mode
// retains its positive-semidefinite residue matrix. This helper runs only
// while configuring a body or building the bridge observer, never per sample.
inline float playerLoadedBodyQ(float frequency, float q, bool enabled) noexcept
{
    // Broaden the plate resonances progressively above the low body
    // modes. A common contact loss keeps bridge and radiation poles
    // paired. These are voicing parameters, not tissue measurements.
    const float ratio = frequency / 400.0f;
    const float power = ratio * ratio * ratio * ratio;
    const float participation = 1.0f + 1.5f * (power / (1.0f + power));
    return protocodus::dsp::modal::PlayerLoadedQ(frequency, q, enabled, participation);
}
} // namespace acustra::detail
