// The parameter matrix's phrase (Tests/ParameterMatrix.h, Play) and the
// silence it may ask for after release, shared by the plug-in matrix
// (ParameterMatrixTests.cpp) and the JUCE-free proof of what that silence
// measures (MatrixReleaseTests.cpp).
#pragma once

#include <cmath>

namespace acustra::matrixrelease
{
// The matrix plays a C major triad and asks for silence two seconds after its
// release. On Acustra the strings the chord did not play stay open on the
// bridge, ring in sympathy, and no hand damps them (README, How it works:
// Bridge, sympathetic strings and body), so that bound measures their ring
// and not the release.
// Measured at 48 kHz, block 64, 2.06 s after release (MatrixReleaseTests.cpp
// repeats it on every preset and technique), on 1.9.71:
//
//   sympathetic strings off   below -143 dBFS: the played strings are silent
//   sympathetic strings on    up to -63.7 dBFS before Output
//   note-offs lost            -48.2 dBFS or louder before Output (Jumbo Steel
//                             Pick)
//
// The matrix's shared -60 dBFS floor once sat inside the open strings' ring
// (-58.5 dBFS before Output at 1.9.35, Jumbo Steel Pick played with
// fingers): it passed through 1.9.35 only because that preset's Output trim
// was -0.9 dB; 1.9.36 re-trimmed it to -0.1 dB, the engine under fingers
// stayed byte-identical, and six Picking = 0 cases read -59.89 to -59.99
// dBFS. From 1.9.36 the floor here was -54 dBFS, 4.5 dB above the loudest
// ring and 11 dB under the quietest stuck chord (-42.9) as they were then.
// By 1.9.70 the two had fallen to -64.0 and -46.5, and 1.9.71, its string
// planes tuned alike, took the stuck chord to -48.2: its overtones no longer
// swell back in the matrix's window, where 1.9.70's did. The floor is now
// -55.9 dBFS, midway in decibels between them, 7.7 dB from each.
inline constexpr float silenceFloor = 1.6e-3f;

// Ordinary key-up keeps held-string physics through an inclusive 1/32-note
// join window (7.5/BPM seconds; Docs/research/release-join-2026-10-05.md),
// then the damping hand starts. The two-second bound starts at the first
// damped sample, observed through the output latency.
inline double releaseSeconds(double sampleRate, double bpm, int latencySamples)
{
    return 2.0 + (std::ceil(7.5 * sampleRate / bpm) + 1.0 + latencySamples) / sampleRate;
}
}
