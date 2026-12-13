# Acustra microphone octave balance · 13 December 2026

The original microphone fit cut 500 Hz by 6 dB and boosted 1 and 1.4 kHz
by 3.28 and 6 dB. The curves overlap. A 1/96-octave sweep of the combined
fixed contour from MIDI 38 to 84 found up to 11.25 dB of extra octave
emphasis. A soft fundamental near a body's cancellation can then leave
the octave sounding like a separate ringing note.

[The original fit used the average of spaced microphones](../research/capture-observation-2026-10-10.md).
Partial cancellation in that average inflated the estimated correction
near 1 kHz. Real microphones, bodies and playing styles differ. This is
a measured balance adjustment, with listening preference still open.

The comparisons through the fretboard check isolate the microphone change
at `5489e17`. The last section measures the subsequent body and preset changes.

## Isolating the cause

On 1.9.77, Parlor Steel Fingerstyle's D♯5 on the high E string had its
octave 12.8 dB below the fundamental at the pickup, 4.6 dB below in dry
microphone pressure and 9.4 dB above through the microphone filter.
For the pressure comparison the engine test accessor disabled only
`bodyBank_.captureFilter.enabled` after preparation. In the 232 upper
register cases across four mahogany bodies with Finger, the octave was
louder in 73 microphone renders, four with that filter bypassed, and
none with the dedicated pickup. The earlier fix for beating between
string planes remains in place.

The new contour bounds the three fitted peak gains at ±2.6 dB. The
largest octave rise from the fixed contour is now 6.41 dB. The air and
mid-body dips still follow the construction. No pitch, fret, string,
shape or performance event selects a correction. The filter uses its
existing sections and runs on microphone pressure only.

## Recording comparison

The two Eastman E1D takes are the [pinned recordings](../../THIRD_PARTY_NOTICES.md)
used by `Tools/PrepareEastmanCorpus.py`. All 16 onset checks passed.
Use the 104 prepared rows and `AcustraExternalCorpusRenderer` with
`OptimizePhysicalModel.SHIPPING`, its default dry Dreadnought, and each
row's picking, MIDI and velocity. Locate the first sample in either channel
over 4% of the first 250 ms peak. From 100 ms after onset to the earlier
of 800 ms and the row's clean end, take a Hann-windowed FFT. Sum power
across channels. For each of the first two harmonics integrate within
`min(0.35 × f0, max(24 Hz, 0.035 × harmonic frequency))` of the nominal
frequency at A440. Compare 10 log10 of octave power divided by fundamental
power. The high register starts at open high E.

| Mean dB, MIDI 64–84 | Recorded | 1.9.77 | 1.9.78 |
| --- | ---: | ---: | ---: |
| Finger, 21 notes | −3.95 | −3.02 | −5.66 |
| Pick, 19 notes | −3.76 | +0.90 | −2.04 |
| Equal weight per technique | −3.85 | −1.06 | −3.85 |

To reproduce the bound, take the fitted 500, 1000 and 1400 Hz sections
from `Tools/FitCaptureVoicing.py`. Clip their gains symmetrically at a
trial limit. Use `voicing_db` to predict the change in gain at 2 × f0
minus the change at f0 for each 1.9.77 render. The mean signed difference
from the recordings, weighting the two techniques equally, crosses zero
at 2.595 dB. Round to one decimal place and rerender for the final column.
Those rows determined the fit. Finger now has less octave energy than
this guitar and Pick still has more. The lower 64 recorded rows, outside
the fit, averaged −5.74 dB against −7.56 before and −6.42 after.

The default stereo phrase in `Tools/CalibrateConstructionLoudness.py`
went from −27.172 to −26.743 LUFS before level matching. A single
−0.4291 dB microphone trim brought it to −27.162 LUFS.

## Fretboard check

Compare native arm64 Release builds of `96ae841` and 1.9.78 with
AppleClang 21, the same library pin and 48 kHz audio in 256-frame
blocks. Each note starts with a new engine. Take the Finger, Thumb
and Pick settings from factory presets 1, 2 and 3 (zero-based). Vary
only Shape and Wood for each, set Room to zero, disable fretting pitch
scatter and use string-per-channel mode. Hold each open string and
frets 1–20 at 0.72 velocity for two seconds. Use the same stereo
measurement from 100 to 800 ms after note-on with 3% harmonic width,
then again from 800 to 1600 ms. This covers 4,536 pairs of stereo notes.
Of these, 2,088 are at or above MIDI 64.

| Cases with octave at least 6 dB above fundamental | Sustain before | After | Tail before | After |
| --- | ---: | ---: | ---: | ---: |
| Parlor | 30 | 7 | 27 | 11 |
| Auditorium | 48 | 8 | 39 | 13 |
| Dreadnought | 74 | 21 | 57 | 18 |
| Jumbo | 82 | 34 | 74 | 36 |
| All shapes | 234 | 70 | 197 | 78 |

For Parlor D♯5 the high E octave went from +9.38 to +4.54 dB
and its tail from +2.73 to −2.11 dB. The B string at the same pitch
went from +7.63 to +2.79 dB and its tail from +1.53 to −3.31 dB.
`Acustra.MicrophoneBalance` independently checks both with half-second
sinusoidal projections. `Acustra.CaptureVoicing` checks the combined
octave rise between frets and the actual digital filter response.

On the 2,448 lower notes, overtones in 820–1900 Hz above 1.35 × f0
carried at least a quarter of the sustained power in 346 cases before
and 164 after. A separate mahogany Finger pass through Mono reduced
the high-register count above +6 dB from 38 to 13. All 504 dedicated
pickup renders matched byte for byte.

Some notes still have a strong natural octave. The largest measured
ratio in the stereo sweep fell from +20.74 to +17.12 dB on Jumbo.
The body still has its own resonances and cancellation. The RMS level
deviation from the mean of the available two frets each side changed
from 2.73 to 2.77 dB. The gain here is in overtone balance. The sweep
does not establish that every listener will prefer the result.

## Body damping and Jumbo Steel Pick

The second pass gives the existing player contact loss greater weight
toward the upper plate modes. The same factor reaches both the mechanical
bridge and its radiation modes. Unlike the microphone change alone, this
can also change the pickup signal. The smooth fourth-order transition at
400 Hz leaves the low air mode nearly untouched. The extra participation
approaches 1.5 times the original loss, on top of the original contact.
Twice that increase put the palm-muted Pick outside its released midrange
window. The constants describe a voicing choice rather than a measured
player. No correction depends on a particular fret or note.

With the same 48 kHz protocol, the RMS deviation of each sustained note
from its available two neighbours on each side changed as follows.

| Sweep | Before | After |
| --- | ---: | ---: |
| Mahogany Finger, all shapes, 504 notes | 2.98 dB | 2.92 dB |
| Mahogany Thumb, all shapes, 504 notes | 3.24 dB | 3.18 dB |
| Spruce Jumbo Pick, 126 notes | 1.83 dB | 1.80 dB |

Jumbo Steel Pick keeps its hand position. Touch moves from 72% to 64%
and String Age from 8% to 12%. Over its 58 notes from MIDI 64 up, the
mean share of power above 3.5 kHz fell from −10.5 to −11.3 dB in the
20–130 ms attack and from −20.8 to −22.9 dB during the sustain.
The worst sustained octave excess fell from +12.67 to +11.77 dB.
Ten tails above +6 dB became eight. This is a modest improvement.
The strongest octave on Jumbo Mahogany Finger went up by 0.59 dB.
