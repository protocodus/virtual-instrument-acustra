# Acustra — decision log

Directions chosen by ear, recorded per the A–Z listening-test convention in
the repository's `CLAUDE.md`. A choice made by ear is recorded as made by ear,
never written up as though a measurement had settled it.
Entries for numerical optimizations state their validation separately.

## 2026-12-18 — Mechanism F counted the string's tension twice, 1.9.84

What was decided. A measured correction, not a listening choice. Mechanism F (1.9.81) modulated the saddle force with a local tension 0.125 EA (F/T_0)^2 computed from the string's slope at the saddle, added to the axial observer's whole-string tension, and projected that local tension through the break angle as well. Below the longitudinal resonances a string has one tension (Kirchhoff-Carrier), and the axial observer already sends it through the break angle (designStringAxialForce). The saddle slope h/a also stands far above the string's mean slope for a stroke near the bridge, so at 1.9.83's 60 mm Pick the coupling carried -7.3 dB of a hard E2's energy (Finger -16.2, Thumb -20.5) and the Pick ff string 3 dB more energy. Mechanism F now uses the one tension only: -59 dB at ff. The 1.9.83 Pick level cells and preset trims, which had absorbed that excess, were re-measured from 1.9.82's table against Acustra.OutputLevels (Jumbo Steel Pick -0.5 → -1.6 dB, Palm Muted Steel Pick 1.5 → 3.0 dB). PhysicalRealismUpgrade's mechanism-F bounds, set on the doubled tension, now bound the corrected term (explained beside them).

## 2026-12-18 — The Pick strikes at 1.3.3's 60 mm again, 1.9.83 (an A–B–C set sent; the owner chose C)

What was being decided. The owner heard the shipping Pick (1.9.81) as "very metallic and high-biased". Two causes were found. 1.9.81 had reset the wound strings' bending loss to the bare core wire's 0.002334375, so their 6-20 kHz rang about 15 dB over 1.3.3 for 250 ms; 1.9.82 restored 0.0175 (a measured regression, no listening needed). The second is where the free (not palm-muting) plectrum strikes: 141 mm from the saddle since 1.9.81's free-hand ratio 0.95 (the Eastman E1D comb fit), against 1.3.3's 60 mm. From 141 mm a low string's pluck-point comb takes 4-6 dB out of 1-2 kHz and adds 2-3 dB under 250 Hz (E2-E5, velocity 0.7, octave shares of the note's energy).

The letters. One picked phrase (three arpeggios from E2, A2 and G2, 48 kHz, block 64, default preset with Pick), whole-file RMS matched to A: A = main 1.9.81; B = 1.9.82 (wound loss only); C = released 1.3.3's engine (trim +7.28 dB).

The verdict. The owner chose C ("c is best"). Both picked-hand positions are each physically defensible; this is the by-ear choice between them, not a measurement. It licensed moving the free hand to the anchored hand's 60 mm (pickFreeHandDistanceRatio 0.95 → 0.40), after which the Pick's octave shares stand within 1.6 dB of 1.3.3's from 62 Hz to 15 kHz, and re-levelling the twelve Pick cells of the construction loudness table to Acustra.OutputLevels' -9 VU medians (each cell scaled by its measured median's distance from -9 VU; the near-bridge stroke had made them 2-3 dB louder). CalibrateConstructionLoudness.py --pickings pick was tried first and rejected: it levels on LUFS of its own phrase and left the cells 1-1.8 dB under -9 VU. The Jumbo Steel Pick preset's Output moves -0.5 → -1.5 dB and Palm Muted Steel Pick's 1.5 → 3.6 dB (palm muting already struck at 60 mm, so its own level did not rise). Two fixtures moved with the geometry, each explained beside it: ChorusRegression's Pick partial references, and PhysicalRealismUpgrade's mechanism-F shimmer ceiling (the stroke's tension rise doubles at 60 mm for the same release displacement). Nothing else of 1.3.3 was carried over; 1.3.3 had no axial bridge-force coupling (mechanism F), which the 1.9.83 Pick still carries.

## 2026-12-16 — The Pick lets go more sharply, 1.9.80 (an A–B–C set sent; the owner chose B)

**What was being decided.** After keeping the microphone bound (the entry
below), the owner asked for the Pick to be fixed. Two things set it apart
from the Eastman E1D's picked take (CC0), measured against the Finger take
on the 38 notes played both ways and on all 49 picked notes:

- **Its 3rd and 4th harmonics.** Pick minus Finger, the model's H3/H1 and
  H4/H1 stand 6.6 and 10.4 dB over the recording's. Traube–Smith comb fits
  of each note's plucking point (`Tools/ExtractExcitation.py`'s estimator)
  put the recorded Pick at a median 0.24, 0.24 and 0.26 of the string by
  register (MIDI 40-52, 53-63, 64-84) and the model's at 0.10, 0.08 and
  0.11: 60 mm from the saddle, released 1.3.3's place, against about
  150-165 mm. On Finger the two agree (0.21, 0.23, 0.21 against 0.20,
  0.23, 0.21).
- **Its top end.** Recording minus model per octave over the first second,
  each side normalised to its own power, mean over the 49 notes:
  -1.8, +1.0, +0.8, +3.2, +2.3 and +7.5 dB from 250 Hz to 8 kHz, 3.57 dB rms.

**The pick's place was tried and is not shipped.** At 1.1 of the Finger's
distance (`pickHandDistanceRatio`, the recorded pair's median ratio) the
model's Pick reads 0.21-0.22 and its H2-H4 come within 4 dB of the
recording, but H5-H8 fall 10.8-14.4 dB short and seven suites fail,
among them the palm-muted Pick's 0.5-1 kHz share (-21.6 dB against 1.3.3's
-10.9) and a repeated chord's level (6.1 dB jumps). With an instant release
and a share of 1.2 or 2.0 at that place, H5-H8 stay 3.6-6.5 dB short, the
per-octave error below is 3.1-3.7 dB rms against 1.9.79's 3.57, and the
corpus score is worse (5.81-5.84 against 5.74). This model cannot play that
player at their place yet, so the Pick stays at 60 mm and its 3rd and 4th
harmonics stay as they are.

**The release.** The top end follows how sharply the plectrum lets go: the
release velocity share and the edge the string slides round, chosen by ear
in Set 14 (2026-09-28) at 0.58 v^0.86 and 0.116 mm. That choice predates
1.9.36's correction of the release velocity's direction. Contact width, the
share of the stroke that goes into the top and the pick's place were swept
on the owner's Mac and do not close the gap. Rendered through
`AcustraExternalCorpusRenderer` with the shipping wound-string loss:

| Letter | Release | 250 | 500 | 1k | 2k | 4k | 8k | rms | Corpus score |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| A | 1.9.79: 0.58203125, 0.116 mm | -1.8 | +1.0 | +0.8 | +3.2 | +2.3 | +7.5 | 3.57 | 5.743 |
| B | 0.9, 0.06 mm | -1.5 | +1.1 | +0.4 | +2.1 | -0.2 | +5.1 | 2.40 | 5.637 |
| C | 1.2, instant | -1.2 | +1.3 | +0.1 | +1.3 | -2.2 | +2.9 | 1.73 | 5.606 |

C is the closest of the releases tried. B is halfway to it, a direction
between two settings and not a fit. The exponent is unchanged in all three.

**The letters.** README demos 04 Jumbo Steel Pick, 05 Palm Muted Steel Pick
and 08 Piezo Stage Steel through `RenderAcustraPresetDemos` at 48 kHz, each
letter's Pick constructions re-levelled
(`CalibrateConstructionLoudness.py --write-header --pickings pick`, whose
`--check` passes). B and C were matched to A on whole-file RMS (B +0.12,
+0.37 and +0.44 dB; C +0.28, +0.75 and +0.64 dB). Matched, B carries
1.7-2.2 dB more at 4-8 kHz and 0.2-0.7 dB less bass than A, and C 3.1-3.8 dB
more and 0.4-1.5 dB less. A second set played the same letters on a
16-second phrase of single notes, a picked line and strums, with 1.9.78 as
A. Neither set was committed.

**The checks.** B fails one fixture, corrected beside it: at 141 mm the
restrained pick burst no longer lowers the mixed early 4-16 kHz band on soft
E4 (+0.019 dB), the partial cancellation the panel fixture already allows
on that contact, and its isolated burst still halves. C fails four suites:
with no edge a soft stroke is no longer released darker than a hard one,
the restrained burst's effect falls under its review bound, the palm-muted
Pick's 2-4 kHz share reads -10.62 dB against 1.3.3's -12.95 ± 1.25, and the
piezo's clipping at full drive aliases at -58.5 dB against -60. The Rack's
saved-song check holds all three (Pick G4 H3 -2.37, -2.32, -2.18 dB; C5 H3
+2.50, +2.52, +2.61 dB against 1.9.78's, ± 6).

**The owner chose B** on the decision card that followed the A/B/C page.
That licenses B's two values and nothing else; the record does not say
whether the sets were heard.

**The bound.** A sharper release raises the Pick's 0.9-1.6 kHz overtones
against the recording (+1.1 dB in A, +2.0 in B, +2.7 in C), so B does not
let the 2.6 dB microphone bound come off. Its cause, the Pick's 3rd and 4th
harmonics, is the pick's place, which the paragraph above leaves at 60 mm.

**A stale copy.** `OptimizePhysicalModel.SHIPPING`, the vector
`BenchmarkOpenCorpora` renders with by default, still held the wound
strings' bending loss from before 2026-10-10 (0.0023, not 0.0175), so its
renders were not quite the shipping engine, a small effect on the Mac's
capture refit. It now holds 1.9.80's values, and
`Acustra.CalibrationVector` compares it with the header through the
renderer's new `--shipping`.

## 2026-12-16 — The 2.6 dB microphone bound stays until the Pick is fixed, 1.9.79

The owner asked for 1.9.78's bound on the 500 Hz, 1 kHz and 1.4 kHz
microphone sections to be repaired at its cause. A full refit of the
generated table to GuitarSet, the Martin HD28 and the Eastman E1D was no
repair: it cut 79-157 Hz by 6-9.5 dB and lifted 0.8-2.5 kHz by 2-5 dB,
several sections on their bounds. `Tools/FitCaptureVoicing.py` keeps the
shelf, air and bound refinements out of what it refits but not the
construction dips (air mode, mid band), so a refit fills the dips back in.
With the default construction's dips (94 and 460 Hz) added to the refit's
target, the mids refit to the October table: over 315 Hz-3.2 kHz the
uncapped table sits 2.64 dB rms from that target, the bounded one 3.34 and a
top peak at 1.8 kHz 2.31. Against the Eastman takes (model minus recording;
the E4-C6 octave, then every overtone at 0.9-1.6 kHz) the bound leaves
Finger 2.2 and 3.1 dB dull and Pick 2.4 and 1.9 dB bright; without it Finger
is within 0.6 dB and Pick 5.4 and 5.6 dB bright. The bound hides the Pick's
excess 2nd to 4th harmonics.

The comparison played README demos 01, 02, 04 and 06, whole-file RMS
matched. A was 1.9.78. B removed the bound and kept the October table
and the plate damping, re-levelled. C was B with the top peak at 1.8 kHz and
the 500 Hz and 1 kHz sections refitted around it, re-levelled. B and C trip the 13 December
guards: the octave rise reads 11.25 and 10.56 dB against 6.5, and the Parlor D#5
octave on the high E string goes past its limits. C also moves the palm-muted
Pick's presence out of its window. The owner chose **A** on the decision card
that followed the A/B page. The bound stays until the Pick's harmonics match
the recordings. 1.9.79 keeps 1.9.78's voicing and re-levels the constructions.

## 2026-12-16 — Saved 1.3.3 songs keep 1.9.78's voicing

The Rack device's `AllPatchRenderTest` held four overtones of saved 1.3.3
songs (fingered D3 H8, G3 H5, picked G4 and C5 H3, all at 0.98–1.57 kHz)
to released 1.3.3. 1.9.78 put all four outside their window. Removing its
changes one at a time showed the 2.6 dB microphone bound costs 1.8–5.9 dB
of them and the upper plate damping 0.1–0.7 dB. The CC0 Eastman E1D takes
put the same overtones below 1.3.3's. The owner heard an A/B of those
songs through the Rack adapter: A was 1.9.78, B was 1.9.78 with both
changes removed, 1.9.77's balance. Whole-file RMS was matched. The owner
chose **A**, so the check now follows 1.9.78, and asked for the bound to be
repaired at its cause.

## 2026-12-13 — Microphone balance and Jumbo Steel Pick, 1.9.78

The owner selected **C** for main. A was 1.9.77. B bounded the three
overlapping microphone corrections. C kept B and added more player
contact damping of upper plate modes, plus a softer Touch and slightly
older strings on Jumbo Steel Pick. The 24-second stereo comparisons
used the same performance and matched whole-file RMS. The
[measurements](validation/microphone-octaves-2026-12-13.md) cover the
remaining resonances and fret-to-fret level differences.

## 2026-12-08 — Pick construction loudness recalibration after PluckRelease, 1.9.76

**What was measured.** Auditing `1.9.75` (`5ca23a8`) with
`Tools/CalibrateConstructionLoudness.py --check` showed that `1.9.75`'s
continuous analytical Pick slip release (`PluckRelease`) shifted all twelve
`Pick` cells out of the `±1.0 LU` tolerance while leaving `Finger` (`-0.08 ..
+0.55 LU`, median `+0.01 LU`) and `Thumb` (`-0.09 .. +0.55 LU`, median
`-0.02 LU`) unchanged:
- Before recalibration (`1.9.75`): `24/36` within `±1 LU` (`stereo_mic`
  `-1.17 .. +0.55 LU`, Pick `-1.17 .. -1.11 LU`, median `-1.15 LU`; `mono_mic`
  `-1.25 .. +0.57 LU`; `piezo` `-1.32 .. +0.58 LU`).
- After rewriting only the `Pick` cells via
  `Tools/CalibrateConstructionLoudness.py --write-header --pickings pick`
  with native `AcustraConstructionStrumLevels` constraints
  (`--strum-measurements`): `36/36` within `±1 LU` across all captures
  (`stereo_mic` `-0.92 .. +0.55 LU`, median `-0.04 LU`, Pick `-0.92 ..
  -0.90 LU`; `mono_mic` `-0.90 .. +0.57 LU`, median `-0.02 LU`; `piezo`
  `-0.92 .. +0.58 LU`, median `+0.08 LU`). Every Pick cell short of the
  `1 dB` pre-protection headroom target gives up the `0.9 LU` tolerance
  allows (`--check --strum-measurements` passed).
- Cross-checks on the updated table: `Tools/CalibratePiezo.py` reports hottest
  Pick strum `1.878 V` open-circuit (`Auditorium`, `Touch 1.0`, within
  `0.7–2.5 V`; `1.488 V` at jack; U1A `+4.49 dB`, U1B `+4.27 dB`), Finger
  strum `0.671 V` (`Dreadnought`), and `microphones - piezo` median `-0.07 LU`
  (`-0.84` to `+1.05 LU`, `100%` within `2 LU`, loudest piezo peak
  `-6.63 dBFS`). `Tools/MeasureNoteEvenness.py` (`stereo_mic`) measures
  `2.87 dB` RMS deviation for `Finger` and `2.24 dB` for `Pick`.

**What was decided.** Decided by measurement (`Tools/CalibrateConstructionLoudness.py`).
Only the twelve `Pick` cells in `Source/DSP/ConstructionLoudnessData.h` were
updated; `Finger` and `Thumb` entries and `PiezoDesign::trim` stay unchanged,
bumped as `1.9.76`.

## 2026-12-08 — Continuous analytical slip release and release-join continuing-voice parity, 1.9.75 (re-scoped from the 2026-12-08 A–B–C bundle; isolated A–B set rendered, not yet chosen by ear)

**What was being decided.** First, whether to ship three physical-modeling realism
changes ported from `virtual-instrument-aculyre` on top of `1.9.74` (`ee8e3e1`):
Bessel re-pluck damping (`FingerContact`), continuous analytical one-pole slip
release (`PluckRelease`), and reciprocal orthogonal saddle polarization
rotation (`PolarizationRotation`). After re-scoping out `FingerContact` and
`PolarizationRotation`, whether to adopt the continuous analytical slip-release
formulation (`PluckRelease` + `slipContinuousPeriod`) over `1.9.74`'s discrete
one-pole `applyPlectrumSlip` / `slipPeriod`.

**Prior A–B–C bundle and why it was re-scoped.** The earlier 2026-12-08 A–B–C
set compared **A** (`efcca11`, `1.9.71`, raw RMS `-29.594031 dBFS`), **B**
(`ee8e3e1`, `1.9.74`, raw RMS `-29.593838 dBFS`), and **C** (`B` + all three
mechanisms bundled on `Jumbo Steel Pick`, raw RMS `-30.368610 dBFS`, level-matched
`B - C` null `-38.665 dBFS` / `-9.071 dB` re `B`). Although the owner chose **C**
by ear on that Pick audition, review against `CLAUDE.md` blocked `FingerContact`
and `PolarizationRotation`:
1. `PolarizationRotation` relied on an unsourced `0.0018 * saddleLeverArm`
   fanning slope inherited from `AculyreEngine` rather than a guitar saddle
   measurement.
2. `FingerContact` caused an un-auditioned `Finger` 12 Hz tremolo step
   increase (`Acustra.RepeatedPluckRealism` 48 kHz isolated peak ratio `1.42`
   to `4.36`, onset step `0.017–0.030` to `0.027–0.047`) and a non-vanishing
   `allpassY1` DC re-anchoring offset as `hold -> 0`.
3. The owner's choice of bundle **C** did not isolate `PluckRelease` on its own.

Both `FingerContact` and `PolarizationRotation` were withheld (`1.9.74`'s
`conditionRepluckContact` and bridge/saddle polarization remain unchanged).

**Isolated A–B set for `1.9.75`.** Rendered on `Jumbo Steel Pick`
(`Docs/audio/midi/04-jumbo-steel-pick.mid`, 48 kHz stereo, 24-bit PCM, 11.1 s
through `acustra::Performer`), level-matched on whole-file stereo RMS to **A**.
Not blind; kept outside the repository with its `key.md` (not committed).
- **A** (`ee8e3e1`, `1.9.74`, shipping engine): raw RMS `-24.171812 dBFS`,
  peak `-4.598835 dBFS`, trim `0.000000 dB`.
- **B** (`1.9.75` re-scoped candidate: `PluckRelease` + `slipContinuousPeriod`
  + `startNote` continuing `1/32` release-join fix): raw RMS `-24.360799 dBFS`,
  peak `-4.819866 dBFS`, trim `+0.188987 dB` (`-4.630879 dBFS` matched peak).
  Level-matched `A - B` null difference `-42.572 dBFS` RMS (`-18.401 dB` re **A**),
  peak `-21.569 dBFS`. Across all eight 48 kHz preset demos, Pick presets
  (`04`, `05`, `08`) differ from `1.9.74` by `-42.53` to `-50.39 dBFS` RMS
  (`-20.30` to `-30.02 dBFS` peak), and the remaining presets by `-100.99` to
  `-126.68 dBFS` RMS (`-77.42` to `-100.63 dBFS` peak) from the continuing
  release-join parity fix.

**What `1.9.75` changes (zero arbitrary constants).**
1. `PluckRelease` (`Source/DSP/PluckRelease.h`) + `slipContinuousPeriod`:
   exact analytical bridge-frame continuous one-pole ODE solution
   (`ReleasedTriangle`) for Pick release triangles (`<= 0.0028 dB` high-partial
   error up to Nyquist/2 across fractional positions and periods, zero
   interpolation treble cut, `<= 0.045 dB` spread across 44.1–192 kHz) and
   the matching continuous piecewise-linear periodic one-pole operator
   (`slipContinuousPeriod`) for Gaussian aperture and `applyPickBendingCompliance`
   increments (`5.1e-8` transfer error, preserving the pinned stiff-string law
   $1/(1 + B n^2)$ within `2.0e-6` — `1.04e-7` observed in `Acustra.Engine`).
2. `AcustraEngine::startNote` continuing-voice fix: deferring
   `attackPitchCents = 0`, `noteDetuneCents = 0`, and `configureVoice` to
   `firePluck` on continuing 1/32 release-join attacks (including scheduled/strummed
   joins with `delaySamples > 0`) so they match held-key re-plucks bit-for-bit
   (`Acustra.ReleaseJoin`).

**The outcome.** The isolated **A–B** set was rendered for the owner's audition,
and the owner has not listened to this isolated set yet (no listening verdict
is claimed). Under the project's standing rule that candidates over the
baseline are taken unless the owner says otherwise (and backed by
`PluckRelease`'s analytical grid-invariance and stiff-string measurements),
**B** is built as `1.9.75`. If the owner prefers **A**, discrete slip can
return in a later version, never by moving this one back.

## 2026-12-01 — the string's planes part only at the bridge again, 1.9.71 (the fault measured; an A–B set sent; not yet chosen by ear)

**What was asked.** After 1.9.66 and 1.9.70 held the measured body's
rocking and pushing to the anechoic flamencas', the owner still heard
"metallic ringing overtones" on Jumbo Steel Pick (2026-12-01) and had asked
for the cause rather than a cut.

**What was measured.** Single notes, MIDI 55-76, velocity 91, through
`acustra::Performer` at 48 kHz in 256-sample blocks with Jumbo Steel Pick's
values, against the Eastman E1D's picked take (`BenchmarkOpenCorpora.py`'s
corpus, the rows picked with a plectrum) and released 1.3.3's engine source
(`rack-1.3.3f1-engine`) with the same values. Each partial was found in a
1 s spectrum allowing for stiffness and tracked through both channels'
power (4096-point Hann, hop 512, from the 2%-of-peak onset); its decay is
the least-squares slope from 0.1 to 1.0 s over frames 10 dB above the local
floor between partials. Median dB/s over the partials of E4-E5 (MIDI 64-76)
in each band, 14-27 partials a cell:

| | 1.0-1.6 kHz | 1.6-2.3 kHz | 2.3-3.2 kHz |
| --- | ---: | ---: | ---: |
| Eastman E1D, picked | 18.9 | 16.6 | 21.9 |
| 1.3.3 | 16.3 | 17.8 | 24.3 |
| 1.9.70 | 12.5 | 22.7 | 28.1 |
| 1.9.70 without the split | 16.2 | 17.7 | 23.0 |

A bisect over the 70 engine commits from 1.3.3 to 1.9.46 on that first
column put the change at one commit, 1.9.9 (15.7 dB/s before it, 12.2
after): the normal plane 0.75 cent under the parallel one, chosen by ear on
2026-10-30 and never derived. At many pitches the two planes' paths partly
cancel at the microphone, as 1.9.9's entry found ("it also lifts Jumbo
Steel Pick's notes from C4 up by 2-4 dB over their first seconds"). An
offset of 0.75 cent is 4.3e-4 of the frequency, a beat of 0.5-0.7 Hz at
1.1-1.6 kHz, so from that partial cancellation an overtone swells as the
planes drift into phase: it holds near its attack level for half a second,
falls into a null about 1.5 s on and comes back. In dB from the attack, at
0.5, 1.5 and 2 s:

| | E5's 1319 Hz (H2) | D5's 1175 Hz (H2) | G4's 1176 Hz (H3) |
| --- | --- | --- | --- |
| 1.9.70 | -3.5, -35.0, -28.3 | -3.4, -21.3, -27.6 | -2.4, -21.6, -29.3 |
| without the split | -6.8, -21.7, -28.4 | -7.2, -21.3, -27.3 | -6.7, -21.4, -27.9 |
| 1.3.3 | -7.6, -22.8, -29.6 | -8.6, -26.1, -31.7 | -8.2, -25.2, -33.0 |

Ruled out on the way, each by rendering with it changed: the body's
conductance at the bridge (it takes a few dB/s at 1.2 kHz, and the four
Shapes' medians are equal), inharmonicity (the fitted B of the model's
notes broadly matches the recording's), the piezo, Shape, String Age, Touch,
Pluck Position, Body, Width, the plectrum's edge radius and its release
share (the 1.0-1.6 kHz median stays between 12.3 and 13.9 dB/s), and the
string's lengthwise force (switched off, no line from 0.9 to 3.2 kHz moves
by more than 0.3 dB).

**The letters.** Not blind. A is 1.9.70 as pushed; B is 1.9.70 without the
split, both built from one copy of the source with the same flags.
Material: Jumbo Steel Pick as loaded, D4, G4, A4 and E5 picked at velocity
91 and held 2.4 s each; scene 4 of the playing-styles demo (8.5 s); its
factory demo phrase (10.7 s); and Dreadnought Steel as loaded, strummed C,
F and E (9.5 s). Whole-file RMS of both channels matched to A: B +1.98 dB
(notes), +0.10 (strum), +0.17 (demo), +0.03 (Dreadnought). The set was not
committed.

**What B does.** Each plane's loop is the stopped string's tuned length, so
the planes part only where their bridge ports do, as in 1.3.3 and up to
1.9.8. Nothing else in the engine changes: before level matching, on held
notes the 1.0-1.6 kHz band falls 3-5 dB and 1.6-3.2 kHz 2-6 dB from 0.25 to
1.25 s after each pick; in strums the difference stays within 1-2 dB while
the hand plays and is 3-5 dB at 1-1.3 kHz and 3-5 kHz once the last chord
rings out.

**What it gives up.** The split was there so that partials 2-4 swell and
fade as often as the reference bank's Shinyguitar's (9-28% of notes against
0-6% with the bridge alone, at 1.9.7). That gap returns (README, Known
gaps).

**What it does not fix.** The brightness at the attack. The Pick at
Position 18% sits 50 mm from the saddle (1.3.3's 0.40 of the Finger's
distance), so the G and B strings' strongest overtones land at 1.2-1.6 kHz
and the top strings' 1.13-1.6 kHz band carries 8 dB more of a note's first
second than the Eastman's picked take, where the player picked at 141 mm;
1.3.3 had the same. The owner chose against the Pick at 141 mm on
2026-11-25. Even there the model's E4-E5 carry 6 dB too much at
1.13-1.6 kHz and 5 dB too little at 400-566 Hz.

**What the change needed.** Five suites failed on B as first built; each
failure was read against 1.9.70 built with the same flags before anything
was changed.

- Two checks held the split itself. `Acustra.Engine`'s steady pitch read
  every note 0.73-0.75 cent flat by design and added it back; it now reads
  the nominal. `Acustra.ModalTuning` held the normal plane's loop 0.75 cent
  under the parallel one's and longer; it now holds both on the nominal
  with equal delays. Two more had made room for it. `Acustra.Engine`'s
  Finger brightening with velocity excused C5 and F#5 from its 3 dB floor
  from 1.9.9, when the split took their rise from 3.48 and 3.95 dB to 2.10
  and 0.79. The test has changed since: 1.9.70 reads 14.7 and 13.7 dB with
  the split and 1.9.71 16.3 and 14.4, so the excuse goes and the floor
  holds every note again. `Acustra.ChorusRegression` takes back open G's
  H8 (1568 Hz), retired at 1.9.9 because the split beat it at 0.68 Hz: on
  1.9.70 it swings 3.3 to 7.4 dB across the window, the Pick deepest, and
  on 1.9.71 0.08 to 0.29 dB, where its references were observed.
- Three checks failed at single points that depend on where a stroke falls
  on a slow beat, and 1.9.70 fails the same limits a step from where they
  sat. `Acustra.RepeatedPluckRealism`'s detuned tremolo (128 strokes 0.13
  of a period off a lock) read E4 2.03 stored and 1.58 radiated, late
  against early, over limits of 2 and 1.5; across 200 offsets 1.9.70
  breaks them at 11 (G2 at 0.30: 2.11 and 1.64) and 1.9.71 at 10, the
  medians the same (1.22 on G2, 1.02 on E4). The pile-up it guards against,
  the old projection's undamped near-node energy (2026-10-05), grows at
  every offset, so it now holds the locked tremolo and the median of
  nineteen offsets to the same limits and prints the worst.
  `Acustra.StrummingRealism`'s largest rise between repeated equal-velocity
  chords read 6.6 dB at 0.15 s, over its 6 dB, and under 5.5 at 0.14 and
  0.16; 1.9.70 passes at 0.30 s and rises 6.4 at 0.29. Each case's largest
  rise is now the median of its interval and 10 ms either side, under the
  same 6 dB: 5.82 dB on 1.9.71, 5.67 on 1.9.70, the 95th percentile 2.63
  and 2.71 under its 3.5. `Acustra.MatrixRelease` read a lost note-off on
  Jumbo Steel Pick at -48.2 dBFS, 5.7 dB over the matrix's -54 dBFS floor
  where it needs 6: without the split its overtones no longer swell back
  inside the window. The floor and the two readings had drifted since 1.9.36
  set it 4.5 dB over the open strings' ring and 11 dB under the stuck chord;
  by 1.9.70 they read -64.0 and -46.5. The floor is now -55.9 dBFS
  (`matrixrelease::silenceFloor`, 1.6e-3), midway between 1.9.71's -63.7
  and -48.2, 7.7 dB from each. `Acustra.ParameterMatrixProtocol` expects
  it, and the plug-in's full parameter matrix passes on it (332 cases at
  every rate and block size, 2988 runs).
- Construction loudness. Without the beat the Pick read 1.20-1.54 LU under
  the default construction on the stereo microphones and 1.05-1.51 on the
  mono, past the 0.90 the headroom rule gives it, and 0.76-0.84 LU under on
  the piezo, short of it. `Tools/CalibrateConstructionLoudness.py` rewrote
  only the Pick cells of `ConstructionLoudnessData.h`, from its own renders
  under the native strum guards: +0.30 to +0.64 dB on the stereo
  microphones, +0.15 to +0.61 on the mono and -0.06 to -0.14 on the piezo.
  `--check` passes in full: every cell within 1 LU on every capture
  (stereo -0.90..+0.55, mono -0.92..+0.57, piezo -0.90..+0.58), the Pick
  given the full 0.90 everywhere, the native strums inside their 9 dB.
- Six factory Output trims were re-pinned to keep each demo's BS.1770
  integrated loudness where 1.9.65 had it, as 1.9.70's were: Dreadnought
  +1.5 to +1.7 dB, Parlor -5.7 to -5.6, Jumbo -4.5 to -4.9, Palm Muted -3.4
  to -3.5, Open G -0.8 to -0.7, Piezo -8.1 to -7.9; Mahogany Steel Thumb
  (-5.4) and DADGAD (-6.6) stay. Every demo sits within 0.04 LU of 1.9.65
  (0.06 of 1.9.70), and every normal Main median inside its 1.3.3 window
  in `Acustra.OutputLevels` (Dreadnought 3.05 dB over 1.3.3's of 3.50,
  DADGAD 2.08 of 2.25). The Rack's factory patches take them when its pin
  advances.

**What it licenses.** Removing the split (`normalPlaneLagPeriods`) and
nothing else in the engine. The shipped engine plays the set's B again up
to a level: on the held notes, at default construction gains, the residual
is 144 dB under; on the three phrases, where the Pick cells' new gains and
the new trims move the output stage's level, 52-53 dB under.

**The outcome.** The set went to the owner with its key on 2026-12-01, and
the owner has not chosen yet. Under the project's standing rule the
candidate is taken unless the owner says otherwise, so B is built as
1.9.71; it is committed and waits for the owner's word to push. If the
owner prefers A, the split comes back in a later version, never by moving
this one back.

## 2026-11-27 — a chord change played legato takes the hand, 1.9.69 (the fault measured; an A–B set sent; no letter chosen yet)

**What is being decided.** Whether a key that is down always keeps its
string, or a chord may take the hand from the chord before it.

**How it was found, and what it was not.** Scoring a film on 1.9.68, a
fingerpicked bar came out with B2 on the low E string's 7th fret and D4 on
the D string's 12th, beside notes at the 2nd. The first reading was that a
string let go a quarter second earlier was being avoided. It was not: the
score held the previous bar's keys past the bar line, a scoring slip, so
those strings were keys still down. With every key up first, the allocator
does not do this. Over five common progressions in six keys, each chord a
left-hand root (or root and fifth) under a right-hand triad or the triad
alone, on one sample, none of the chords a tuning holds in one hand missed
with the old chord let go 30 ms, 100 ms, 250 ms or 1 s before the new one
(334 chords in Standard, 348 in Drop D, 308 in DADGAD, 348 in Open G), and
detached lines (bass lines by step on one string, scales, arpeggios, a
tune, at gaps from 30 ms to 1 s) placed at most 3 of 123 notes more than
four frets from the one before, the chromatic scale's known shift.

**The fault.** The slip is how a keyboard player changes chords legato: the
new chord's keys go down a moment before the old chord's come up. With the
old chord let go 30, 80 or 150 ms after the new one starts (a key common to
both lifted 30 ms before it is struck again), the same sweep on 1.9.68 ends
104 of 334 chords in Standard beyond one hand, 123 of 348 in Drop D, 69 of
308 in DADGAD and 106 of 348 in Open G, the same at all three overlaps,
with notes on the low strings' 12th to 17th frets: every string the hand
was on is a key still down, a key that is down keeps its string, and the
new chord is fretted on what is left. Played live in Standard, the keys
8 ms apart from the bass up, 94 to 96 of 334 end beyond one hand and 66 to
82 more end with a key that has no string at all. With the common keys held
through the change instead of struck again, 122 of 334 end beyond one hand
and 49 with a key without a string on one sample, 101 to 103 and 85 to 89
live.

**The candidate.** A chord (two or more keys on one sample, or still
forming) that has no shape one hand holds beside the keys still down is
searched again as if the last chord's keys had been let go: they neither
hold the hand nor count as taken from, the hand's position still does, and
of equal shapes the one that takes fewest of their strings wins
(`AcustraEngine::takeHandForChord`). The note on a taken string ends there.
Letting go first only the keys that are not notes of the new chord was
tried and dropped: a common tone held through is by definition not among
the keys being struck, so that test protected only octave doublings. A
chord whose first key had already been fretted alone, around the old chord
and often up the neck, is placed from where the hand was before that key.
"The last chord"
is the channel's last run of two or more keys within the 30 ms chord
window of each other. A key held on its own is not a chord being left: a
bass under its chord and a tune's note over one keep their strings. That
limit was set by the factory demos, not by ear: without it Parlor Steel
Fingerstyle's last chord took the open E from the tune's held D5, and
Mahogany Steel Thumb's B triad took the G string from its held G#3 bass,
each 0.26 to 0.29 s before the key-up, and both demos changed. With it the
eight demos render bit for bit as 1.9.68.

On the same sweep the candidate misses none of the one-sample changes in
any tuning and loses no key. Live, 9 to 10 of 334 end beyond one hand and
none loses a key; what is left is a common key struck again within the
1/32-note release join, which rejoins its old string before the rest of the
chord is known (14 of 334 do that after a 30 ms lift too, on both engines).
With the common keys held through, 44 of 334 end beyond one hand (43 to 44
live), and 78 end with a key without a string (86 to 90 live) where 1.9.68
has 49 (85 to 89): a common tone held through cannot be told from the rest
of the old chord at the attack, and it ends when the new chord needs its
string. Chords after a lift and the detached lines place every note as
1.9.68 does.

**The set.** Not blind. C, Am, F and G three ways (left-hand root and fifth
under a right-hand triad; the triad alone; an octave bass, the triad and its
top), each chord's keys 10 ms apart from the bass up, the old chord's keys up
60 ms after the new chord starts and a common key lifted 30 ms before it is
struck again, 10.1 s, on Dreadnought Steel and Jumbo Steel Pick as loaded,
`AcustraRenderEventList` at 48 kHz in 256-frame blocks.

- **A**: 1.9.68 (`--chord-change-takes-hand 0`, byte for byte a 1.9.68
  build's render). 3 of the 12 chords end beyond one hand and 6 of the 52
  keys end with no string.
- **B**: the candidate. Every chord is a one-hand shape and no key is lost;
  the old chord's notes on taken strings end 60 ms before their key-up.

Whole-file RMS matched to A; trims on B −0.37 dB (Dreadnought Steel) and
−0.53 dB (Jumbo Steel Pick). Sent to the owner on 2026-11-27. Nobody had
listened when this was written.

**The choice.** None yet. 1.9.69 carries B as its default so that the pull
request can be heard and tested as it would ship; `chordChangeTakesHand`
off is A. If the owner chooses A, the switch's default goes back and this
entry records it.

**What B would license, and what it would not.** The rule in
`takeHandForChord` and nothing else. Authored in it: that "the last chord"
is the last run of keys within the chord window, and that a lone held key
never gives way. Not covered by it: one
key that goes down while its string's key is held (one voice moving inside a
held chord still goes up the neck: E3 G3 C4 with G3 moving to A3 puts A3 on
the A string's 12th fret); a chord over a key held on its own, which can
still end beyond one hand; a common tone held through a change, which can
end early; and the live remainder above.

## 2026-11-26 — a chord played live is fingered in one hand, 1.9.68 (an A–B set sent; the owner chose B)

**What was decided.** Whether a chord played live keeps each note's single
attack or keeps a shape one hand can hold. The pass behind 1.9.67 below
([flagship audit](validation/flagship-audit-2026-11-26.md)) measured how
often a chord that one hand can hold is fingered so that none can. On one
sample, never. Played live, the keys a few milliseconds apart, the first key
is placed before the rest are known, and since 2026-10-02 a note that had
sounded kept its string, so the later keys took what was left. Over 24 chord
types on every root from E2 (683 chords with a one-hand shape, a fresh hand
each): 57% ended beyond one hand played from the bass up, 47% in random
order, 0.7% from the top down, and 183 chords lost a held key's string that
the same chord on one sample keeps. In progressions that keep the hand's
memory, 37%, 30% and 2.9%. The cause is the first key: a search over every
rule that neither looks ahead nor moves a sounded note, the first key placed
as today, still misses 50% from the bass up; one free to place the first key
anywhere misses 2% but puts E4 on the A string's 19th fret. No placement
rule closes it.

**The set.** Not blind. C, Am, F and G three ways (left-hand root and fifth
under a right-hand triad; the triad alone; an octave bass, the triad and its
top), each chord's keys 10 ms apart from the bass up, 10.1 s, on Dreadnought
Steel and Jumbo Steel Pick as loaded, `AcustraRenderEventList` at 48 kHz in
256-frame blocks.

- **A**: 1.9.67, a sounded note keeps its string
  (`--forming-chord-moves 0`).
- **B**: inside the 30 ms chord window a note that has just sounded moves to
  the string the whole shape gives it and is plucked again there, and the
  finger leaving its first string stops that string in 40 ms.

Of the 52 notes A strikes 20 into a shape wider than one hand and loses one
key; B none, and the moved notes are heard twice 10-40 ms apart. Whole-file
RMS of both channels matched to A: B −0.26 dB on Dreadnought Steel and
−0.02 dB on Jumbo Steel Pick.

**The choice.** The set and its key went to the owner on 2026-11-26 with the
statement that B is the rule Acustra had until 2026-10-02 and that its cost
is a second attack on each moved note. The owner chose **B** ("use
candidate"). The measurements describe the letters; they did not choose.

**What it licensed.** `reshapeFormingChord` moves a sounded note again
(`PerformanceRealism::formingChordMovesSounded`, on by default; off is the
rule of 2026-10-02 to 1.9.67 for comparisons), and `muteVacatedString` stops
a string a moved, sounded note leaves in 40 ms where a string left by a note
not yet struck keeps the hand's 0.32 s. The 40 ms is authored and is the
value the owner heard; the contact's own strength is still the 0.32 s
release's, exactly as in the set's files. With it every chord of both
measured sets is a one-hand shape in every key order, and no key loses its
string beyond the 58 chords that have no one-string-per-note assignment at
all. `Acustra.HandAllocator` holds it: rolled triads, 88 hand-timed strums
(none beyond one hand; 16 were, and 12 lost a key, with attacks kept) and
214 chords of twelve-key progressions played live.

**What it did not license.** Nothing outside the chord window moves: keys
more than 30 ms apart are notes, not a chord, so a held arpeggio keeps a
shape no hand reaches (D3 with F#3 on the A string's 9th fret). A sounded
note waiting for an explicit repeat keeps its string and the wave the repeat
will meet. MPE members and string-per-channel controllers keep their
strings. The second attack is the artifact the owner approved removing on
2026-10-02 and has now taken back for the hand; no measurement here says how
audible it is. Gather Chords still plans the whole shape before any attack,
at 30 ms of latency, in the plug-in.

## 2026-11-26 — a legato line keeps its string, 1.9.67 (the fault measured; an A–B set sent; not chosen by ear)

**What was decided.** The owner asked for a pass over the instrument, sound
first and playability second, and named impossible fingering. The pass
([flagship audit](validation/flagship-audit-2026-11-26.md)) found one in the
most ordinary playing there is: a line played legato on a keyboard, each key
held a moment into the next. A note never took a string whose key was down
while another string could sound it, so every overlapped note went a string
across and three to five frets up, and the next one further. A two-octave C
major scale from C3 at eighth notes, keys overlapping 20 ms, was fingered
`A3 D0 A7 D3 G0 D7 G4 B1 G7 B5 e1 B8 e5 B12 e8 B12 G14 D17 A20 e0 A17 E20 B0
E17 G0 E13 A7 D0 E8`: F4 on the A string's 20th fret, C4 on the low E's. The
same scale detached stays under the 8th fret, because a key that has come up
frees its string. The owner's direction of 2026-11-12 was a player's hand
with minimal movement; this was the opposite, and it changed the tone from
note to note.

**The rule.** Once the playing has shown a legato overlap, the next note
takes the last note's string when no free string is under the hand:

- the new note lies within four semitones of the last note struck on its
  channel, the reach of one position on one string;
- the note before that one was let go within 0.15 s of it being struck (an
  overlap, not a note left to ring);
- every free string would move or stretch the hand at least half a fret
  further than the last note's string does.

A line's first overlap has shown nothing and is placed as before. A chord
still forming (keys within 30 ms), a note not yet struck and a note two
inputs hold are left alone, and so are MPE members and string-per-channel
controllers, which never used the hand.

**Why it asks for an overlap first.** The first version took any second,
unconditionally. It changed one factory demo: DADGAD Mono Mic's melody lets
D4, E4 and F#4 ring over each other on three strings, each key held 0.8 s
into the next, and the rule cut them onto one string. A note left to ring and
a legato note look the same when they are struck; what differs is how long
the earlier key stays down. So the rule waits until the playing has shown it.
The shortest ringing overlap in the eight demo phrases is 0.188 s, and all
eight render bit for bit as 1.9.66 with the rule on. A note the rule
misreads is one the previous pair had shown would be let go within 0.15 s.

**Measured.** With the rule: the scale above is `A3 D0 D2 D3 G0 G2 B0 G5 B3
e0 B6 e3 e5 e7 e8 e7 e5 B8 B6 e0 G7 G5 B0 D7 G0 D3 A7 D0 A3`, nothing past
the 8th fret and no move over four frets. A chromatic run to E5 and back, an
A minor arpeggio over three octaves, broken thirds and a pentatonic run, all
legato, move no more than four frets between notes after their first
overlap; without the rule the arpeggio and the pentatonic run reach `B13`,
`G14`, `B15` and `G16`. Held arpeggios, a bass under a melody, seconds left
to ring and chords rolled inside the chord window keep every note
(`testNotesLeftToRingKeepTheirStrings`). Live and sequenced chords are
fingered exactly as in 1.9.66.

**The set.** Not blind. One 12.9 s phrase (C major up and down from C4, a
pentatonic run, A minor from A3; every key held 30 ms into the next) on
Dreadnought Steel and Jumbo Steel Pick as loaded, `AcustraRenderEventList`
at 48 kHz in 256-frame blocks. **A**: 1.9.66 (`--legato-lines 0`). **B**:
the rule. A puts 10 of the 35 notes past the 12th fret, up to the 20th, with
six moves of more than four frets; B none past the 12th and one such move.
Whole-file RMS of both channels matched to A: B +0.52 dB on Dreadnought
Steel, −0.02 dB on Jumbo Steel Pick. The set and its key went to the owner
with this version.

**What it licensed.** The rule ships as `PerformanceRealism::legatoLines`,
on by default; off is 1.9.66's allocator for comparisons. It was shipped on
the measurement of the hand's travel, under the owner's standing direction;
nobody chose B by ear. The half fret and the 0.15 s are authored, the first
an ordering choice like the hand's other costs, the second set between a
pianist's legato overlap and the demos' ringing ones (the references are
beside `legatoOverlapSeconds`); neither is fitted to anything.

**What it did not license.** A line's first overlap still goes across (E4 to
G4 to the B string's 8th fret, E5 to G5 to its 20th): telling it from two
notes meant to ring needs the key-up that has not happened yet. Intervals
wider than a major third are untouched. Notes held across an arpeggio keep
their strings even where no hand reaches (D3 with F#3 on the A string's 9th
fret), by the owner's direction not to block such combinations.
## 2026-11-25 — the measured body's pushing held to the anechoic flamencas' too, from 300 Hz to 3 kHz, 1.9.70 (the owner chose B)

**What was decided.** After 1.9.66 the owner asked whether other setups
carry the same fault. A scan of every Shape x Wood x Picking setup and the
eight factory presets, twelve strummed chords each, found no line standing
out the way 1176 Hz had on the Jumbo. The strongest that remain (Dreadnought
659 Hz, Auditorium Spruce 734 Hz, Parlor Mahogany 824 Hz) sit on g21's
native 728 Hz mode, whose pushing (force) radiation, Rh = (Rt + Rb)/2,
stands about 4 dB over the flamencas' at the bass and upper-bout
microphones (9th of the archive's 63 guitars). Read the way 1.9.66 read the
rocking, g21's pushing is the most atypical of the 63 in the sixth octave at
500 Hz, where its 482 and 515 Hz modes lie: 13.9 dB over its own median
0.5-3 kHz level at the treble microphone and 15.8 dB at the bass, where the
other 62 guitars' median stands 4.9 and 4.7 dB over theirs (1st of 63 at
both, 3rd at the upper bout). The question was whether 1.9.66's rule belongs
on the pushing path too.

**The set.** Not blind. Every file through `acustra::Performer` at 48 kHz in
64-sample blocks, A and B built from the same source and flags but for the
rule. Dreadnought Steel as loaded (strummed C, F and E), Auditorium Spruce
Pick and Parlor Mahogany Pick at the engine's default controls (G, E7 and
Dm; A, Am and C), 9.5 s each, and Jumbo Steel Pick as loaded on scene 4 of
the playing-styles demo (8.5 s); each phrase puts string partials on the
line the scan flagged for that body. Whole-file RMS of both channels matched
to A: B +0.23 dB (Dreadnought), +0.55 (Auditorium), +0.52 (Parlor), +0.62
(Jumbo).

- **A**: 1.9.66 as pushed.
- **B**: 1.9.66 with the same rule on the pushing path: each g21 mode's
  force residues, per microphone, scaled down to the five flamencas' median
  where g21 stands over it, never raised, from 300 Hz to 3 kHz, with the
  same population, sixth octaves and reference band (each path's median
  over 0.5-3 kHz). It lowers 36 of g21's 46 modes in the band: the native
  482 and 515 Hz modes 3 to 8 dB, 728 Hz 4 dB at the bass and upper-bout
  microphones, up to 4 dB at 1.0-1.6 kHz there and up to 3.3 dB at
  2.0-2.3 kHz at the treble.

Each region's power against the file's 70 Hz-11 kHz total, B less A, before
trimming:

| | Dreadnought | Auditorium | Parlor | Jumbo |
| --- | ---: | ---: | ---: | ---: |
| the flagged line (659, 734, 824, 1319 Hz) | -1.0 | -0.5 | -0.5 | +0.1 |
| most-cut sixth octave | 500 Hz -3.6 | 500 Hz -3.4 | 561 Hz -3.9 | 445 Hz -5.4 |
| next | 445 Hz -3.0 | 1.12 kHz -2.0 | 1.26 kHz -2.8 | 397 Hz -3.0 |
| above 3.2 kHz (mean) | +0.3 | +0.6 | +0.5 | +0.7 |

Over the whole scan B moves the 659, 734 and 824 Hz lines by only -0.4 to
-1.4 dB, the Jumbo's 1176 and 1319 Hz lines by 0.3 dB at most and the median
strongest line by -0.4 dB: a steel pluck drives the body mostly through the
rocking, so the pushing path carries a small share of those lines. What B
changes is the lower mids, one sixth octave per Shape 3 to 7 dB where the
morph puts the 482 and 515 Hz modes (about 400-445 Hz on the Jumbo, 445-500
on the Dreadnought, 500 on the Auditorium, 560-630 on the Parlor). The Rack
device's released-1.3.3 witnesses passed under B, the Dreadnought Steel
Finger harmonics 5.50 dB (D3 H8) and 5.76 dB (G3 H5) under 1.3.3's of a 6 dB
limit (2.48 and 3.20 under A), and `Acustra.MutedPickAttack` read -19.72 dB
against 1.3.3's -18.98 (A -20.01).

**The choice.** The owner chose **B** on 2026-11-25 ("ok lets go with b
then", and "Ship B as 1.9.67" on the decision card), after the set was sent
with its key, and confirmed it on 2026-12-01 ("ok lets go b"). By then
1.9.67 to 1.9.69 had reached main from other work, so B ships as 1.9.70 on
top of them. The measurements describe the letters; they did not choose.

**What it licensed.** The generator, renamed `Tools/GenerateTypicalRadiation.py`,
writes both paths' factors by the one rule to
`Source/DSP/TypicalRadiationData.h` (formerly `RockingRadiationData.h`); the
rocking rows are 1.9.66's, unchanged. The engine multiplies g21's force
residues by the pushing factors at the treble, bass and upper-bout
microphones as it multiplies the moment residues by the rocking ones. Poles,
the bridge, the joint-pole body's kept modes and g21's modes outside
300 Hz-3 kHz are as in 1.9.66; the statistical continuation above 10 kHz
follows the bank's top octave, which the rule reaches only through the
tails of modes under 3 kHz. The pushing table is the one B was rendered
with, and the shipped engine plays the set's B again up to a level: the
residual is 146 dB under at the two constructions played at default Output,
and 39-46 dB under on Dreadnought Steel and Jumbo Steel Pick, where the new
trims move the output stage's level and the new loudness table the
Dreadnought's 20% piezo blend. The rule takes no invented number; its
levels, population, band and sixth octaves are 1.9.66's.

**What the change needed.**

- `PerformanceRealism::typicalRocking` is now `typicalRadiation` and switches
  both paths off together. `Acustra.CaptureObserverBlend` compares its frozen
  pre-rule mixture with it off, and `testRadiationRuleScope` (formerly
  `testRockingRuleScope`) holds that the rule moves no pole at any
  construction and reaches both paths: 828 force and 612 moment
  observations of g21's modes change. `Acustra.GenerateTypicalRadiation`
  runs the generator's self-test.
- The mid-band capture dip (`AcustraEngine::locateMidBand`) is placed by the
  deepest antiresonance between 450 and 800 Hz and the strong mode within a
  fourth below it. B changes which antiresonance is deepest: on every
  construction the hole moves from the one between g21's 589 and 655 Hz
  modes to the one between its 515 and 589 Hz modes (on the Dreadnought
  Spruce from 563 to 509 Hz), and the dip stays on the same 515 Hz mode as
  the Shape places it, 459.9 Hz on the Dreadnought Spruce as before. On the
  Jumbo Mahogany, the lowest-scaled construction, that hole falls at 447 Hz,
  under the band, and the walk, which took the band's lowest point and gave
  up when that point was the band's falling edge, gave the construction no
  dip; `Acustra.Capture` failed on it. The walk now takes the deepest
  antiresonance inside the band, as its definition says, and places the
  Jumbo Mahogany's dip on 403.8 Hz, where 1.9.66 had it; the other eleven
  constructions' pairs are unchanged by the fix, the four the set played
  among them. The test's independent walk reads the same definition.
- `Acustra.CaptureVoicing`'s C#5 fixture still exposes the former modal
  weighting's error: 4.4 dB over the reference under the rule on both paths
  (4.0 as measured, 9.8 under the rocking rule alone) against the contour's
  5.4 dB cut. The figures are beside the fixture.
- Construction loudness: B leaves the default cell, Dreadnought Spruce
  Finger on the stereo microphones, 0.31 LU quieter (-26.80 to -27.11
  LUFS), and with the table as it was, 8 of 108 cells and captures fell
  past the calibration's 1 LU (stereo -1.09..+0.94, mono -1.24..+0.97,
  piezo -0.16..+1.05 LU). `Tools/CalibrateConstructionLoudness.py`
  rewrote `ConstructionLoudnessData.h` from its own renders under the five
  native tuning guards (`--strum-measurements`), and `--check` now passes
  in full: every cell within 1 LU on every capture, the native strums
  inside their 9 dB, and every Pick cell short of 1 dB of headroom given the
  level the tolerance allows, the Pick headroom rule left open since
  1.9.65. At the same controls a construction plays 0.06-0.63 LU
  quieter with Finger or Thumb and 0.30-1.33 LU with the Pick than in
  1.9.66 to 1.9.69, on any capture.
- All eight factory Output trims were re-pinned to keep each demo's
  BS.1770 integrated loudness where 1.9.65 had it: Dreadnought +1.3 to
  +1.5 dB, Parlor -6.3 to -5.7, Mahogany Steel Thumb -5.5 to -5.4, Jumbo
  -5.5 to -4.5, Palm Muted -4.2 to -3.4, DADGAD -7.2 to -6.6, Open G -1.4 to
  -0.8, Piezo -9.0 to -8.1. Every demo sits within 0.05 LU of 1.9.65, and
  every normal Main median inside its 1.3.3 window in `Acustra.OutputLevels`
  (Dreadnought 2.85 dB over 1.3.3's of 3.50, DADGAD 2.05 of 2.25). The
  Rack's factory patches take them when its pin advances.

**What it did not license.** Outside 300 Hz-3 kHz both paths are as
measured. No steel-string body was measured; the rule makes g21 typical of
five flamencas, not of a jumbo. The mid-band dip is an authored refinement
aimed at the same 515 Hz mode this rule lowers, and it stays as it was: the
owner heard B with it, and whether it still earns its cut under the rule is
a question of its own. Nor does B remove what the owner still hears on
Jumbo Steel Pick as metallic ringing overtones (2026-12-01); that stays
open.

## 2026-11-25 — the measured body's rocking held to the anechoic flamencas' from 300 Hz to 3 kHz, 1.9.66 (the owner chose B, then C: B up to 3 kHz)

**What was decided.** The owner heard overtones pile up around 1.2 kHz on
Jumbo Steel Pick, most on the strummed G, Cadd9 and C of the playing-styles
demo's fourth scene (about 0:23 and 0:25), and asked for the cause rather than
a cut. Two lines carry it: 1176 Hz, the partial G, C and Cadd9 share across
four strings (1175-1177 Hz), which alone holds 11% of that strum's power, and
1319 Hz, the E and A strings' shared partial. Two mechanisms feed them.

- **The measured body rocks unusually hard at 1.3-1.5 kHz.** Steel's body is
  Mores' g21. About 70% of a steel pluck lies parallel to the top, so the
  bridge rocks, and the body radiates that through its moment residues
  (Rm = (Rt - Rb)/2). g21 has a rocking group at 1320.6, 1371.0 and
  1441.2 Hz: at the upper-bout microphone its rocking path stands 10.7 dB
  over its own median 0.5-3 kHz sixth-octave level in the 1414 Hz sixth
  octave, where the archive's other 62 guitars' median stands 2.0 dB over
  theirs (2nd of 63; the set's key, referred to the power mean over
  0.5-3 kHz, gave +7.6 against +0.7 and the same rank). The Jumbo's Shape
  morph (x0.82) puts the group on 1176 Hz.
- **The Pick plucks at 60 mm**, 1.3.3's 0.40 of the Finger's distance,
  restored on 2026-11-17, where the recorded player picked at 141 mm.

**The first set.** Jumbo Steel Pick as loaded, through `acustra::Performer`
at 48 kHz in 64-sample blocks: scene 4 of the playing-styles demo (8.5 s) and
the factory demo phrase (10 s). Whole-file RMS of both channels matched to A:
B +0.70 and +0.71 dB, C +3.71 and +4.31, D +4.06 and +4.65 (strum, demo).

- **A**: 1.9.65 as shipped.
- **B**: each g21 mode's moment residues scaled, per microphone, down to the
  median of the anechoic flamencas the plate-Q rule reads (g37, g38, g39,
  g42, g43), never raised, from 300 Hz to 10 kHz.
- **C**: the Pick at 141 mm, 0.95 of the Finger's distance, as 1.9.42
  measured on the Eastman E1D.
- **D**: B and C together.

Each region's power against the file's 70 Hz-11 kHz total, change from A,
on the same renders before trimming:

| | B | C | D |
| --- | ---: | ---: | ---: |
| 1170-1190 Hz, strum | -4.8 | -2.3 | -8.7 |
| 1170-1190 Hz, demo | -4.8 | -5.4 | -11.7 |
| 1310-1325 Hz, strum | +0.1 | -5.8 | -6.1 |
| 1.15-1.35 kHz against 250-500 Hz, strum | -2.6 | -6.6 | -10.5 |
| 1.15-1.35 kHz against 250-500 Hz, demo | -2.0 | -8.2 | -10.4 |

B moves no third octave outside 1-1.3 kHz by more than 2 dB. C and D darken
the whole picked tone, 99-400 Hz up 2-5 dB and 0.8-3 kHz down 2-7 dB
against the total, the direction the owner heard as dull on 2026-11-17.

**The first choice.** The owner chose **B** on the decision card on
2026-11-25, after the set was sent with its key. The measurements describe the
letters; they did not choose.

**What B broke.** B ran over the plate-Q rule's band, 300 Hz to 10 kHz.
Above 3 kHz, the top of the band its levels are referred to, it also took up
to 5.5 dB off g21's rocking near 3.2 kHz and at 7-10 kHz, where g21's
rocking ranks 2nd to 12th of the 63 at the treble and bass microphones (2nd
at 3175 Hz and 4th at 8 kHz on the treble side). On Palm Muted Steel Pick
that lands on the pick's attack. `Acustra.MutedPickAttack`, the 1.3.3 check
the Rack device runs on its saved patch, holds the share of the first 21 ms
at 6.8-7.3 kHz within 2 dB of released 1.3.3's -18.98 dB: 1.9.65 reads
-20.30, B -22.47, 3.49 dB under. Of the other unit suites only
`Acustra.CaptureObserverBlend` failed under B, on a frozen fixture that
predates the rule (below).

**The second set.** A, B as chosen, and C: the same rule from 300 Hz up to
3 kHz, the body above it as A's. Scene 4's strum (A and B are the first set's
files) and Palm Muted Steel Pick's factory demo phrase (11.2 s), with 1.9.65's
Output trims on every letter; whole-file RMS matched to A, strum B +0.70 and
C +0.67 dB, palm B +0.39 and C +0.39. Change from A before trimming, each
region against the file's 70 Hz-11 kHz total:

| | strum B | strum C | palm B | palm C |
| --- | ---: | ---: | ---: | ---: |
| 1170-1190 Hz | -4.9 | -5.0 | -3.9 | -3.9 |
| 1.15-1.35 kHz against 250-500 Hz | -2.6 | -3.0 | -2.5 | -2.7 |
| 2-4 kHz | +0.2 | +0.8 | +0.3 | +0.5 |
| 6-7.5 kHz | -0.4 | +1.4 | -1.4 | +0.4 |
| 8-11 kHz | +0.4 | +0.7 | +0.0 | +0.4 |

The strum's B line reads -4.9 here and -4.8 in the first table: the same
render, measured again. On the factory Jumbo demo phrase C takes the 1176 Hz
line down 5.0 dB (B 4.8). C moves no third octave outside 1-1.3 kHz by more
than 1.4 dB on the strum and 0.9 dB on the demo phrase; its rises above
3 kHz are A's own top end against a total the rule has lowered. C reads
-20.01 dB on the attack check.

**The second choice.** C went to the owner on a decision card on
2026-11-25, recommended, beside B as heard with the attack check widened to
4 dB, after the second set was sent with its key. The owner chose **C**.
The measurements describe the letters; they did not choose.

**What it licensed.** `Tools/GenerateRockingRadiation.py` writes
`Source/DSP/RockingRadiationData.h` from the archive's raw records by the
rule at its head: per sixth octave from 300 Hz to 3 kHz, the population's
median rocking level less g21's, each path referred to its own median band
over 0.5-3 kHz, interpolated in log frequency to each bank mode; a mode's
factor at a microphone is min(1, 10^(d/20)). The engine multiplies g21's
moment residues by it at the treble, bass and upper-bout microphones. Force
residues, poles, the bridge and the joint-pole body's kept modes (all under
550 Hz, where the rule would move g21's modes by under 0.5 dB) are
unchanged. The table is the one the second set's C was rendered with, and the
engine differs from that render only by `PerformanceRealism::typicalRocking`,
whose default takes the same path. The rule takes no invented number: its
levels are the archive's, its population and lower edge the plate-Q rule's,
its upper edge its own reference band's, its sixth octaves the audit tools'.
Those conventions move the 1.3-1.5 kHz group's factors by at most 1.5 dB
(the bank's 250 ms fit in place of the raw record), 1.2 dB (300 Hz-10 kHz as
the reference) and 0.8 dB (g41 included).

**What the change needed.**

- `PerformanceRealism::typicalRocking`, on by default, switches the rule off
  for offline comparisons. `Acustra.CaptureObserverBlend`'s approved
  microphone-mixture fixture predates the rule, as it predates player-body
  loading; it now compares the mixture with both off, and its new
  `testRockingRuleScope` holds that the rule reaches only moment
  observations: at all 12 constructions every pole and force observation is
  identical with the rule on and off, and 954 moment observations change.
- `Acustra.CaptureVoicing`'s check that the former modal weighting fails
  moved from B4 to C#5. B4's cancellation rested on the 589 and 655 Hz
  modes' rocking residues, and under the rule the former weighting cuts
  there too (5.2 dB under the reference). C#5 exposes it on the measured
  bank and under the rule alike, 4.0 and 9.8 dB over the reference against
  a 5.4 dB cut. The reason is beside the fixture.
- Construction loudness: `CalibrateConstructionLoudness.py --check` holds
  all 36 cells within ±1 LU on every capture (stereo Pick median -0.39 LU,
  -0.14 before; the default reference moved from -26.63 to -26.80 LUFS), so
  `ConstructionLoudnessData.h` was not re-pinned. Its Pick headroom rule
  fails on all 12 Pick cells, as it does on 1.9.65: that failure predates
  this change and stays open.
- Six factory Output trims were re-pinned to keep each demo's BS.1770
  integrated loudness where 1.9.65 had it, as 1.9.63 did. Untrimmed, the
  demos fell by 0.02-0.61 LU (Jumbo 0.61, Palm Muted 0.48, Dreadnought 0.35,
  Parlor 0.20, Open G 0.09, Mahogany 0.06, DADGAD 0.02). Main's output stage
  holds the loudest demos' peaks, so their trims move further than their
  loss: Dreadnought +0.8 to +1.3 dB, Parlor -6.5 to -6.3, Mahogany Steel
  Thumb -5.6 to -5.5, Jumbo -6.3 to -5.5, Palm Muted -4.8 to -4.2, Open G
  -1.5 to -1.4. Every demo now sits within 0.05 LU of 1.9.65, and every
  normal Main median inside its 1.3.3 window in `Acustra.OutputLevels`
  (Dreadnought 3.17 dB over 1.3.3's, of a 3.50 dB window).
  The Rack's factory patches mirror these values and take them when its pin
  advances.

**What it did not license.** Above 3 kHz g21's rocking is as measured,
though it ranks high among the 63 there: the rule's levels are referred to
0.5-3 kHz, and released 1.3.3's attack holds the palm-muted pick there. The
first set's C and D were not chosen: the Pick stays at 60 mm. No
steel-string body's rocking was measured; the rule makes g21 typical of five
flamencas, not of a jumbo. Modes under 300 Hz are as measured. The 1319 Hz
line stays within 0.5 dB of where it was. It answers to the Pick's
position: the first set's C, at 141 mm, took 5.8 dB off it and darkened the
whole tone with it.

## 2026-11-25 — String Age ages each wound string by its own measured share, 1.9.65 (chosen by ear: C)

**What was decided.** Whether String Age should age the four wound strings
alike, as it had since 2026-09-30, or each by the amount measured on a real
set. Woodhouse et al. (Acta Acustica 98 (2012), Table I) measured one Martin
80/20 bronze set new and used: the bending loss eta_B rose 12.7, 7.3, 3.7 and
3.8 times on the low E, A, D and G, and the winding-friction term eta_F 2.0,
1.5, 3.7 and 1.5 times. The plain strings' bending loss did not move.

**The letters.** One six-string E major strum on Dreadnought Steel left to
ring for 8 s, at String Age 0% and at 80%, the same events through each,
48 kHz in 256-sample blocks, whole-file RMS matched to A (trims 0.50 to
0.98 dB, listed in the set's key).

- **A**: 1.9.64. All four wound strings' loss scales alike, 0.2 times at 0%
  to 7.8 times at 100%, pivoted on 15%.
- **B**: Table I outright. Each string's bending loss and friction scale by
  its own measured used-over-new ratio between 0% and 100%, pivoted on 15%.
- **C**: A's range, shared out per string: each string takes A's factor to
  the power ln(its eta_B ratio) / mean ln(ratio), 1.417, 1.106, 0.735 and
  0.742, so the four's geometric mean is A's.

All three are bit-identical at 15%. On the strum phrase through the presets
away from 15%, B moved level by up to 0.24 dB (residual against A -18 to
-29 dB) and C by up to 0.02 dB (-27 to -39 dB).

**The choice.** The owner chose **C** by ear. It licenses the per-string
shares in `AcustraEngine.cpp` and nothing else: the range stays the one set
by ear on 2026-09-30, the plain strings age as before, and the measured rise
in the wound strings' bending stiffness with use (8 to 66%) is not modelled.
The evidence is one set in one state of wear, and identifying 0% with its
"new" and 100% with its "used" was not taken. The idea of reading String Age
from these measurements came from comparing GRM Guitar (AGPL; no code of it
is used).

## 2026-11-17 — the hand is free of the soundhole's rim, and the Pick is back at 60 mm, 1.9.63 (the fault measured; an A–B–C–D set sent; shipped on the owner's approval, no letter chosen)

**What was decided.** The owner heard 1.9.62 as dull and hollow, with an
unpleasant ringing, most of all in the low mids, and asked for the balance of
released 1.3.3. A sweep of four bodies, three woods, three techniques and
both captures (72 combinations, 18 notes and three chords each, the same
events and controls through 1.9.62 and through 1.3.3's engine source,
`rack-1.3.3f1-engine`, at 48 kHz) found three causes, each a mechanism
1.9.52 to 1.9.58 added and 1.3.3 does not have.

- **The hand was held at the soundhole's rim.** Since 1.9.52 no stroke could
  land nearer the saddle than 100-110 mm. Nothing stops a hand there: the
  strings run over the top between the saddle and the opening, and a
  plectrum is commonly played in that span. The default Pick asked for
  82 mm and was bent to 113 mm, 0.174 of an open string, which nulls the
  5th and 6th partials. On the low E, A and D strings they stood 5-18 dB
  under 1.3.3's (412-880 Hz), and picked single notes carried 2.4 dB less
  of their level in 500 Hz-1 kHz and 4.4 dB less in 1-2 kHz. Picked chords
  read +3 dB under 250 Hz, -6 dB at 1-2 kHz and, three seconds on, +4.7 dB
  in 250-500 Hz: the hollow, ringing low mids. Four corrections had been
  laid over it: a 6.5 dB bell at 1.35 kHz on the picked piezo, Palm Muted
  Steel Pick moved to Position 0% and Body 89%, and under the heel a
  steeper loss on a picked string (1.9.53) and a microphone lift at 770 Hz
  and 1.58 kHz (1.9.53, 1.9.54).
- **A chord's fingertips were widened** by 1 + v^2 (1.9.55), to shorten a
  2.5 kHz line. A Finger chord's first half second then stood 4.0, 5.0, 5.9
  and 9.0 dB under 1.3.3 in the octaves from 500 Hz to 8 kHz.
- **The 2.5-2.9 kHz line itself** is the wound strings' lengthwise mode
  pressing on the saddle (1.9.14); 1.3.3 has no such force.

**What 1.9.63 does.** The rim constraint is removed, so the hand's distance
law is 1.3.3's again, and the Pick takes 1.3.3's 0.40 of the Finger's
distance (60 mm at the default Position). A chord's fingertips keep the
single note's 0.25 mm. The piezo's bell and its -2.5 dB trim are removed.
Palm Muted Steel Pick loads 1.3.3's Position 16% and Body 82%, and the
heel's two voicings for the Pick are removed: with the hand at 1.3.3's 48 mm
and both still on, the muted Pick's first 21 ms above 5 kHz stood 4-9 dB
under 1.3.3's and its 7 kHz share 3.2 dB under, outside
`Acustra.MutedPickAttack`'s 2 dB; without them it is 1.2 dB under, and
500 Hz-1 kHz is 2.1 dB under where it had been 2.0 over. The upper partials
they were added to shorten have fallen as 1.3.3's do since 1.9.59 restored
the wound strings' bending loss (-56 dB by 85 ms against -58). The wound
strings' lengthwise loss goes from 0.030 to 0.12.

**Measured against 1.3.3** (same events, each engine's own factory values,
equal Output; mean absolute difference over six bands from 80 Hz to 8 kHz):

| Demo | 1.9.62 | 1.9.63 |
| --- | ---: | ---: |
| Dreadnought Steel | 1.90 | 1.02 |
| Parlor Steel Fingerstyle | 0.41 | 0.54 |
| Mahogany Steel Thumb | 0.30 | 0.31 |
| Jumbo Steel Pick | 2.94 | 0.56 |
| Palm Muted Steel Pick | 1.77 | 0.37 |
| DADGAD Mono Mic | 1.53 | 1.42 |
| Open G Slide-ready | 0.95 | 1.04 |
| Piezo Stage Steel | 1.65 | 0.68 |
| Mean | 1.43 | 0.74 |

Across the sweep a picked note's level now differs from 1.3.3's with a
standard deviation of 0.7 dB (2.0 in 1.9.62). The Output trims of the four
patches whose loudness moved were re-pinned: Dreadnought +1.1 to +0.8 dB and
Jumbo -5.1 to -6.3 keep each demo's integrated loudness where 1.9.62 had
fitted it to 1.3.3. Palm Muted (-8.2 to -4.8) and Piezo Stage (-8.0 to -9.0)
sit 0.8 and 0.7 LU over that, because `Acustra.OutputLevels` holds their
median note and chord to 1.3.3's as well and that median reads 1.2 and
1.4 dB under 1.3.3's at these trims: in both patches the low strings are
now louder against the rest than in 1.3.3, and one trim cannot serve both. Mahogany
Steel Thumb goes from -5.9 to -5.6: the Rack device's saved-patch check read
its held open E chord 1.06 dB under 1.3.3's, 0.06 dB outside the window.

**The lengthwise loss is a fit, not a measurement.** With the Pick back at
60 mm the Jumbo demo's 2.86 kHz line stood 16 dB over 1.3.3's at 0.030, 11 at
0.06, 7 at 0.12 and 5 at 0.25, against 4 with the force switched off. 0.12 is
the smallest of those within 3 dB of that floor. No published loss angle for
a wound guitar string's lengthwise mode was found; the value answers to the
released sound and to the owner's ear, and letter C exists so it can be
heard.

**A drift the Rack's saved-patch check found.** At 0.12 and 48 kHz the open
G string's two-mode loss fit came out passive by a hair (a static gain of
0.999771 round the ring), so the ring kept a stroke's static stretch for
1.6 s and returned it as a 4-16 Hz drift, -67 dBFS a second after a
palm-muted strum; 44.1 and 96 kHz gave none, and neither did 0.11 or 0.13.
The fit is now kept only while that static term leaks within 0.1 s, a
numerical convention written beside `redesignStringAxialForce`; the G string
at 48 kHz takes the pole-free loss it already takes at 44.1 kHz, and every
other fit at 44.1, 48 and 96 kHz is unchanged (the slowest leaks in 88 ms).

**Two verdicts of the owner's this candidate overrides, to be confirmed by
ear.** On 2026-11-16 the owner approved 1.9.54's palm-muted voicing by ear,
and in an early audition slightly preferred 1.9.50's Pick on Jumbo and Palm
Muted. Both were heard with the hand held at the soundhole's rim. This
candidate removes that voicing and puts the Pick back at 1.3.3's distance,
on measurement against 1.3.3 alone; nobody has listened to it. If the owner
prefers A on the palm-muted set, the voicing returns.

**A recorded guitar, as a check on direction only.** The owner shared the
FreshGuitar library (a Freshman steel-string, a dynamic microphone near the
soundhole and a piezo; fetched for analysis, not committed). Its low E's 3rd
to 6th partials stand 4-13 and 18-26 dB under its strongest over the first
half second. 1.9.62's Pick gave 12-15 and 27-33, 1.9.63's gives 10 and
17-19. The recording's technique and strike point are not documented, so
it supports the direction and pins nothing.

**The letters.** A is 1.9.62 (`8021674`). B is 1.9.63. C is B with the
lengthwise loss left at 0.030. D is 1.3.3's engine source with 1.3.3's
factory values, a reference and not a candidate. Material: the Jumbo Steel
Pick, Palm Muted Steel Pick, Piezo Stage Steel and Dreadnought Steel demo
MIDI, and eight picked low-string notes with four open chords. Level matched
on whole-file RMS to A (trims in the set's `levels.json`). The set was not
committed. **The owner has not yet chosen**; B is built as 1.9.63 so it can
be played, and nothing is merged until they do.

**Fixtures that asserted the retired rules** were corrected with the reason
beside each: the strike's bounds in the hand-geometry, pluck-frame, Engine
and StringPitchRealism suites (now the hand's own band, and no body moving
it), the pinched pad's 1.64 ratio, ChorusRegression's fifth-partial
references, the piezo clip fixture's Position (10% to 75%, the same 105 mm),
the lengthwise mode's excitation guard, and the tests of the removed bell
and heel voicings.

**The outcome.** The set went to the owner with its key. Later on
2026-11-17 the owner replied "ok cool, lets push all to origin main and
rebuild u45 for recon testing". That approves shipping B as 1.9.63; it names
no letter and says nothing about what was heard, so nothing here is recorded
as chosen by ear, and the two overridden verdicts above stand unconfirmed.
The U45 goes to Recon for the owner to listen to it there.

**What this does not fix.** A chord's 250-500 Hz still starts 1.5-3 dB under
1.3.3 and rings 1.5-2.6 dB over it three seconds on, with every technique;
that follows the fretted-length tuning the owner took by ear on 2026-11-16.
Through the piezo a held chord's 1-8 kHz still falls 4-10 dB faster than
1.3.3's. Notes above A4 are 2-3.6 dB quieter against the low strings than in
1.3.3. The low E reads 3-10 cents flat on Parlor, Auditorium and Jumbo.
A palm-muted Pick's attack above 5 kHz is still 2-8 dB under 1.3.3's
over its first 21 ms. A full-velocity Pick strum on fresh strings at
Position 0% clips the pickup's preamp model (0.86 of the shipped drive).

## 2026-11-17 — the axial stretch takes two cells per cut-off period, 1.9.62 (chosen by ear; the owner heard no difference and took B)

**What was decided.** Whether the axial stretch sum, the largest cost of a
held note, could sample the string at two cells per period of its cut-off
(the cut-off's Nyquist rate) instead of four. The cell count is a numerical
convention; on 2026-11-09 the owner kept four by ear on 1.9.37 (entry
below), which allowed a later change to the sum to go back to the ear. The
engine had moved a long way since (the fretted-length tuning, the voicing
toward 1.3.3, the wound strings' top and attack), so it went back on 1.9.61.

**The letters.** A was the shipping engine, main 1.9.60 (`6a4826a`), which
1.9.61's exact CPU pass renders bit for bit. B was 1.9.61 with the stride
`rate / (2 cutoff)` for `rate / (4 cutoff)`, still evaluated every sample.
The material was three README demo phrases (Jumbo Steel Pick, Palm Muted
Steel Pick, Dreadnought Steel) through the demo renderer at 48 kHz, with the
same MIDI, seed, block size and controls. Level was matched on whole-file
RMS, both channels, B trimmed to A's: +0.003, -0.004 and +0.000 dB. The set
was not committed. B does not null against A: its residual sits 35.4, 27.1
and 57.1 dB below A's RMS on the three phrases, and its largest third-octave
change is +0.74 dB at 8 kHz on the palm-muted pick. It passes the whole of
`Acustra.StringAxialForce` and the Rack's released-1.3.3 level, attack and
release checks (`AllPatchRenderTest` over the host mock). Two candidates
that evaluated the stretch every other sample (-25% and -26%) failed
`Acustra.StringAxialForce` and were withdrawn before listening.

**The choice.** The owner reported no audible difference between A and B and
took B for its CPU. It was chosen by ear, not settled by a measurement. Over
two runs with the Rack's flags B takes 13% less calling-thread CPU than 1.9.61
(21-23% less than 1.9.60), and 11-13% less natively (14-15%).

**What it licenses.** Two cells per period, the convention beside
`redesignStringAxialForce`. Nothing coarser: fewer than two cells per period
samples the string below the cut-off's Nyquist rate, and every-sample
evaluation of the force stays. A later change to this sum has to null
against 1.9.62 or come back to the ear.

## 2026-11-16 — a stroke's first pass loses only the part of a round trip it has travelled, 1.9.60 (the fault measured; A–B set sent, the owner took B)

**What failed.** Nobody heard this one first. The Rack device's saved-patch
check (`AllPatchRenderTest`, "saved palm-muted pick") holds the palm-muted
Pick's attack to released 1.3.3, and 1.9.59 failed it: the 2-4 kHz share of
the attack read -15.87 dB against a limit of -14.81, and the first 7 kHz
-22.07 against -20.01. Every suite here was green. Asked how to square that
with the ringing fix, the owner chose to keep 1.9.59's damping and restore
the attack.

**What it is.** The loop charges a string's own losses (bending, the constant
section) in one place, a whole round trip's at every pass. That is exact for
a wave that has gone round. The first wave of a stroke reaches the saddle
after t/T of a round trip and was charged all of it: 13 dB at 7 kHz on a low
E, 12 of it the bending loss 1.9.59 restored. In 1.9.60, over the first
period after every pluck, the bending section runs the loss law's own design
for the part travelled (`firstPeriodBendingLoss`: six designs at 1/64 to 1/2
of the factor, glided through to the live design), and the constant section
is charged that part of what it takes. Against the law redesigned at each
fraction the glide is within 1 dB up to Nyquist at 48 and 96 kHz and never
gains; the constant share is within 0.05 dB. From the second period on the
loop is 1.9.59's, so no partial's
decay rate moves. The derivation and these figures are beside the code.

**What was tried and rejected, by measurement.** Gliding the section's
coefficients straight from none to the design charges almost nothing for
most of the period and gains up to 1.6 dB; it passed the Rack check for the
wrong reason. Charging the travelled part of what the full design takes
over-charges 2-4 kHz (-2.65 dB at 3 kHz halfway, where the law gives -1.22)
and failed the Rack's presence limit by 0.007 dB. Neither was offered as a
letter.

**The letters.** A: 1.9.59 (`899d2ac`). B: the change above, and nothing
else. Material: Jumbo Steel Pick, Palm Muted Steel Pick, Piezo Stage Steel
and Dreadnought Steel in a row, the committed demo MIDI through
`RenderAcustraPresetDemos` at 48 kHz, each preset as freshly loaded. Each
demo matched to A's RMS over that demo: B 0.00, +0.01, -0.01 and +0.01 dB.
Over a whole demo B is 0.1 to 0.5 dB above A from 4 kHz up. One picked open
note per string, first 20 ms, share of the note's energy in 2-4, 4-8 and
8-16 kHz (dB), against the 1.3.3 source (`d01b477`) built beside it:

| Note | 1.3.3 | A | B |
| --- | --- | --- | --- |
| Low E | -11.7, -12.8, -10.0 | -12.0, -16.4, -15.7 | -10.6, -12.5, -15.4 |
| A | -13.1, -12.7, -13.9 | -11.2, -13.5, -17.5 | -11.1, -11.6, -15.5 |
| D | -12.0, -13.7, -16.0 | -14.1, -14.1, -19.4 | -14.0, -13.2, -16.7 |
| G | -14.0, -15.5, -17.8 | -18.8, -17.4, -20.0 | -19.0, -17.2, -19.2 |
| B (plain) | -8.1, -10.0, -12.0 | -14.1, -12.1, -11.1 | -14.1, -12.1, -11.1 |

Fingered single notes move under 0.6 dB. The ring stays cured: a picked low
E's 4-8 kHz band 0.1 s and 0.5 s after the stroke reads -49.4 and -83.3 on
1.3.3, -56.2 and -85.9 on A, -54.5 and -81.9 on B.

**How it was decided.** The fault and its size are measured, and the law the
first pass now follows is the one the string already obeys from the second
pass on. Whether the result is the better guitar was decided by ear: the set
went to the owner with its `key.md` unread by design, and the owner chose B
on 2026-11-16.

**A choice inside it.** A re-pluck's retained wave shares the line and the
sections with the new stroke, so it too is spared up to a round trip of the
string's own loss, once. The alternative makes every repeated stroke duller
than the first. On a repeated G2 the first 20 ms of B are 2-6 dB above A in
2-8 kHz; in 2-4 kHz within 1 dB of 1.3.3, in 4-8 kHz a fingered repeat 2-4
dB above 1.3.3 and a picked one 1-2 dB below.

**What the change needed.** `Acustra.MutedPickAttack` is the Rack's check at
engine level, with references measured from the 1.3.3 source by the same
file, so an engine change meets it before the Rack pin moves. B reads mids
-12.56, presence -13.72, first 7 kHz -20.10 and decay -57.11 dB there, and
passes the Rack's own check through its host mock with presence -14.77 dB
against the limit of -14.81: a margin of 0.04 dB. One fixture moved:
`RepeatedPluckRealism`'s Age-step limit is held against the steady string's
sharpest step instead of its peak, because the first pass is now 0.37 of the
peak where it was 0.077 and a step of Age changes it in proportion. The
number is the same limit on 1.9.59 (3.5e-3 of the sharpest step, which was
2.7e-4 of the peak); 1.9.59 reads 1.5e-3 and 1.9.60 reads 1.1e-3. The reason
is beside it.

**Still open** from the voicing line's last audition: 1.3.3's strum accents
and the 1.49 kHz band of a B-major chord, the 6.69 kHz Jumbo Pick repeat and
the 1.85 kHz Parlor Thumb repeat.

## 2026-11-16 — the wound strings' bending loss back to released 1.3.3's, 1.9.59 (A–B–C set sent; the owner took B)

**What was heard.** On 1.9.58 the owner still heard "this unpleasant ringing
in the high freq" that the voicing line had worked on.

**What was ruled out first.** The fixed lines the voicing line treated
(2.55, 2.86 and 3.55 kHz on Dreadnought Steel, 7 kHz on Palm Muted Steel
Pick, 2.86 and 6.69 kHz on Jumbo Steel Pick) are still down in 1.9.58, within
1-2 dB of the voicing line alone. The strings' lengthwise resonance is not it
either: ten times its loss moved only 2871 Hz on Jumbo Steel Pick (-4.6 dB)
and 7840 Hz on Palm Muted Steel Pick (-5.1 dB).

**What it is.** `steelWoundBendingLoss` sets how fast a wound string's upper
partials die. Released 1.3.3 has 0.0175, chosen by ear on 2026-10-10. 1.9.47
cut it to the plain steel's 0.0023 after "a bit muddy", on a recorded
Eastman's slower decay; that was heard with 1.9.44's 0.7 mm fingertip, and
the letter was assumed, not chosen. 1.9.58's voicing brought back the
released 0.25 mm release edge and kept the low loss, so the wound strings are
bright at the stroke again and also ring long. One picked note per string at
the default controls, against the 1.3.3 source (`d01b477`) built beside it;
level of the 4-8 kHz band 0.1 s and 0.5 s after the stroke, relative to the
note's level over its first second:

| Note | 1.3.3 | A | C | B |
| --- | --- | --- | --- | --- |
| Low E | -45.9, -77.7 | -16.8, -50.2 | -24.8, -68.0 | -43.9, -79.1 |
| A | -27.7, -65.8 | -15.6, -40.9 | -20.5, -51.2 | -29.9, -68.3 |
| D | -21.1, -53.4 | -17.1, -41.6 | -19.5, -47.6 | -24.4, -59.4 |
| G | -18.8, -45.5 | -16.5, -39.9 | -17.5, -42.9 | -20.0, -50.2 |
| B (plain) | -8.6, -23.7 | -7.6, -25.1 | -7.6, -25.1 | -7.6, -25.1 |

**The letters.** A: 1.9.58 (`5121eae`), 0.0023. B: 0.0175, released 1.3.3's
value. C: 0.0064, halfway between on a ratio scale. Only that number differs.
Material: Jumbo Steel Pick, Palm Muted Steel Pick and Piezo Stage Steel, the
committed demo MIDI through `RenderAcustraPresetDemos` at 48 kHz, each preset
as freshly loaded. Each demo matched to A's RMS over that demo: B +0.09,
+0.08 and +0.28 dB; C +0.04, +0.04 and +0.13 dB. Over a whole demo B is 1.3
to 2.1 dB under A above 4 kHz on Jumbo Steel Pick and Piezo Stage Steel and
within 1 dB below that; C is about half of it.

**How it was decided.** By ear: the set went to the owner with its `key.md`
unread by design, and the owner chose B on 2026-11-16. The measurement above
says which letter is closest to 1.3.3; it did not choose. The choice licenses
0.0175 for the wound strings' bending loss, and nothing else.

**What the change needed.** The factory levels stay inside the 1.3.3 fixture
(`Tests/Fixtures/FactoryLevels133.h`) with no Output trim moved. One fixture
moved: the piezo clip-aliasing check needs a strum that clips U1B before
U1A, and with the overtones damped the default-age strum reaches U1A first
at every Pluck Position (U1B's gain rises with frequency). It now plays fresh
strings at 10% Pluck Position, where U1B has a 12% interval at both rates and
Touch values; the reason is beside it in `Tests/CaptureTests.cpp`.

**Still open** from the voicing line's last audition: 1.3.3's strum accents
and the 1.49 kHz band of a B-major chord, the 6.69 kHz Jumbo Pick repeat and
the 1.85 kHz Parlor Thumb repeat.

## 2026-11-16 — the 1.3.3-matched voicing joined to the fretted-length tuning, 1.9.58 (A–B–C set sent; the owner took B)

**What was joined.** Two lines grew from 1.9.50 (`e58c27e`) without each
other. Main took the fretted-length tuning as 1.9.51 (the entry below). The
branch `codex/acustra-technique-repluck-1.9.57` (`c9230ac`, 19 commits) kept
the 1.9 physical model and voiced it toward the released Rack 1.3.3 in seven
steps it numbered 1.9.51 to 1.9.57: the contact and velocity calibration,
playing at the soundhole, the palm-muted pick's body and presence, the
picked Piezo's presence, the wound G's lengthwise damping, the factory
Output trims fitted to each patch's 1.3.3 performance, and a returning-string
contact per picking technique. Its evidence is in `Docs/validation/`
(`legacy-song-voicing-2026-11-15.md` and the five documents dated
2026-11-16), which keep the branch's version numbers and were measured
before the join. 1.9.58 is the merge of the two.

**The owner's direction** (2026-11-16): released 1.3.3 is the sound to keep;
level and spectrum stay about the same, and realism and depth are added on
top. The voicing line is that work.

**Verdicts by ear already given on the voicing line**, as its review to the
owner states them, not re-run here: the owner approved the revised Palm Muted
Steel Pick (branch step 1.9.54); in an early Steel Pick audition the owner
slightly preferred 1.9.50 on Jumbo and Palm Muted; in the last repeated-chord audition released 1.3.3 was still
clearer than branch steps 1.9.56 and 1.9.57 and a uniform soft-contact
trial. That audition's two measured reasons stay open: 1.3.3's strum accents
(the fourth of four equal strokes 10.1 dB over the first, 2.1 dB under here)
and the 1.49 kHz band of a B-major chord (63% of the early sustain in 1.3.3,
6% here), with a 6.69 kHz Jumbo Pick repeat and a 1.85 kHz Parlor Thumb
repeat.

**What the join needed.** Five files conflicted. The Output trims and the
piezo clipping fixture are the voicing line's. `Tests/PalmMutePitchTests.cpp`
keeps the voicing line's picked-heel test and drops its check that a moved
palm leaves the pair tuned for where it rests, since nothing is tuned at
contact any more. One limit moved: `Acustra.FingerLookahead` held the finger
slide 12.04 dB under the note it leads to; it read 12.43 dB in 1.9.51 alone
and 12.16 in the voicing alone, and reads 12.036 together (the voicing lowers
G#2 0.4 dB more than the slide, and the string at its fretted length answers
the slide's noise 0.1 dB more than the note gains). It is held to 11.5 dB,
with that reason beside it. The slide's level was the owner's choice by ear
in 1.9.24 and nothing changed it. The `unit`, `audio` and `perf` tiers pass,
including the 1.3.3 factory-level fixture (`Tests/Fixtures/FactoryLevels133.h`).

**What the tuning does to the voicing, measured.** The eight factory demos
through `RenderAcustraPresetDemos`, 1.9.58 against the voicing line alone:
whole-file RMS within 0.29 dB and every octave band from 60 Hz to 16 kHz
within 0.5 dB, with one exception. On the open E chords of Palm Muted Steel
Pick the partial at 330 Hz, where the low E's 4th, the D string's 2nd and
the high E's fundamental meet, dips about 15 dB 0.4 s after the stroke and
returns, then rings 2-4 dB over; with the retune at contact it decays
smoothly. That is three strings beating slowly at their own fretted lengths.
Over the whole demo it reads -2.1 dB in the 250-500 Hz octave. Whether it is
heard as a loss of body on that chord is the question the set asks.

**The letters.** `acustra/listening-tests/2026-11-16-combined-model/` in the
project files, not committed: **A** is 1.9.51 (main, `3199593`), **B** is
1.9.58, **C** is the voicing line alone (`c9230ac`). Dreadnought Steel, Jumbo
Steel Pick and Palm Muted Steel Pick, the committed demo MIDI at 48 kHz, one
after another, 35.2 s. Each demo is matched to B's RMS over that demo (A
trimmed -1.49, -3.30 and -7.33 dB; C -0.06, +0.14 and -0.19 dB), so the
level the voicing gives back to 1.3.3 is not part of what the set tests.
`key.md` is beside the files and unread by design.

**How it was decided.** The set was sent with the 330 Hz beat named as the
one thing the tuning changes in the voicing. The owner took B on 2026-11-16,
by ear, over the voicing alone (C) and main as it stood (A), which licensed
merging 1.9.58 into main and staging the Rack device from it.

**Parked experiments read and not taken.** Seven `wip/acustra-*` snapshots
of 8-14 November: `pick-bending` and `d3-tuning-cache` are on main already
(and 1.9.51 removed the tuning cache); `carbon-models-optimization` landed
as 1.9.48, and what is left of it speeds up the per-contact tuning solve
1.9.51 removed; `allpass-conditioning` cured round-off in the first
dispersion section, which main since cured by keeping that section's state
in double precision; `d3-exact-cpu` is the Rack's four-cell axial sum, which
1.9.50 replaced with the four-lane reduction; `attack-projection` and
`d3-projection-cpu` are a pick-release projection written against 1.9.34,
with no measurement or listening record, on a release that 1.9.36 to 1.9.50
and the voicing line have since rewritten.

## 2026-11-16 — a string keeps its fretted length, 1.9.51 (the overtone error measured; A–B set sent, the owner took B)

**What was found.** `configureVoice` retuned both of a note's loops at
contact in two steps aimed at the fundamental: it took the bridge's
reflection phase delay at the fundamental out of the loop
(`bridgePhaseDelay`), then solved the coupled pole family and scaled the loop
so that the family's centre sat on the nominal (`coupledPolarisationDetune`,
on the loudness centre since 1.9.26). Both act on the whole loop, so every overtone
moved with the fundamental, and the body does not pull the overtones the way
it pulls the fundamental. The 2026-11-07 entry and its analysis read the
fundamental only (the oracle's poles and an FFT peak), so the overtones were
never measured.

Measured on the shipping engine (1.9.50, Dreadnought, 48 kHz, the fretting
draw off), the whole-loop shift each fret received, in cents sharp:

| String | Largest shifts |
| --- | --- |
| Low E | open +1.5, f1 +4.2, f2 +9.3, f3 -3.9, f10 +4.7, f12 +5.2, f15 -5.4 |
| A | f7 +4.3, f10 -3.7 |
| D | open +1.8, f2 +4.4, f7 -2.1 |
| G | open -1.4, the rest within 0.9 |
| B, high E | +0.1 to +0.7 |

The 2nd to 10th partials read those shifts against the stiff-string law:
+9.3 cents on the low E's F#2, with a 13-cent step between its F#2 and G2.
Drop D's open D2 read +6.4 and the Jumbo's open low E about +8.
A second symptom: a tension bend re-read the phase delay at the bent pitch
but kept the contact's solve, so E3 bent a whole tone on the D string landed
6-7 cents flat on every partial.

**What changed.** The loop is the stopped string's own length
(`tunedLoopDelay` and the 0.75-cent plane split, nothing else). The two
corrections, the resting-string models and the per-contact solve with its
caches are removed. Measured on 1.9.51: the 2nd to 5th partials' median is
within 0.86 cent of the stiff-string law on every string at frets 0, 1, 2, 5,
12, 15 and 20, at 44.1, 48 and 96 kHz (`Acustra.Engine`), and the parallel
plane's loop alone is within 0.03 cent of the nominal by the independent pole
oracle (`Acustra.ModalTuning`). The whole-tone bend lands within half a cent.

**What it costs.** The fundamental is no longer put on the nominal. Where it
meets a body mode it sits where the body pulls it. At the microphone output
on the Dreadnought's low E: F2 -5.2, F#2 -6.9, G2 +6.6, D#3 -9.5, A3 +9.5
cents; by the oracle's loudness centre: the Jumbo's open low E -8.2, E3 on
the low E -4.7, E3 on the D string -4.0, D3 on the A string -2.7, the open G
+2.1. A real body does this to a string as well. Its size here follows the
bridge mobility, which is morphed from one nylon-strung guitar and scaled to
steel, so the size is not established (README, Known gaps). Where the
overtones carry the pitch (the wound strings low on the neck, where the 2nd
partial is 5-12 dB over the fundamental) the note is now in tune and was
not; where the fundamental carries it (the low E above the 12th fret, the
fundamental 20-30 dB over the 2nd partial) the pull is the pitch heard, and
1.9.50 had that pitch right.

**Not taken.** Retuning each string once on its open pitch (a player tuning
by ear) moves all of a string's overtones by the open fundamental's pull,
1.5 cents on the Dreadnought's low E and about 8 on the Jumbo's. Weighing the
correction by the fundamental's share of the loudness needs a perceptual
weight nobody measured. Neither ships.

**The letters.** `acustra/listening-tests/2026-11-16-fretted-length-tuning/`
in the project files, not committed: **A** is 1.9.50 (`da2f6e1`), **B** is
1.9.51. Dreadnought Steel and Jumbo Steel Pick through the Performer with
`AcustraRenderEventList` at 48 kHz in 256-frame blocks, same MIDI and seed,
one string per channel, 39.5 s: low-E notes alone and in octaves with another
string, open and barre chords, the low E at its 12th to 17th frets alone and
in unison with another string, and the Jumbo's open E chord and open low E.
Matched on whole-file RMS (A -25.57 dBFS, B trimmed +0.18 dB; untrimmed, B's
Dreadnought part is 0.10 dB and its Jumbo part 0.45 dB under A's). `key.md`
is beside the files and unread by design.

**How it was decided.** The overtone error is measured, not heard. What the
ear has to say is whether the fundamental's pull on the low E's upper frets
is worth it. The set was sent to the owner with both sides of that trade
stated, and the owner took B on 2026-11-16 and approved the merge.

**What it supersedes.** The pair's tuning on its loudness centre (2026-11-07,
1.9.26) and where the palm comes to rest (2026-11-09, 1.9.37): there is no
per-contact tuning any more. The 0.75-cent plane split (2026-10-30) stands.
Open G Slide-ready's Output goes from 0.8 to 1.1 dB, which returns its factory
level-check median from -9.83 to -9.53 VU (1.9.50: -9.56); the other presets
moved 0.1 dB or less.

## 2026-11-14 — four-lane axial-stretch reduction and physical Finger pluck point on the low strings, 1.9.50 (two A–B sets; the owner chose B on both)

**What was addressed.** After 1.9.48 and 1.9.49 landed every bit-exact DSP
speedup, two open changes altered sample bits and were rendered for a blind
listening comparison against 1.9.49 (`a8f3192`):

1. *`01-axial-simd-reduction` (numerical optimization).* In `sumAxialCells`
   (`Source/DSP/AcustraEngine.cpp`), ARM64 (`__aarch64__` / `__ARM_NEON`) and
   Reason Rack (`JUKEBOX_SDK`) still accumulated the four cells' squared slopes
   through four sequential scalar FMAs (`sum += slope[0]*slope[0]; ...; sum +=
   slope[3]*slope[3];`), serializing each four-cell group on a 16-cycle scalar
   dependency chain, whereas native x86-64 SSE2 (`1.9.16`) accumulated four
   partial lanes in SIMD. Unifying ARM64, `JUKEBOX_SDK` and x86-64 onto two
   independent four-lane vector FMA accumulators (`partial0`, `partial1`, stepped
   in pairs across both the contiguous run and the masked ring-wrap tail so
   normal and extended sample-rate storage produce identical ordinary-rate
   bytes) keeps the exact same four-cell spatial quadrature, tap positions,
   slopes and passive longitudinal ring while changing only floating-point
   addition order.
2. *`02-finger-upper-fret-pluck-point` (by-ear physical choice).* `1.9.15`
   eased a Finger pluck's speaking length past the 4th fret (`exponent 0.35`,
   `0.300-0.314` of the speaking length at frets 12-20) on the three treble
   strings (`stringIndex >= 3`: G, B, E) by ear; `1.9.19` extended that easing
   to the low E, A and D strings (`stringIndex < 3`) before anyone listened,
   even though H3 fell 2.1-2.7 dB on the A and D strings at frets 12-19, and
   noted *"If a listener finds the upper frets of the low strings hollower or
   nasal, revert it"*. Since then, `1.9.44-1.9.47` recalibrated the fingertip's
   0.7 mm release radius, bridge-rest corner, gentle saddle unloading and
   wound-string bending loss. Restoring `stringIndex >= 3` keeps the three
   treble strings and frets 0-4 on every string bit-identical before loudness
   matching while letting the low E, A and D strings follow the physical hand
   distance from the bridge (`distanceFromBridge / soundingLength`) bent only
   by the universal `[0.25, 0.36]` midpoint knee (`0.322-0.340` at frets 12-20),
   with zero new constants.

**The letters.** Rendered through `acustra::Performer` at 48 kHz in 64-sample
blocks, stereo 24-bit PCM WAV, 8.80 s each (`diagnostics/ab-listening-2026-11-14/acustra/`,
not committed):

- `01-axial-simd-reduction/`: **A** is 1.9.49; **B** is the two-way four-lane
  vector FMA reduction in `sumAxialCells`. Preset #4 (`Jumbo Steel Pick`,
  108 BPM), a four-bar progression (`G -> Cadd9 -> Dsus4/F# -> Em7 -> Cmaj9 ->
  Dadd11 -> G`) with forte six-string strums, open-E2 axial tension glide,
  cross-picked inner arpeggio and a 2.4 s chord decay. Whole-file RMS: A
  `-19.7270 dBFS` (peak `-1.5000 dBFS`), B `-19.7270 dBFS` (peak `-1.5000 dBFS`),
  trim applied to B `+0.0000 dB`. Null `B - A`: `-141.79 dBFS` RMS (peak
  `-121.57 dBFS`) in 32-bit float (`122.1 dB` under signal RMS), `-140.58 dBFS`
  RMS in 24-bit WAV. Calling-thread CPU (`CLOCK_THREAD_CPUTIME_ID`, six
  alternating `A/B, B/A` rounds on Apple Silicon): eight-preset total `-17.42%`
  at 48 kHz and `-15.99%` at 96 kHz in Native Release (`-O3 -fno-builtin`), and
  `-11.02%` at 48 kHz and `-10.12%` at 96 kHz under Rack flags (`-O2
  -fno-builtin -DJUKEBOX_SDK`); held six-string chord `-17.60%` Native and
  `-11.20%` Rack at 48 kHz.
- `02-finger-upper-fret-pluck-point/`: **A** is 1.9.49 (easing on all six
  strings); **B** restores `stringIndex >= 3` (physical hand distance on low E,
  A and D). Preset #1 (`Dreadnought Steel`, `PickingTechnique::Finger`, 96 BPM,
  `CC 126 = 6` string-per-channel layout), a four-phrase E-major upper-neck
  fingerstyle study playing frets 7-16 on low E, A and D (`C#m9 -> Asus2/E &
  Badd11 -> descending bass/tenor duet -> rolled 12th-position E major`) against
  open B3/E4 campanella tones and fretted G3 harmony. Whole-file RMS: A
  `-20.1179 dBFS` (peak `-4.9641 dBFS`), B untrimmed `-19.9331 dBFS`, trim
  applied to B `-0.1848 dB`, B trimmed `-20.1179 dBFS` (peak `-5.0167 dBFS`).
  Null `B - A` after RMS trim: `-42.72 dBFS` RMS (peak `-21.86 dBFS`, `-22.60 dB`
  re signal RMS). On isolated sustained notes (`60-560 ms`, velocity 96) across
  frets 9-16 of low E, A and D, B lowers `H3/H1` by `1.80-3.29 dB` (`H2/H1`
  `-0.19` to `-0.75 dB`) and raises `H4/H1` by up to `+2.55 dB`.

**Chosen.** **B** on both sets, by ear (`"approvel all b and push"`, owner,
2026-11-14).

**What it licensed.** Both changes ship together as 1.9.50. Paired even/odd
lane accumulation is kept in `sumAxialCells`'s masked ring-wrap loop as well as
its contiguous run so `Acustra.SampleRateLayoutParity` remains bit-identical at
ordinary rates. Across all 36 construction loudness cells, Finger's integrated
loudness moved by less than 0.02 LU (median `+0.00 LU`), so
`ConstructionLoudnessData.h`, preset Output trims and all 129 CTest suites pass
unchanged. Combined calling-thread CPU (`1.9.49 -> 1.9.50`): `-17.21%` Native /
`-10.68%` Rack across the eight presets at 48 kHz (`-16.06%` / `-10.19%` at
96 kHz), and `-18.56%` Native / `-12.18%` Rack on a held six-string chord at
48 kHz.

## 2026-11-12 — the wound strings take the plain steel's bending loss, 1.9.47 (the mud measured; listening set sent, B assumed)

**What was decided.** The owner, after 1.9.46: "b is better but the sound
overall sounds a bit muddy".

*Where the mud was.* Measured against the plucked recordings, not chosen by
ear. Third-octave spectrum over 0.08-0.9 s re 100-5000 Hz, model minus
recording, median per register at velocity 91: from E2 to B2 the Finger's
5-8 kHz stood 29-36 dB under the Eastman E1D (Crafter at v85: 10-18 under),
and from C3 to B3 12-15 dB under. Band decay (20 ms frames, 0.05-1.2 s,
above the floor + 10 dB), Finger / Pick, 2-4 kHz: E2-B2 49 / 48 dB/s
against the recording's 26 / 35, C3-B3 34 / 39 against 20 / 21. The plain
strings sat near the recording at 1-2 kHz. Turning the wound strings'
bending loss down moved those bands; the friction did little.

*What was wrong.* `steelWoundBendingLoss` was 0.0175 (by ear, 2026-10-10),
seven times the plain steel's 0.002334375, on the reading that it carries
the core's loss and the turns sliding. Since 2026-10-10 the turns sliding
are the winding friction (2.25e-4), which the engine takes back out of this
value, so what is left is the core's: the same steel wire as the plain
strings. 1.9.47 gives it the plain steel's value. Wound 2-4 kHz decay
Finger 33 / 27 dB/s, Pick 34 / 33; 5-8 kHz 5-14 dB under the recording
from E2 to B2 and within 5 from C3 to B3.

*A first candidate was wrong.* Taking the loss to zero matched the 2-4 kHz
decay better on paper, and a set with it went to the owner. But the same
value is the core's loss for the longitudinal waves
(`voice.axialLossFactor`): at zero they rang on, part of the measured
brightness was that ringing, and released chords never fell silent
(`MatrixRelease`, `Capture`, ten suites in all). That set was withdrawn
within minutes and replaced; the constant's comment now says so.

**The standing benchmark** (1.9.46 against 1.9.47): Eastman finger-plucked
6.2690 to 5.6904 (-9.2%; attack 7.182 to 6.150, body 12.606 to 11.080,
decay 3.449 to 3.027, harmonics 6.017 to 6.118). Eastman picked 5.8115 to
5.5020 (-5.3%; body 11.499 to 12.080, worse). Martin HD28 8.1793 to 7.0399
(-13.9%). All three are better than 1.9.45's too.

**The letters.** `2026-11-12-muddy-v2`: A is 1.9.46 and B is 1.9.47.
Through the Performer at 48 kHz: `1-finger-arpeggios/` (Dreadnought Steel,
the lower-string arpeggios), `2-thumb-bass-line/` (Mahogany Steel Thumb,
low E to D4 and back, soft then firm) and `3-pick-bass-line/` (Jumbo Steel
Pick, the same line). Matched on whole-file RMS: B -0.01, 0.00 and -0.14
dB. Not committed. By the project's standing instruction B is assumed
until the owner says otherwise.

**What it licensed.** The Finger and Thumb cells of
`ConstructionLoudnessData.h` were rewritten. Four test fixtures moved, each
with its reason beside it: the low-rate axial fallback is pinned to the old
loss it was found at; the pluck snapshot reads the line length the pluck
was written at; the plain render's slide residue rose 2.8 dB so the slide's
lead is held to 8 dB; and the retune flash at 44.1 kHz, -82.5 dBFS over the
same -92.5 cover, is held to 10.5 dB.

## 2026-11-12 — the saddle's held force unloads in the fingertip's slip time, 1.9.46 (the click measured; the owner took B)

**What was decided.** The owner, 2026-11-12, after the lower-string set:
"pluck is too loud imho", then "if this was pluck, then calibrate against
plucked guitar samples and give me preview for other types - finger,
thumb".

*What was too loud.* Measured, not chosen by ear. Attack over sustain (the
largest 5 ms RMS in the first 60 ms over 150-400 ms) was not the fault: the
model's Finger stood at or under the Eastman E1D's and the Crafter's. The
click was: above 3 kHz, the largest 2 ms RMS in the first 30 ms re the
note's 150-400 ms level, at velocity 91 from E2-B2 / C3-B3 / C4-B4 / C5-C6,
Eastman finger -33.6 / -30.0 / -16.0 / -11.0 dB, 1.9.45 -14.8 / -17.3 /
-10.1 / -12.0, and 21-33 dB out of the note's own top on the low strings
(Eastman 5-8). It did not move with velocity (-15.7 to -15.9 from v44 to
v115) where the Crafter's grows 24 dB. The contact burst was not it (burst
off: within 0.5 dB). The saddle's release step was (step off: -37.3 /
-30.4 / -21.8 / -15.2): the force the hand held the string aside with,
given back to the saddle in one sample.

*The fix.* The pad's held force unloads in r/u (`plectrumSlipPole`), the
time the line's slip is built from, and the contact's roughness burst
already follows it. The step now passes one pole at that slip before the
saddle's two 10 ms stages: -34.6 / -33.9 / -18.5 / -15.5 dB, 1 to 4.5 dB
under the recording. Two stages at the line's per-pass pole (the
zero-phase pair's magnitude) was tried first and landed 4.5-5.7 dB under
it; one pole is the unloading the slip pole describes and lands closer.
The knock of the top (60-180 Hz in the first 100 ms re the note) moved by
0.1-0.6 dB. Pick unchanged to the digit.

**The standing benchmark** (1.9.45 against 1.9.46): Eastman finger-plucked
5.9607 to 6.2690 (+5.2%; body 11.323 to 12.606, attack 6.905 to 7.182,
decay 3.332 to 3.449). Eastman picked unchanged. Martin HD28 (played as
Finger) 7.7396 to 8.1793 (+5.7%). The body term is the 80-900 ms spectrum:
from E2 to B2 the model's 4-8 kHz there lies 25 dB under the recording, 17
dB under with 1.9.45's edge ringing the top's upper modes. The edge had
filled that gap; it was not the recording's click. Recorded as a
regression and a Known gap, not a reason to keep the click.

**The letters.** `2026-11-12-pluck-click`: A is 1.9.45 and B is 1.9.46.
Through the Performer at 48 kHz, 13 s: `finger-low/` and `finger-high/` on
Dreadnought Steel (Finger), the lower-string arpeggios and the upper-string
melody of the two earlier sets; `thumb/` on Mahogany Steel Thumb, the line
from the low E to D4 and back. Matched on whole-file RMS: B +0.02, 0.00 and
-0.44 dB. Not committed. The owner took B by ear: "b is better but the
sound overall sounds a bit muddy" (2026-11-12; the mud is 1.9.47's entry).

**What it licensed.** The Finger and Thumb cells of
`ConstructionLoudnessData.h` were rewritten, and Mahogany Steel Thumb's
Output raised 0.6 dB to -1.0 dB (its Main median read -9.80 VU, outside
-9 +/- 0.75). `RepeatedPluckRealism`'s tremolo guard measured a re-plucked
Finger's onset steps against the isolated attack's, which was this edge;
the Finger keeps the edge's 1.9.45 values as its reference, the same bound
as before, with the reason beside it.

## 2026-11-12 — a plucked string starts at rest at the bridge, 1.9.45 (the fault measured; the radius by ear, listening set sent, B assumed)

**What was decided.** The owner, 2026-11-12, offered the sampler libraries
in their AcustraTrainingDataset folder as a benchmark and asked what came
next. The Crafter library (a Crafter MD70-12EQ strung with six strings,
plucked, twelve velocity layers, mono, peak-normalised; touch and capture
not stated) and Modern Acoustic Guitar V2 (two usable layers, reads as
picked) were measured against the model and are not in the repository.

*What the libraries said.* From E4 to B5 the Crafter's five louder layers
lie within about 5 dB of the Finger on partials 5-12, and Modern's loud
layer fits the Pick; the first partial decays 8-10 dB/s on the Crafter,
15-17 on Modern, 10-19 on the Eastman and 11-18 in the model. Nothing there
asked for a change to the upper strings. From E2 to D4 the Crafter agreed
with 1.9.44's Known gap: the Finger's partials 9-20 stood 13-20 dB over it,
as they do over the Eastman's.

*The fault.* Measured, not chosen by ear. A low E plucked at velocity 30
stood within 3 dB of velocity 120 from H5 up, whatever the release radius.
The loop's loss and dispersion sections start empty, about 28 samples of a
low E's 582, so the first period is the written line with that much rest
ahead of it, and the release left the bridge sample on a slope: the slip
rounds the corner there but moves its turning point a few samples to the
shallow side, and the raised cosine that brought the bridge sample back to
rest (1.9.11 to 1.9.44) kept the slope. The line met the rest at a kink, a
notch in every period. A constant added to the line raised the upper
partials 25-30 dB, which is the same step made on purpose. `applyPadRelease`
now starts the period at the turning point, the same wave under a
millisecond earlier or later, and takes its rest there. Low E, velocity 30:
H9-H20 from -23..-33 dB re H1 to -34..-53. The Thumb, released by the same
function, loses 2-6 dB above H8.

*The radius.* With the kink gone the fit of 1.9.44 was repeated (model
finger-minus-pick contrast minus the Eastman's, mean H2-H12, over E2-B2 /
E3-D#4 / E4-D#5 / E5-C6): 1.9.44 +10.8 / +8.5 / -1.0 / -0.2 dB; 0.7 mm
+5.4 / +2.5 / -4.0 / 0.0; 0.5 mm +8.0 / +5.3 / -2.0 / +1.6; 0.4 mm +9.5 /
+7.1 / +0.2 / +2.7; 0.3 mm +11.0 / +9.5 / +2.2 / +4.9. Against the Crafter
(finger minus library, H9-14 / H15-20): E2-D4 0.5 mm -2.5 / -0.8, 0.7 mm
-5.8 / -6.3 (1.9.44 +5.2 / +10.5); E4-B5 0.5 mm -4.9 / -8.1, 0.7 mm -7.7 /
-10.6 (1.9.44 -2.1 / 0.0). The Eastman contrast, one player on one guitar,
prefers 0.7 mm overall; the Crafter, another guitar whose touch is unknown,
prefers 0.5. Both are defensible, so 0.7 mm stays, the change being the
release alone, and 0.5 mm is the set's other candidate.

**The standing benchmark** (1.9.44's scores against this build's): Eastman
finger-plucked 6.2507 to 5.9607 (-4.64%; body 13.309 to 11.323, harmonics
6.303 to 6.017, decay 3.459 to 3.332; regressions: attack 6.278 to 6.905,
pitch 0.669 to 0.678). Eastman picked unchanged to the digit. Martin HD28,
hand not identified and played here as Finger, 6.6627 to 7.7396 (+16.2%;
attack 6.770 to 8.481, harmonics 7.014 to 8.919, body 11.298 to 13.146;
decay better, 4.763 to 4.632). The same notes played with the Pick score
6.4108: the Martin is brighter than a fingertip on either build, as earlier
entries record, and it is reported here as a regression all the same.

**The letters.** `2026-11-12-finger-low-strings`: A is 1.9.44, B is 1.9.45
(0.7 mm) and C is 1.9.45 with the fingertip at 0.5 mm. Dreadnought Steel as
a fresh plug-in loads it, through the Performer, 48 kHz, 13 s: `1/`
fingerpicked arpeggios over E minor, C, G and D on the lower strings, soft
to firm; `2/` a line of single notes from the low E to D4 and back, soft
and then firm. Matched on whole-file RMS: B +0.08 and C +0.03 dB in `1/`,
B +0.15 and C +0.06 dB in `2/`. The set is in the project files and is not
committed. By the project's standing instruction B is assumed until the
owner says otherwise.

**What it licensed.** The Finger and Thumb cells of
`ConstructionLoudnessData.h` were rewritten (`--pickings finger thumb`).
Fixtures re-derived, each with its reason beside it: `PadReleaseCorner`
checks that a plucked line comes back as its cyclic slip started at the
turning point, at rest and level at the bridge (it checked the raised
cosine's width), and its transfer checks filter a cosine, which turns at the
bridge as a plucked line does; `Engine` predicts the same start in its
independent Fourier reconstruction, reads the broad contact's sign before
the wrap rather than a negative sample there, and asks the attack's top
band to settle 36 dB under its attack (40; the attack fell, the residue did
not); `BodyShape` holds a retune a second into a chord to 5 dB over the
chord above 5 kHz (2): the flash fell 4 dB and the chord 8.5.

## 2026-11-12 — the fingertip's release against the recorded player's, and the picking hand's crossings, 1.9.44 (the radius measured; listening set sent, B assumed)

**What was decided.** The owner's direction, 2026-11-12, on hearing the
hand-model set: "sounds good, pls iterate on this idea and then continue
with high string sound realism improvement".

*The hand, second pass.* Two things were tried on twenty phrases (scales,
melodies, leaps, thirds, sixths, octaves, triads, bass and chord) through
the allocator. Where the hand lands after a shift: the shipped rule puts the
new fret under the far finger, the least travel (62 shifts, 180 frets);
leading with the near finger, as a player who expects the run to continue
does, made 59 shifts over 268 frets. Three shifts fewer for half as much
travel again is not the owner's "minimal hand movement", so the rule stays.
The picking hand: a lone note took any open string that could sound it,
however far across the neck (E4 on the open first string between C4 on the
D string's tenth fret and the next fretted note). A lone note now costs a
quarter of a fret's movement for each string beyond the neighbour of the
last one plucked, fading as the fretting hand's memory does and not after a
chord. The quarter is an ordering choice, under the half a stretch costs:
a fret under the hand beats an open string across the neck, and an open
string next door beats any fret. It is authored, not measured.

*The Finger's brightness.* Measured, not chosen by ear. The Eastman E1D
corpus holds the same player's plucked and picked chromatic walks on one
guitar through one microphone, so the difference between a plucked and a
picked note of the same pitch is the hand's alone. Partial levels re the
first partial over the first 300 ms, the plucked note minus the picked one,
median over the pitches both takes hold: from E2 to B2, -3.7, -7.5, -7.9,
-11.7, -12.7, -15.0, -18.9 dB at H2 to H8 and about -20 above; from E5 to
C6, within 6 dB to H4 and -13 to -15 from H5 to H10. The model's Finger
minus its own Pick, both at velocity 91, stood within 3 dB of zero up to H7
in every register. A plucked note was as bright as a picked one.

The release already has the mechanism: the string slides off a rounded
edge in r/u, u the speed its own displacement gives it
(`plectrumSlipPole`), and the Finger's r was an authored 0.2 mm. Renders at
0.5, 0.7, 0.85, 1.0 and 1.5 mm, model contrast minus recorded contrast,
mean over H2-H12 from E4 to C6 / over H2-H7 from E2 to D#4: 0.2 mm +7.3 /
+9.5 dB; 0.5 mm +1.3 / +5.1; 0.7 mm -0.6 / +4.0; 0.85 mm -1.6 / +3.0;
1.0 mm -2.5 / +1.7; 1.5 mm -4.1 / -0.9. 0.7 mm is the radius that centres
the plain strings, where the release alone decides, and it ships. From E2
to D#4 the partials above H8 stay 14-19 dB over the recorded contrast at
every radius, so something other than the release holds them up there; that
is a Known gap, not a reason to push the radius until the low partials
overshoot (1.5 mm: H2 and H3 5-8 dB under).

*What it does not establish.* Both takes are assumed at velocity 91 (their
peaks lie within 3 dB of each other). One player, one guitar. How the
release changes with force is not in the recordings, and soft strokes
follow the authored law: a velocity-32 open first string's second partial
now lies 14 dB under its first, where it lay 2 dB under.

**The standing benchmark** (`Tools/BenchmarkOpenCorpora.py`, 1.9.42's
renders against this build's): Eastman finger-plucked 6.7696 to 6.2507
(-7.66%; harmonic -12.25%, body -11.02%, attack -4.09%; regressions: pitch
+6.77%, decay +0.92%, tuning +0.31%). Eastman picked unchanged to the
digit. Martin HD28 6.7145 to 6.6627 (-0.77%; harmonic -8.94%; regression:
attack +9.14%).

**The letters.** `2026-11-12-finger-release`: A is 1.9.43 and B is 1.9.44.
Two phrases through the Performer on Dreadnought Steel as a fresh plug-in
loads it, 48 kHz, 12 s: `1/` a melody on the top strings from the 5th to
the 20th fret, then double stops climbing to C6; `2/` a line from the open
first string up to E5 and down the scale to G3, then a C chord. Matched on
whole-file RMS: B trimmed +0.54 dB in `1/` and +0.73 dB in `2/`. The set is
in the project files and is not committed. By the project's standing
instruction B is assumed until the owner says otherwise.

**What it licensed.** The Finger cells of `ConstructionLoudnessData.h` were
rewritten (`--pickings finger`), and Parlor Steel Fingerstyle, DADGAD Mono
Mic and Open G Slide-ready load with Output 0.7, 0.6 and 0.8 dB (0.1, 0.0
and -0.1 before) to hold -9 VU. Fixtures re-derived, each with its reason
beside it: `VelocityRealism` and `ContactRelease` predict the Finger's
release from 0.7 mm, and `VelocityRealism`'s soft velocity spans admit the
low E string's 39.1 and 26.0 dB (bounds 40 and 27, were 36 and 23).

## 2026-11-12 — the fretting hand has a position, 1.9.43 (the owner's direction; the owner took B)

**What was decided.** The owner's direction, 2026-11-12: "focus now on hand
modelling. based on keys pressed, figure out how a real pro player would
play it on the guitar with minimal hand movement. do not block impossible
combinations but always prefer those that are possible with single palm
fingers and empty strings. add related movement noises, subtly."

*Where the allocator fell short.* It remembered one finger a string for two
seconds and nothing else. Played through it, 1.9.42 placed F4 after an open
E4 at the B string's sixth fret (an open string erased the only finger, and
with no hand the allocator avoids a string still ringing), ran a chromatic
octave from the B string's sixth fret to its seventeenth (each step a fret
from the last finger, so free), and walked a descending scale back to first
position.

*What ships.* The hand has a position: the index-finger frets from which
every recent fretted note is reached. A fret under it narrows that range, a
fret one outside is a stretch, anything further moves the hand the fewest
frets that bring the fret under it; an open string leaves it where it is,
and with no hand on the neck puts it in first position. It weighs 1 while a
key or pedal holds a note and fades with the fingers' existing two seconds,
which stay the owner's earlier direction. A shape costs that weight for
each fret the hand would move. The span, the stretch and the
impossible-shape fallback are unchanged: a shape no one hand reaches is
ranked last and played.

*Two authored choices.* A fret past the twelfth costs one fret of movement
for each beyond, because a hand with a position otherwise stayed up the body
(D5 at the G string's nineteenth fret after a climb to C6). A hand that
shifts with fingers on the strings slides the finger landing on a wound
string it did not hold, at half the force of the existing same-string shift
(1.9.24). Neither is measured.

**The listening set.** `2026-11-12-hand-model`, two keyboard phrases through
the Performer on Dreadnought Steel at the preset's own settings, A 1.9.42
and B 1.9.43, matched on whole-file RMS. Not committed. B shipped under the project's
standing instruction. On 2026-11-12, with the set in hand, the owner
answered "sounds good, pls iterate on this idea": B, recorded as the
owner's choice and nothing finer.

## 2026-11-11 — the Pick's hand and the top's full spring-back, 1.9.42 (measured; the owner took B)

**What was decided.** Two things the flat-top recordings contradict on the
upper strings and frets, and one thing left alone.

*Where the Pick's hand is.* It stood at 0.40 of the Finger's distance, 60 mm
from the saddle at the default Pluck Position, a ratio chosen when the steel
corpus was a picked archtop (2026-09-25). The picked Eastman E1D take puts
its own plectrum a median 141 mm from the saddle (the comb the pluck point
leaves in the first 24 partials of 18 notes from E2 to E5, lowest fret
assumed), against 126 mm for the same player's fingers and 149 mm for the
model's Finger. The Pick now stands at 0.95. On the notes from F#4 to C6 at
velocity 91, partial levels against the fundamental by band, recording /
1.9.41 / 1.9.42: 1.1-1.7 kHz -5.6 / +5.4 / -3.5 dB; 1.7-2.5 kHz -7.6 / -5.9
/ -15.4; 2.5-3.5 kHz -16.1 / -7.9 / -15.4; 3.5-5 kHz -17.1 / -15.5 / -16.7;
5-7 kHz -18.6 / -9.9 / -16.2; 7-11 kHz -24.2 / -15.4 / -16.6. Four bands
moved to the recording and one, 1.7-2.5 kHz, moved 8 dB under it. This is a
measurement, not a by-ear choice.

*How hard the top springs back.* The owner chose the release step at 80% of
the full force by ear on 2026-10-01, and 0.45 kept that thump when the
saddle anchors were retired (2026-10-10). On 1.9.41 the knock under the
notes from E4 to C6 (71-112 Hz over the first 100 ms, against the note)
stood 5-11 dB under the Eastman's for Pick and Finger alike. At the full
force, which is the physical value and needs no number, the Finger reads
+0.9 to -2.3 dB against the recording and the Pick -3.7 to -6.0, and the
knock's decay over the first second follows the recording's within a few
dB. This reverses a level the owner chose by ear; the measurement says the
engine moved under that choice, not that the choice was wrong when made.

*The microphone voicing stays.* A refit on the new engine did not converge
in four passes and read worse where it moved (README, Known gaps).

**The letters.** A is 1.9.41 and B is 1.9.42; C is 1.9.42 with the spring-back
left at 0.45, so B against C is the knock alone. One phrase for every letter:
a melody on the top two strings from the 5th to the 20th fret, then four
double stops climbing to C6, 12.4 s, Dreadnought Spruce on the stereo
microphones with Room at the plug-in's 0.5, once with Finger (A and B; the
Pick's hand does not touch it) and once with Pick (A, B and C). Each is
matched to its A on whole-file RMS: Finger B -0.05 dB; Pick B +2.20 dB, C
+6.23 dB (C keeps 1.9.41's Pick loudness cell, which B re-levels). The set
is in the project files
(`acustra/listening-tests/2026-11-11-high-register/`) and is not committed.

**The owner's choice.** B shipped under the owner's standing rule that the
candidate wins. On 2026-11-12, with the set in hand, the owner answered
"pick b and proceed": B, the Pick's hand at 141 mm and the spring-back at
its full force, over C's 0.45. The answer does not say what was heard in
each letter, so it is recorded as the owner's choice of B and nothing finer.

**What it licensed.** The Pick cells of `ConstructionLoudnessData.h` were
rewritten (`--pickings pick`) and the three Pick presets' Outputs moved to
hold their level on Reason's meter. Six test fixtures that were built on
the 60 mm hand or the 0.45 step were re-derived, each with its reason
beside it: `PhysicalHandGeometry`, `StringAxialForce` and `Capture` play
where their fixtures were built, `ChorusRegression` re-observes the Pick's
reference amplitudes, `ConstructionHistory` waits to half its floor, and
`PickRoughness` holds a stronger median (-1.2 dB, it was -0.4) and a looser
single case and level bound.

## 2026-11-09 — the axial stretch keeps four cells per cut-off period (chosen by ear; the owner took A)

**What was decided.** Whether the axial stretch sum, about half of every
block's CPU, could sample the string more coarsely. Its cell count is a
numerical convention: four cells per period of the cut-off (the first
longitudinal mode or 5 kHz, whichever is lower).

**The letters.** A was the shipping engine (1.9.37, four cells). B had two
cells per period (the cut-off's Nyquist rate): 19% less mean CPU on the
factory demos, mean worst block 25.6% to 22.7% of the period. C had three
cells: 10% less, worst block 24.5%. Neither nulls against A: on
full-velocity Jumbo Steel Pick strokes B's residual is 24.8 dB below the
signal and C's 37.3 dB. The three were level-matched on whole-file RMS
(trims B -0.021 dB, C -0.015 dB) and not committed.

**The choice.** The owner chose A by ear, so the convention stays. This
licenses no coarser quadrature; a later CPU change to this sum has to null
against A or go back to the ear. The
[profile record](benchmarks/worst-block-profile-2026-11-09.md) has the
measurements.

## 2026-11-09 — the pair is tuned where the palm comes to rest, 1.9.37 (measured; no listening test; accepted by the owner)

While the palm settled after a CC2 change, the coupled pair's tuning was
re-solved on all six strings every control period, which put Palm Muted
Steel Pick's demo blocks at up to 2.7 times their period. The pair is now
tuned on the palm's target, so a CC2 change solves once. Once the palm
settles the tuning is exactly 1.9.36's, and a new `PalmMutePitch` contract
checks that on a palm lifted off a ringing note. Tuning on the palm at
contact was tried first and reverted: it left a note struck under the palm
up to 9.3 cents out of tune once the palm lifted (MIDI 42, median 0.42).
Measurement decides this: the steady tuning is unchanged (0 cents), and only
the pair's path during the palm's 0.2 s move differs. The worst block is now
0.35-0.85 of its period. The
[benchmark record](benchmarks/palm-tuning-cpu-2026-11-09.md) has the
numbers.

## 2026-11-09 — the pick carries the string as it lets go, 1.9.36 (a correction; the owner took the candidate, B)

**What was decided.** Which way a picked string moves as it leaves the tip.
1.9.35 took the sign of a sampled cross term, which the source called
inaudible. It is audible once the slip leads the rest's partials, and it
turned round between adjacent velocities on some notes: Jumbo Steel Pick's
C6 lost 40% of its attack centroid between velocity 78 and 80, and B5 lost 27%
between 84 and 86. The direction is settled by the physics: a tip carries
the string the way it pushed it. That is a correction, not a by-ear
choice. What it does to the Pick's whole timbre is audible, and on most
notes the velocity now points the other way. The by-ear share (Set 14) was
chosen with the old direction. It ships under the owner's standing rule that
the candidate wins unless they say otherwise. It has not been heard.

**The letters.** A is 1.9.35 and B is 1.9.36, played on Jumbo Steel Pick
through the Performer. The material is a treble line rising from velocity 40
to 127, B5 re-picked from 60 to 120, three bass notes, an E major strum and
a C4 tremolo at 12 strokes a second, 19.5 s in all. B is matched to A on
whole-file RMS with a +0.02 dB trim. The set
is in the project files
(`acustra/listening-tests/2026-11-09-pick-release-direction/`).

**The owner's choice.** On 2026-11-09 the owner answered "take candidate":
B, with the three re-derived contracts below, including the loosened
`PickRoughness` bound. The record does not say whether the set was heard
first, so this is the owner's acceptance, not a recorded listening verdict.

**What it licensed.** The share is now the hump's own kinetic energy, as
FittedPhysicalData.h defines it, and the slip's interference stays in what
is written. Jumbo Steel Pick's Output moves from −0.9 to −0.1 dB, and Palm
Muted Steel Pick's from 4.5 to 5.5 dB, which holds both at their 1.9.35
median on `OutputLevels`. That is the owner's −9 VU calibration, not a
fitted value. Three contracts were re-derived, with their reasons beside
them. `Engine` now checks the velocity's own energy (1.0) where it checked
the whole line's (2.0). `PickRoughness`'s shipping median bound went from
−0.5 to −0.4 dB, because the outward velocity fills more of that band on a
loud stroke (−0.68 then, −0.47 now), and a new check holds the burst's own
change to −2.5 dB (it measures −3.17). That bound is a loosening the owner
can veto with the candidate. `RepeatedPluckRealism`'s tremolo check compared
strokes 24-31 with 8-15, which reads where a beat falls: 1.9.35 failed it at
12.2 strokes a second, and a merge without its work bound passed it. It now
holds the late train to the energy its strokes would have ringing alone
(candidate 0.79, 1.9.35 0.41, the bound-free merge 1.42). A tremolo whose
rate nearly divides the note's partials now swells for about two seconds
before it settles. The
[validation record](validation/pick-release-direction-2026-11-09.md)
has the measurements.

**If the owner chooses A,** turn `pickReleaseDirection` off and put the
two Output values and the `Engine` and `PickRoughness` contracts back (the
tremolo check's repair holds for both). The new velocity-smoothness
check in `VelocityRealism` would then fail by design: A's worst fall is
25.8%, against a 5% bound.

**Tried and not kept.** A plane split that grows with open length over
speaking length, which is what a fixed termination end correction gives. It
beats E3's H5 at the 12th fret 9-22 dB against `ChorusRegression`'s 2 dB,
which is the guard kept when the owner chose 0.75 cent on 2026-10-30. It also
moved B4's settled pitch by −5.2 cents. It was reverted and not offered.

## 2026-11-09 — contact coordinates and bent-string consistency, 1.9.35 (local review candidate)

The physical hand position now survives its conversion to the numerical
string frame, including bridgeward normal-plane and upper-fret MPE contacts.
Bent pick unloading distinguishes wave speed from impedance; extended bends
retain the same per-second loss law beyond the former two-octave cap.
A contact-reference frequency omitted from the configuration key now
participates in memoization, so a re-pluck after a slide matches a fresh
contact design. Independent waveform, force/impedance, loss-rate and
cached-versus-fresh oracles establish these corrections.

The old fret-crown clip is removed because it acted on an arbitrary absolute
traveling-wave potential at the bridge. A common potential offset is not
physical string motion. No replacement contact is claimed: the proposed
fixed-port scattering proof did not settle moving-contact geometry and
physical clearance. Ordinary factory notes in its ablation are unchanged.

A short shipping-path review compares 1.9.34 with the corrected candidate,
including upper-fret MPE positions and pre-bends where the differences are
substantial. It uses one peak-safe whole-file RMS gain per letter; it is not
a listening preference. The [validation record](validation/realism-audit-2026-11-09.md)
separates model corrections, keyboard/guard measurements, scorer repairs,
reference-library limits and final CPU evidence. No push or release is claimed.

## 2026-11-08 — owner accepts the physical-model review candidates

The owner instructed: “use all candidates” after receiving the private
20-pair A/B review for Acustra, Aculele, Aculyre and Acukoto. This accepts
the B mechanisms in that review, including the combined physical/circuit,
output-calibration and stability fixes. It is the owner's selection, not an
inferred listening score or a claim of complete physical-model accuracy.

For this instrument the accepted combined DSP snapshot is `b82663ace0ad0b4b0df5a676589387ed44ab9970`.
Existing isolated A/B files and their separate keys remain frozen. Earlier
integration clips do not roll the engine back to their intermediate pins.
The rejected axial-FIR prototypes and analytical ADAA alternative were never
part of the listening candidates. Full axial-source anti-aliasing is a new
investigation; its numerical accuracy and runtime still require validation.

## 2026-11-08 — passive axial feedback loss, 1.9.33 (local review candidate)

A ten-second extension of the output audit exposed an existing physical
feedback defect: a stable one-pole damping filter could have whole-band gain
above one inside the longitudinal waveguide. Frozen shipping reproduces it.
The output limiter hid the increasing force, then finite-output sanitation
hid the resulting NaNs. Checking only short output captures was insufficient.

The existing pole-free loss is now selected when either the fitted double
coefficients or their stored float values would amplify the loop. This
preserves first-mode attenuation without new damping constants; it gives
half the target second-mode logarithmic loss per traversal rather than the
two-mode fit. Delay/Thiran design follows the accepted filter. Intentional
zero loss stays lossless. This is a passivity correction, not a listening
fit or a change to the string/bridge/body force scales.

The [validation record](validation/axial-loss-passivity-2026-11-08.md) separates
the new whole-band proof, long internal-state checks, bounded phase coverage,
and retained higher-mode approximation. A separate frozen-shipping A/B
isolates this mechanism; no listening preference, push or release is claimed.

## 2026-11-08 — output calibration and digital headroom, 1.9.32 (local review candidate)

The user requested usual playing levels and no output overload. Measurements
found typical factory levels from approximately −11 to −20 VU, and dense
max-control playing above 0 dBFS after reconstruction (also above 0 dBFS in the
Reason converter's sampled output). The unchanged portfolio output stage
now follows the physical model: independent Main/Piezo VU guards and linked
look-ahead peak limiters. A measured absolute output trim and factory Output
settings target −9 VU typical. No string, bridge, body or sensor-voltage gain
is changed. Reason additionally limits after its signed decimation filter,
with no second compressor. Every delay is reported to its host. A measured
2.5 dB additional limiter reserve below 44.1 kHz engine rate preserves quiet
gain and the VU transfer; the final reconstruction corpus retains at least
0.382 dB headroom, without a universal true-peak guarantee.

This is measured output calibration, not physical parameter fitting. The
[validation record](validation/output-levels-2026-11-08.md) defines the meter,
normal/hard cases, sampled ceiling and independent reconstruction protocol.
The shared limiter is not claimed to guarantee continuous-time true peaks.
Local frozen-shipping/output-only A/B remains pending review; no user
preference, push or release is claimed.

## 2026-11-08 — the piezo saddle follows the current junction load, 1.9.31 (local review candidate)

The saddle observation filter was designed only in prepare(), using Standard
steel-string impedance even when tuning, host reference tuning or member
bends changed the load at the actual junction. It now uses that junction's
normal-port sum after its existing held-load fallback. Retained branches are
included once, exactly as the junction counts them; sensitivity weights and
parallel rocking impedance do not become extra normal loads. No mechanical
port, energy return, circuit component or fitted physical constant is added.

At preparation, 65 designs cover zero to the derived maximum normal load:
two branches per string, the existing sqrt(2) bend limit, +100-cent master
tuning and the Standard open-string impedances. Every alternate tuning is
lower. Two uniform grids meet at the exact previous Standard design. During
rendering, only changed loads interpolate their coefficients; direct-form
input/output histories and all electrical states continue unchanged.
Second-order stability and unit DC gain are convex/linear constraints in
these coefficients and are tested across the complete range. The
[validation record](validation/piezo-load-2026-11-08.md) separates the analog
approximation error from the much smaller interpolation error. This remains
a one-way sensor observation approximation, not reciprocal saddle mechanics.
Local A/B review is pending; no listener preference or release is claimed.

## 2026-11-08 — remove the axial source's reduced-rate folds, 1.9.30 (local review candidate)

The source previously used its spatial quadrature stride as a temporal
sample interval, then spread the sampled difference over that interval.
The output band could remove reconstruction images but not already folded
source content. The source now evaluates at each host sample with the same
spatial cells, geometry, longitudinal ring and output band. No spectral
parameter was fitted or changed. The independent pure-sinusoid source test
fails before the correction and passes after it at 44.1, 48, 96 and 192 kHz.

This is a correction of that particular sample-rate reduction, not a claim
of complete nonlinear antialiasing: host-Nyquist quadratic alias and spatial
quadrature error remain. The [validation report](validation/axial-source-rate-2026-11-08.md)
separates those limits and the finite high-rate-reference measurement. The
owner requested a local candidate and A/B review; no listening verdict or
publication is claimed. CPU review is required because the source's spatial
scan now runs more often. A cached filtered line was not introduced: plucks
and contacts modify historical samples, making a write-only filtered copy
stale. No fully coupled axial physics was added.

## 2026-11-08 — one shared Newton unit for the axial source, 1.9.29 (local review candidate)

The physical-model audit found that the longitudinal force was divided by
the technique's inferred excursion, including Pick's 0.69 correction, then
observed by a body and piezo using one common force unit. A known Newton
recovered as 1.44928 Newtons under Pick and one under Finger/Thumb. The source
now divides by the common unit used by the piezo. The 0.69 factor remains an
explicit nonlinear-observer calibration; it no longer claims that a shared
bridge can carry different displacement units for different techniques.

The change leaves the transverse junction and the one-way longitudinal
approximation intact. `getLastBodyForceProbe` reports the actual radiation
inputs split into transverse and axial contributions. The existing bridge
power getters are documented as transverse-subsystem ledgers, not a complete
instrument energy proof. Independent Newton-source tests cover techniques,
rates, calibration floors and saddle moment arms. Prepared locally at the
owner's request for A/B review; no listening verdict or publication is claimed.

## 2026-11-07 — the pair is tuned on its loudness, and once, where the finger stops, 1.9.26 (measured; the weighting and the gestures decided under the owner's standing rule; an A/B/C set rendered, key unread)

**What was decided.** The owner asked again for the model to be reviewed
and every note checked for tuning. Four things changed in
`coupledPolarisationDetune`; `Docs/research/coupled-tuning-2026-11-07.md`
has the measurements.

1. Which member of a note's polarisation pair is tuned. 1.9.25 weighed the
   members by the energy left after three seconds, heard or not, so the
   jumbo's open E sustained 9 cents flat, DADGAD's D 12 flat and Open G's G
   15 sharp, and the dreadnought's low E attacked 7-12 cents flat around
   the 12th fret. That the weighting was wrong is settled by the oracle
   (`Tests/ModalTuningTests.cpp`, within 2 cents where it read −10 to +15).
   Which weighting replaces it is a choice between formulations: by each
   pole's total radiated energy (the squared residue of the pluck's wave,
   times the radiated fraction of its loss), or by its loudness over its
   life (that energy's power, to Stevens' 0.3, integrated over the decay).
   On the dreadnought's low E the first put attacks within 5 cents and the
   sustain 11-19 sharp; the second puts the attack 3-9 flat and the sustain
   4-5 sharp. Over the whole fretboard (2016 notes, eight presets) the
   settled pitch is beyond 5 cents on 99 notes under 1.9.25, 95 under the
   energy rule and 50 under the loudness rule, RMS 2.31, 2.65 and 1.92
   cents. The loudness rule ships on that measurement and under the
   owner's standing rule that the candidate wins unless they say otherwise;
   a tuner and a player read the sustain. The set was rendered: A 1.9.25, B total
   energy, C loudness, the low E's 10th-16th frets on the dreadnought,
   level-matched on RMS, the key written and unread
   (`acustra/listening-2026-11-07-coupled-tuning/` in the project files).
   If the owner chooses B, the weight in `coupledPolarisationDetune` and
   the oracle is `excitation * radiated`; if A, the pair was tuned to a
   member that is not heard and nothing here should go back.
2. A unison (the note meets a partial of another open string) is centred,
   not one member put on the pitch: its members trade energy and veer apart
   as the string is detuned, and no detune lands one alone. Settled by the
   oracle's own criterion.
3. The solve runs once per contact, at the pitch the finger stops: the
   fret and the slide the wheel holds when the string is struck or
   re-plucked. A later slide, a member bend, the vibrato and the fretting
   draw ride on that detune, as a player tunes where the finger lands and
   plays the rest by ear. Two readings were defensible: re-solve
   at the sounding pitch (1.9.25, exact landing for every gesture, 34-112
   determinant evaluations every 32-sample control period of a bend, which
   on a chord under the wheel overruns a 64-sample block) or tune at the
   contact (a slide or bend of a fifth after it lands where the far fret's
   detune differs from the near one's, typically under 2 cents, up to 10 by
   a body mode). The contact was chosen under the standing rule, because a
   note struck under a held wheel is the physical fret it lands on
   (testSlideAttackMatchesItsPhysicalFret), and because the same
   interval slid or bent then lands on the same delay (the Engine suite's
   bend-against-slide contract).
4. The tuning no longer depends on the sympathetic-strings switch: the
   switch takes the idle strings out of the junction and the mix, and the
   string stays tuned as the whole guitar's. Settled by the sympathetic
   test, whose on/off comparison must see only their sound.

**Kept.** The wolf at F3 (low E 13th fret, D string 3rd): the
energy-weighted centre leaves the fast member 14 cents flat and the long
one 10 sharp, which is what a wolf does; no detune lands both, and choosing
one was not done.

**Fixtures re-derived with their reasons beside them.** `ModalTuning`'s
weights and its dominant-pole bound on equal-energy unisons;
`ChorusRegression`'s references (E3's fifth partial now sits 4 cents under a
body mode and beats 2.6 dB at 2 Hz); `FingerLookahead`'s shift bound (3.5×
from 4.0×, the low E's fretted notes having moved 8-10 cents up);
`Engine`'s equal-tuning check exempts unison notes, whose late window reads
the long member, and its isolated settled-pitch bound for E3 on the low E
is 8 cents where the long member reads +6.9.

## 2026-11-07 — the release follows the string's compliance, and the treble shelf is per second on every string, 1.9.25 (measured; the shelf law adopted under the owner's standing rule, not yet heard)

**What was decided.** The owner asked for every playable note at two
velocities to be checked for outliers and for the model to be fixed where it
was wrong. Two things were.

1. The release amplitude kept a hand at a fixed distance from the bridge
   while the Finger easing and the knee moved it, so a stopped string was
   plucked as if it were more compliant than it is: +3 dB saddle force at the
   12th fret, +8 dB at the 18th under a Thumb. It now follows
   `F L p (1 - p) / T` against the open string's point. This is a correction
   of the model's own stated law, settled by the saddle-force measurement
   and in the direction of the Eastman E1D recordings' level against pitch
   (`Docs/research/fretboard-evenness-2026-11-07.md`). Not a by-ear choice.
2. The 1.9.15 shelf retention applied to the plain strings above MIDI 66 with
   an exponent of 0.65. Two laws were defensible: keep 1.9.15's, or keep each
   partial's lifetime in seconds on every string (exponent 1, `fretHighLoss`).
   The per-second law was adopted under the owner's standing rule that the
   candidate wins unless they say otherwise; it was not heard. At the 20th
   fret the per-trip loss is 0.32 of the open string's where 1.9.15 kept
   0.51. If the high notes read as too bright, this is the entry to revisit.

**What was checked and left.** The measured body's antiresonances (Dreadnought
C5/C#5, Parlor B3, Auditorium G#3/G#4), the B string's high-fret
inharmonicity, unison strings growing after one key-up, and the Pick's level
against pitch, which stays flatter than the picked recording and is open.

## 2026-11-06 — the finger's shifts: level by ear, and no two alike, 1.9.24 (level and variation both chosen by the owner by ear)

**What was decided.** The owner could not hear 1.9.23's slides. A set with
the slide at its level and at +12, +24 and +36 dB
(`listening-tests/acustra-2026-11-06-slide-level/` in the project files) drew
"between A and B": the arrival share goes from 0.002 to 0.004 (+6 dB). The
owner also heard the slides as one sample repeated, and asked for them to be
arbitrary and random, organic and natural. Each shift now draws its own:

- pressure, a force gain with a 5 dB spread whose mean power is the chosen
  level;
- pace (half an octave either way without lookahead; 55-100% of the window
  with it);
- settling time;
- with lookahead, the point along its path where the finger touches down
  (0-60%).

The friction also wanders along each slide with a 3 dB spread below 12 Hz.
The draws are made whatever Release Noise is, on their own sequence per
string, so a control does not shift the hand's later choices. Every spread
is authored. No measurement of fretting-hand pressure or shift timing during
shifts is available here.

**What it was tested with.** `listening-tests/acustra-2026-11-06-varied-slides/`:
the earlier legato phrase, and F2-G2 on the low E twelve times. A is 1.9.23
and B is 1.9.24, both with Finger Lookahead on, RMS matched within 0.03 dB.
The slide alone, isolated by a render at Release Noise 0, reads -60.7 dBFS
mean, SD 0.5 dB, over the twelve shifts in A. In B it reads -53.4 dBFS mean,
SD 6.3 dB.

**Verdict.** The level is the owner's choice by ear. The variation is B, chosen by the owner by ear on
the A/B set above (2026-11-06).

## 2026-11-06 — Finger Lookahead: the shift moves before the note, 1.9.23 (A–Z pair; B adopted under the owner's standing rule, not yet heard)

**What was decided.** The owner asked for more fret noise and finger
movement, allowing a switch that costs 50 ms of latency. The 1.9.13 shift
arrival starts at the pick's contact because a note-on is the first the
engine knows of where the hand goes. A player's hand moves before the note.
Finger Lookahead (FINGERS, off by default) holds every event back 50 ms. The
Performer shows each held note-on to the engine, together with the key-ups
due no later than it. The engine predicts the string the hand will take. If a
finger must leave a different fret on that string (held by a key being let
go, or lifted under 0.25 s ago), it lets go of the old note and slides there
by the 1.9.13 law: a 0.12 s shift at 0.15-1.2 m/s, inside the window. The path
is a minimum-jerk one (Flash and Hogan, J. Neurosci. 5(7), 1985), so the
finger rests at both ends and lands on the sample before the pluck. The
note-on then skips its own arrival. Chords, open strings and notes whose old
key is still held keep their timing and only move later by 50 ms. Keys mode
and connected (CC65/CC84) gestures are left alone.

**What it was tested with.** A legato line on the low and middle strings,
Dreadnought Steel, at the presets' 10% Release Noise and at 50%
(`listening-tests/acustra-2026-11-06-finger-lookahead/` in the project
files). A is 1.9.22. B is 1.9.23 with FINGERS on, aligned by dropping the
first 50 ms. RMS matched (B -0.02 dB). At 50% the slide sits about -45 dBFS,
about 18 dB under the old note's tail in the 50 ms before the next note.

**Verdict.** B, adopted under the owner's standing rule; not yet heard. With
FINGERS off, the eight demos and every test render bit for bit as 1.9.22.
`Acustra.FingerLookahead` checks the window, latency, that a shift-free
passage is the plain render 50 ms later, that the old finger lets go before
the next note, that the slide leads it and stays under it, and block-size
invariance.

## 2026-11-05 — explicit strum directions for small chords and held singles, 1.9.21 (a contract fix made on 2026-11-02 off 1.9.13, landed now)

After the owner's choice below, the owner asked for strumming to honor the
rear-panel keyswitches. The key audit found two canonical contract defects.
C0/C#0 did not turn a two-note Finger/Thumb chord into a directional sweep,
although the guide says a direction key makes every chord a strum. F#0 also
struck a single held Finger/Thumb string downward. Explicit gestures now
override those automatic technique rules, including the offline
automatic-picking switch. Ordinary Finger/Thumb single notes retain their
existing palmward pluck. Neither change is a by-ear parameter choice.

Separately, the Rack wrapper processed new MIDI/CV strikes before C0/C#0/D0
at the same frame. Leaving Keys mode could therefore silently fret the new
note instead of sounding it. The adapter repairs that ordering; sustain's
relative release ordering is retained, and the rear legend gains the F0/F#0
strum keys.

**Provenance.** This was that branch's 1.9.15
(`codex/keyswitch-strumming-20261102`, `5a93004`), built into Rack 1.9.15d2
and checked in Recon, but it never reached main, whose own 1.9.14 to 1.9.19
followed. It is replayed onto 1.9.20 unchanged; the Gather Chords strum test
1.9.17 added passes beside its own. [Validation](validation/keyswitch-strumming-2026-11-02.md)
records the baseline failure witnesses on 1.9.13, the exact scope and the
checks then.

## 2026-11-05 — exact pad corner and a clearer winding arrival, 1.9.20 (B chosen by the owner on 2026-11-02, off 1.9.13; landed now)

The user requested another researched iteration with fret noise and an
upper-register improvement. The soft-contact investigation found a numerical
error: two zero-phase passes at `b^sqrt(2)` do not retain the original
one-pass half-power corner. The new pole solves that sampled response exactly,
including Thumb's inverse reference. This is a mathematical correction, not
a listening verdict. It leaves the fitted contact geometry and string losses
alone. In the paired review on 1.9.13, soft upper Finger/Thumb notes gain a
median 0.38/0.34 dB in H2–H6/H1; Pick notes are byte-identical. This does not
close the documented snap/mellow gap.

Only the brief position-shift arrival gains four times its former force
(+12.04 dB), an authored balance for the existing 10% Release Noise preset
setting. No absolute squeak level is claimed from the literature. In the
48 kHz Pick barre review on 1.9.13 the arrival-window null rises from -52.65
to -40.60 dB relative to the phrase; continuous slides, key-up brushes and
ineligible contacts keep their existing behavior.

**Chosen.** B, by the owner, who reported little audible difference. The
listening page exaggerated the treatment 16 times; that treatment stays out of
the engine, which keeps the changes above as measured. The native and
RMS-matched A/B renders are retained outside Git, with a separate
unread-by-design letter key.

**Provenance.** This was `codex/fret-upper-20261102`'s 1.9.14 (`33470e8`),
built into Rack 1.9.15d2, but it never reached main. It is replayed onto
1.9.19 unchanged: the figures above were measured on 1.9.13, before the
string stretch and 1.9.15's shelf retention; on 1.9.20 the contracts
`Acustra.PadReleaseCorner` and `Acustra.ShiftArrivalAudibility` pass.
[Research and protocol](research/fret-upper-refinement-2026-11-02.md) and
[validation](validation/fret-upper-refinement-2026-11-02.md) record the exact
scope, remaining limits and checks. Neither blanket treble EQ nor extra
constant damping was adopted.

## 2026-11-03 — the Finger's pluck-point easing applies to every string, 1.9.19 (A–Z pair; B taken on the owner's word, not yet heard)

**What was addressed.** 1.9.15 eased a Finger pluck's speaking length toward the
4th fret's past that fret (exponent 0.35) on the G, B and E strings only, to
keep the pluck off the third harmonic's null. The same geometry holds on the
low E, A and D: with the hand 149 mm from the bridge, the nominal point at
frets 12, 16 and 20 is 0.322, 0.333 and 0.340 of the speaking length there and
0.300, 0.307 and 0.314 on the eased strings. A review of the string code found
the gate (`stringIndex >= 3`) is by string, not by geometry.

**Letters.** A: 1.9.18. B: the easing without the string gate. Dreadnought
Steel (Finger) through the engine, three runs of every second fret from the 5th
to the 19th on the D, A and low E strings, level-matched on whole-file RMS
(B trimmed −0.27 dB). Frets 0-4 and the G, B and E strings render the same
bytes in both.

**What the measurement said.** It did not support the premise. Over 12 takes of
every note at frets 12-19 (mean level re H1): the low E's third harmonic is
unchanged (−26.1 dB), the A's falls 2.1 dB and the D's 2.7 dB; the second
harmonic rises 1.4-1.5 dB, the fourth falls 0.8-3.6 dB and the sixth rises
2.2-3.0 dB. At frets 5-11 the third harmonic rises 0.8-2.3 dB. The nominal
point is only part of the comb: each take draws its own point (±0.02) and the
finger's width and the normal-plane projection also shape the harmonics.

**Chosen.** B, taken on the owner's word after being shown the measurement and
before anyone listened. It is the last commit of the round so that it can be
reverted alone. If a listener finds the upper frets of the low strings hollower
or nasal, revert it.

## 2026-11-03 — the string stretch's cell sums go four at a time, 1.9.16 (numerical optimization; measured)

**What was addressed.** After 1.9.14, `renderStringAxialForce` was 17.5% of the
instructions of a Jumbo Steel Pick render, the largest single function after
the engine's own `process`. Its cell loop reads and squares four cells per
step where the compiler has 4-wide vectors (x86-64 GCC and Clang) and keeps
the one-at-a-time loop for the rest of the cells and for other targets. Each
cell's reads and slope are the same arithmetic; only the order the squares
are added in changes (four partial sums joined last).

**Validation.** All eight preset demos against 1.9.15 differ by at most
8.3e-7, 24-bit quantisation noise, −115 to −121 dB re signal. Nobody
listened; the residual is the evidence. `Acustra.StringAxialForce` and the
unit, audio and perf tiers pass. Cost and method in
[the CPU report](benchmarks/cpu-optimization-2026-11-03.md).

## 2026-11-02 — high-register round-trip shelf retention and finger pluck geometry, 1.9.15

**What was addressed.** User reports of a "plastic" sound in higher registers
(frets 5–20 on the plain treble strings, MIDI 69–84). Inspection against the
archtop and flat-top reference corpora (`train.json`, `validation.json`, and
`flattop.json`) identified two compounding physical causes in the upper
register:

1. **Per-round-trip `highLoss` over-damping above the open-string treble
   register (`configureVoice` and `captureTail`).** The one-pole loop shelf
   loss (`baseHighLoss`) is applied once per waveguide round trip. On open
   strings ($f_0 \le 330\text{ Hz}$), the round-trip rate is at most 330 trips/s.
   When a plain treble string (`stringIndex >= 3`) is stopped above `MIDI 66`
   ($f_0 > 370\text{ Hz}$, up to $1319\text{ Hz}$ at `MIDI 84`), the round-trip
   rate increases by up to $3.56\times$, multiplying the per-second upper-partial
   damping rate (`dB/s`) by the shortened period and stripping harmonics
   $H_3\text{--}H_{10}$ into a dull, synthetic fundamental after onset. Scaling
   the per-round-trip retention by $\exp_2(-0.65 (m - 66)/12)$ above `MIDI 66`
   keeps upper-partial decay aligned with the recordings while leaving all open
   strings and low/mid notes (`MIDI <= 66`) bit-identical.
2. **Upper-fret `Finger` pluck point trapped on the $1/3$ ($H_3$) comb-filter
   null (`initialisePluck`).** Dividing the open-string finger distance from
   the bridge ($149\text{ mm}$ at default `pluckPosition = 0.28`) by a short
   high-fret speaking length ($204\text{--}485\text{ mm}$ on frets 5–20) pushed
   `basePosition` to $0.31\text{--}0.73$, which the `[0.25, 0.36]` hyperbolic
   knee and the normal-plane frame projection (`1.07–1.14x`) mapped onto
   $0.32\text{--}0.39$ of the speaking length—directly across the $1/3$ ($0.333$)
   third-harmonic node, hollowing out $H_3$ by 14–22 dB relative to the real
   recordings and compressing `pluckPosition` travel on high frets. Pivoting
   the effective length for `Finger` on plain treble strings at the 4th fret
   ($2^{-4/12} L_0$) with exponent $0.35$ keeps frets 0–4 bit-identical while
   holding high-register `Finger` strokes clear of the $H_3$ comb null.

| Split | Metric | Baseline | Candidate | Change |
| --- | --- | --- | --- | --- |
| `train.json` | Full score / High (`MIDI >= 71`) | 7.4537 / 6.9850 | 7.3832 / 6.7730 | −0.0705 (−0.95%) / −0.2121 (−3.04%) |
| `validation.json` | Full score / High (`MIDI >= 71`) | 7.3125 / 6.3835 | 7.2513 / 6.1911 | −0.0612 (−0.84%) / −0.1924 (−3.01%) |
| `flattop.json` | Full score / High (`MIDI >= 71`) | 7.2346 / 7.9127 | 7.1097 / 7.5778 | −0.1249 (−1.73%) / −0.3349 (−4.23%) |

**Letters.** A: shipping baseline. B: 1.9.15 candidate. High-register phrase
(frets 5–20: A4, C5, E5, G5, A5, B5, C6 solo notes followed by a high-register
arpeggio over A2) rendered at 48 kHz in 256-frame blocks across `Dreadnought
Steel` (Spruce / Finger), `Parlor Steel Fingerstyle` (Mahogany / Finger), and
`Jumbo Steel Pick` (Spruce / Pick), level-matched on whole-file RMS. Chosen: B.

## 2026-11-02 — the string's own stretch presses on the saddle, 1.9.14 (A–Z set; C adopted under the owner's standing rule, not yet heard)

**Why.** The "plastic" high notes of the 2026-11-01 entry below. The
research for it (the project document "Acustra high notes: research for the
fix") found the string's longitudinal motion the strongest lead: it puts
energy between the partials in a loud note's first milliseconds, where the
engine is 10-25 dB short, and its lines fall between the plain strings'
partials. The owner asked to implement it and test the options by ear.

**What was decided.** Bank's one-way axial force (Bank and Sujbert, JASA
117, 2005; Bank's thesis, 2006, Sec. 3.3). The tension is
tau = EA xi_x + beta y_x^2, beta = (EA - T)/2, and the force at the saddle
is a ring of the longitudinal round trip driven by (beta / c_l) dF/dt, F the
integral of y_x^2 over both planes and the unfolded round trip at retarded
times (each point's direct path to the saddle and its path by way of the
nut). The ring's delay comes from the engine's own E, A and mu; it loses the
string's loss angle per trip (Pate's dislocation loss plus the bending
loss, without winding friction, after Woodhouse 2017). It reaches the
measured body's normal force, the saddle's rocking and the piezo through the
12-degree break angle the squeak observer already used; the strings do not
feel it, and the attack-pitch surrogate stays as it was. F is sampled four
times per period of 5 kHz or of the first longitudinal mode, whichever is
lower (a convention after DAFx-26), on cells a sample stride wide, and
re-referenced whenever a pluck or reset writes a new shape into the line, so
a shape the hand held still launches nothing, and whenever a new fret or
excursion scale rescales the whole stretch at once. The force leaves through
an eighth-order Butterworth at twice that cut-off, the sums of two partials
under it, so the strided read's images, the strongest an octave above, fall
48 dB down.

**Checks.** `Acustra.StringAxialForce`: in the slow limit the stretch is
the Kirchhoff-Carrier tension computed independently from displacementAt at
100 points per sample (mean 3.5% under it, swing 3.2% under, correlation
0.977); at 2 f0 and 4 f0 the waves keep the uniform tension within 0.2 dB
and 10 degrees, and at 11 f0 and 12 f0, beside the first longitudinal mode,
they stand 22-24 dB over it; the ring's first mode is sqrt(EA/mu)/2L exactly
at frets 0, 5 and 12 and loses pi eta per trip within 1%. With the force off
the engine renders bit-identical to 1.9.13. The first build broke five
engine checks, each traced to the force against it switched off. A
re-prepared engine no longer played exactly as a new one: a string's line
was read in the last performance's excursion units until its first pluck,
and reset now takes them from the technique. E3's top band at 0.2 s stood
30 dB over the string's own, and a tuning switched under a chord ticked
4.1 dB over its steady sound at 44.1 kHz against a 2 dB bound: the strided
read's images rung on by the ring's upper modes, and a fret change stepping
the whole stretch. After the band and the re-reference above they read as
with the force off (-63.6 against -63.6 dB, 0.25 against 0.17 dB). Pick's
E3 H5 on the chorus check beat 1.15 dB against a 1 dB bound; it now beats
0.96 dB, 0.76 without the force. H1's decay spread across rates reached
0.20% on MIDI 80-84 against a 0.1% bound, because the saddle there also
carries the force's lines beside H1, 46 dB under it, at a phase that differs
by up to 20 degrees between rates; that check measures the loop, and now
leaves the force out as it leaves out the bridge and the sympathetic
strings.

**Letters.** A: 1.9.13 shipping. B: the stretch as a uniform tension, acting
at once along the string, with no longitudinal resonance. C: the stretch
carried by the longitudinal waves. D: C with the bending loss at the
recordings' measured 0.006 plain and 0.10 wound, in place of the 0.0023 and
0.0175 chosen by ear (Set 14, 2026-09-28; 2026-10-10), which also speeds the
upper partials' decay. A top-E melody, frets 5-15, loud (velocity 110) then
soft (50), Jumbo Steel Pick, 48 kHz, whole-file RMS match (trims B -0.160,
C -0.160, D -0.098 dB). Null against A: B -31.3 dB, C -26.0 dB, D -21.7 dB;
over each note's first 50 ms C's added sound sits 19.9 dB under the note
loud and 30.4 dB soft.

**Measured.** Isolated Jumbo Steel Pick notes, velocity 30-120, energy at
2.3-12 kHz between the partials over a note's first 40 ms: from F#4 to C6 it
grows 0.9-1.4 dB per dB of note level under C, against A's 0.9-1.1 and the
Shinyguitar recordings' 2.4-6; at velocity 120 it sits 24-31 dB under the
energy on the partials (A 29-33 dB, recordings 4.5-13.4 dB). C closes
0.8-6.4 dB of the gap, most at F#4 and C5, and leaves 14-23 dB of it. The
force takes no energy from the transverse waves, so the strings decay as in
A.

**Chosen.** C, under the owner's standing rule that the candidate wins; the
owner has not heard it. The set is outside the repository
(`acustra/listening-tests/2026-11-02-string-stretch/` in the project files).

**What it licensed.** The mechanism at the level its authored break angle
gives. The 2026-09-04 entry found no published break angle for a measured
instrument, and the force scales with its sine: 8 degrees would be 3.5 dB
less, 20 degrees 4.3 dB more. A measured angle, or a tap test of a
steel-string top at the saddle, normal and along the strings, replaces it.
B and D remain the owner's choices; D would reopen the 2026-09-28 bending
loss.

**How it differs from the 2026-09-04 prototype.** That fed the quasi-static
tension into the two-way junction, where the strings felt it; it stood
8.3 dB under the low E's own junction force and broke five engine
regressions. This force goes one way, into the body, carries the
longitudinal resonance whose absence Woodhouse (2004) doubted the
quasi-static approximation for, and passes the engine suites.

**CPU.** About 55% more over the eight demos (wall clock, 48 kHz, 256-sample
blocks, a shared 4-core Xeon at 2.1 GHz: 0.08-0.11 times realtime against
1.9.13's 0.05-0.07; 1.39-1.84 per demo, each the median of five alternated
runs of three). The build before the output band measured about 45%. A
first build doubled it; reading the first wave of each cell on whole samples
took 28% of the force's instructions off. Cells wide enough to see the slope
only to 5 kHz would have cut it further but left the slow-limit stretch 9%
under the Kirchhoff-Carrier tension, against 3.5%, and were not taken.

## 2026-11-01 — strum keys F0 and F#0, and Keys mode, 1.9.13

**Why.** A user reported that strumming did not work. It did, but only for
notes that land on one sample (a sequencer's chord) or that CHORDS gathers
at 30 ms of latency, which the Rack Extension cannot offer; and under Finger
a three- or four-note chord is plucked together by design. A chord played
on a keyboard arrives a few milliseconds apart, so it was plucked note by
note, which reads as strumming that does not work.

**What was decided.** Two keyswitches above the existing four: F0 (29)
strums every key held on its channel downward, F#0 (30) upward, at the strum
key's velocity, through the same planned-shape, sweep, scatter and muted-
string path a sequenced chord takes, with the direction forced as C0/C#0
force it, so Finger strums too. E0 (28) is skipped: it is the Rack
Extension's hammer-on cue. The first strum key latches Keys mode
(`Performer::StrokeMode::Keys`), in which a key only frets its string and
sounds at the next strum key: without it a live chord would sound once when
pressed and again at the strum. A key still sounding is struck again where
it is and keeps one owner. C0, C#0, D0, reset and prepare leave Keys mode;
All Notes Off and All Sound Off forget the held keys. No parameter and no
saved state, as with the other keyswitches. `Acustra.StrumDirection` checks
direction, silence in Keys mode, ownership after re-strums, a strum key on
its chord's own sample, D0 and reset.

Considered and not done: Gather Chords on by default (30 ms of latency on
every note, and still nothing in Reason); reading a spread chord's arrival
order as a direction (rejected 2026-10-12).

## 2026-11-01 — a finger slides along the winding into a new fret, 1.9.13 (A–Z set; C adopted under the owner's standing rule, not yet heard)

**What was decided.** The same user found chord changes sterile without
finger-slide sound. The engine had the sliding-finger contact (2026-10-11),
but only for a held note's continuous slide. Now a note that takes a wound
string at a different fret from the one a finger held there, still down or
released under 0.25 s ago, starts the finger the last stretch short of its
fret and lets it decelerate in (15 ms time constant) at the speed of a
0.12 s shift (0.15-1.2 m/s), through the same contact law. It begins at
the pick's contact: the note-on is the first the engine knows of where the
hand goes, and the contact re-primes the string. All three figures are
authored, not measured.

**Letters.** A: 1.9.12 shipping. B: the arrival at the restrained slide's
force (8% of the key-up brush). C: the arrival at the key-up brush's own
force share, 0.0005, the same pad on the same wraps; the held slide keeps
its restrained level. Barre chords F-G-A-G-F and a shifting line on the A
and D strings, Dreadnought Steel, Release Noise 50% on every letter (the
presets load at 10%), 48 kHz, whole-file RMS match (trims 0.000 dB). Null
against A: B -61.3 dB, C -39.3 dB; over the chord changes B sits about 57 dB
and C about 34 dB under the chord.

**Chosen.** C, under the owner's standing rule that the candidate wins; the
owner has not heard it. The set is outside the repository
(`acustra/listening-tests/2026-11-01-finger-shift/` in the project files).

**What it licensed.** The arrival and its force share only. Release Noise's
10% preset level and the held slide's level are unchanged.

## 2026-11-01 — high notes "a bit plastic": nothing shipped

The same user heard the higher register as less natural than the lower,
helped by reverb. That matches the measured gap in README Known gaps: the
recordings snap and then mellow, while the engine's upper partials die at
about 35% of the recorded rate, and the attack transient (2.3-12 kHz energy
between the harmonics, 10-25 dB over the engine's in the first 15 ms on mid
and high notes) is missing. The bending loss that would close the decay
was rejected on 2026-09-28 because the attack lacks that transient (see
"snap then mellow" below),
so under the A–Z limit neither half ships alone. No change was made.

## 2026-10-31 — a re-plucked string's old wave retires once it is gone, 1.9.12 (A–Z set; adopted under the owner's standing rule, not yet heard)

**What was decided.** Whether to retire the retained tail, the old wave a
re-pluck leaves on the string, by a rule that does not depend on the bridge.
It carries a 10 ms T60 from its capture, so 80 ms after a contact, legato or
re-pluck arrival last fed it, it is 480 dB down; what kept it above the quiet
threshold (2e-7 for 80 ms) was the bridge moving under its port. In
continuous playing no tail retired, and tails ran on 21-49% of
string-samples (`Docs/benchmarks/cpu-optimization-2026-10-30.md`, Not done).

**Letters.** A: 1.9.11 shipping. B: the tail also retires eight of its T60s
after it was last fed, Aculele 0.4.31's rule (`finishVoice`). The
`01-dreadnought-steel` and `05-palm-muted-steel-pick` demos at 48 kHz;
whole-file RMS match, B trimmed by -0.050 and -0.071 dB. Null A-B -37.1 and
-33.6 dB re A's RMS; over all eight demos -34 to -49 dB.

**Chosen.** B, under the owner's standing rule that the candidate wins; the
owner has not heard it. The set is outside the repository
(`acustra/listening-tests/2026-10-31-tail-retirement/` in the project files).

**What it licensed.** The rule only. 71.83 G to 67.49 G instructions
(callgrind, all eight demos at 48 kHz, -6.0%). `Acustra.Release`'s CC2
hand-back check now holds the tail fed while the 15 ms hand follower settles
(about 0.2 s, longer than an unfed tail lives), as a contact would.

## 2026-10-30 — a pad lets go smoothly, 1.9.11 (measured; adopted under the owner's standing rule, not yet heard)

**What was measured.** Soft Finger and Thumb notes were nearly as bright as
loud ones. From velocity 12 to 127 the brightness of C4-A5
(`Tools/compare_reference_takes.py`'s measure, median of 13 notes) rose
2.0 dB on Dreadnought Steel with Finger, 5.3 dB with Thumb and 0.6 dB on
Mahogany Steel Thumb, where the reference bank's picked flat-top rises
14.5 dB. On Mahogany Steel Thumb a velocity-16 note's 2.5-6 kHz share over
its first 30-330 ms stood 1.5-5.1 dB over velocity 32's from E2 to E5
(README, Known gaps).

**What changed.** Two things, both for the pad only; the plectrum keeps its
one-pass slip, which its fitted release share was built on.

- The release runs up the line's period and back down at the pole for
  tau/sqrt(2) (`applyPadRelease`): zero phase, the same half-power point as
  the one-pass slip and a second-order fall above it, for flesh that
  unloads smoothly rather than an edge that slips.
- The bridge sample is brought back to rest by a raised cosine with the
  slip kernel's own variance (half-width 3.9 tau), not by shifting the
  whole line. With the shift, the second-order release darkened C4-A5 only
  to 4.2, 8.0 and 5.0 dB and made soft low Finger notes brighter in
  H5-H12: `Acustra.Engine`'s velocity-16 to 112 rise fell from 3.6 and
  6.1 dB to 2.9 and 2.3 on E2 and A2, under its 3 dB floor. With the
  cosine it reads 4.3 and 5.0, and every other probed note rises more than
  under 1.9.10 (C5 6.3 against 2.1, F#5 7.0 against 0.8). A cusp-shaped
  correction, the slip's own two-sided kernel, filled the pluck's nulls
  instead (A2's H6 +21 dB at velocity 12) and was dropped.

| Velocity 12 to 127 | C4-A5, 1.9.10 | C4-A5, 1.9.11 | E2-B3, 1.9.10 | E2-B3, 1.9.11 |
| --- | --- | --- | --- | --- |
| Dreadnought Steel, Finger | 2.0 dB | 6.9 dB | 5.9 dB | 9.7 dB |
| Dreadnought Steel, Thumb | 5.3 dB | 9.9 dB | 6.4 dB | 11.0 dB |
| Mahogany Steel Thumb | 0.6 dB | 7.9 dB | 2.9 dB | 10.2 dB |

Velocity-12 notes darken by 2.5-8.7 dB and fall at most 0.4 dB in level;
velocity-127 notes move under 1 dB. Each probed note's share above 5 kHz
over its first 10-90 ms still falls as velocity falls. The returning treble
mostly goes: from velocity 32 to 16 on Mahogany Steel Thumb, E2's 2.5-6 kHz
share now rises 2.4 dB and A2 to E5's falls 0.8-2.1 dB.

**What was rejected.** Aculele 0.4.35's form: the release smoothed over the
loop's whole period, past the line's end, with the loop's sections warmed
to carry their part. It darkened soft notes over C4-A5 further (16.7, 19.9
and 19.2 dB), but the released string then moved at the bridge on the first
sample. The bridge, never loaded by the held string, took that as a blow:
soft E2-D3 rang 12-26 dB brighter above 5 kHz than 1.9.10 and brighter than
loud ones, on Finger and Thumb alike. Without a held load on the bridge
before release, that form does not ship.

**Chosen.** B, under the owner's standing rule that the candidate wins
unless they say otherwise; the owner has not listened yet. The A/B set is in
the project files under
`acustra/listening-tests/2026-10-30-soft-high-notes/`.

**What it licensed.** The second-order pad release over the line and the
rest restored over the slip's own width. It does not license tuning the
pad's release time toward the bank's rise, which is a plectrum's.

## 2026-10-30 — a plectrum lets go at a smaller excursion, 1.9.10

**What was measured.** A hard picked note started sharper than picked
strings do. Through `Tools/compare_reference_takes.py --beating`, a
velocity-112 note on Jumbo Steel Pick rose 7.3 cents at its onset (6.4
under Pick on Dreadnought Steel, 2.8 under Finger and Thumb), where the
reference bank's picked flat-top rises 0.3, 1.2, 1.8 and 3.1 cents in its
four layers and the archtop recordings 4.1. The attack glide's excursion
scale was fitted with the Finger's stroke; the plectrum releases the string
at a smaller excursion. Read at 0.69 of it for the Pick, the same note
starts 3.4 cents sharp, and velocities 50 and 80 rise 0.3 and 1.0. The
release speed keeps the full scale, because the Pick release's share was
fitted on it. This is a measurement match, not a choice by ear; an A/B
pair (A 1.9.9, B 1.9.10, Jumbo Steel Pick at velocity 118) went to the
owner with its key.

**Why it was held once.** Two checks failed at 0.69, and both were
readings, not the mechanism. `Acustra.Engine`'s plectrum check read each
partial with one coherent DFT across 80-250 ms. A gliding partial's phase
runs through that window, so the release's brightening over a release from
rest read +2.45, -0.13, -0.52 and +0.93 dB at excursion scales 1.0, 0.85,
0.69 and 0.5. Power summed over 2048-sample Hann frames reads +0.61,
+0.51, +0.42 and +0.42: the glide barely touches the release's
brightening, and the 2 dB margin the check held belonged to the coherent
reading. The check now sums frames and asks that the release add
brightness, which its comment always said. `Acustra.PickRoughness` took
`changes[6]` of twelve as the median; that is the seventh value, which
moved from -0.54 to -0.50 dB against a -0.5 bound. The median of twelve,
the mean of the sixth and seventh, moves from -0.76 to -0.73.

**What it licensed.** The Pick's attack pitch only. Finger and Thumb
renders are bit-identical to 1.9.9.

## 2026-10-30 — the string's two planes 0.75 cent apart, chosen by ear, 1.9.9

**What was asked.** Aculele parted its strings' planes by 2 cents on
2026-10-29, chosen by ear, because real ukuleles' partials 2-4 swell and
fade more often than the model's. The same reading of the reference bank's
Shinyguitar (`Tools/compare_reference_takes.py --beating`, 16 roots E2 to
C6 in four layers) finds partials 2-4 spanning more than 6 dB over a
quadratic decay in 3-9%, 12-22% and 9-28% of notes. Jumbo Steel Pick and
Dreadnought Steel (1.9.7, velocity 80) do in 0%, 0% and 0-6%: in Acustra
only the bridge parts the planes.

| Normal plane | Jumbo Steel Pick H2/H3/H4 | Dreadnought Steel H2/H3/H4 | Jumbo onset glide |
| --- | --- | --- | --- |
| Shinyguitar, four layers | 3-9 / 12-22 / 9-28 | | +0.3 to +3.1 cents |
| 1.9.7, unsplit | 0 / 0 / 6 | 0 / 0 / 0 | +3.5 |
| 0.5 cent lower | 0 / 0 / 6 | 0 / 6 / 6 | +2.9 |
| 0.75 cent lower | 0 / 6 / 31 | 6 / 19 / 25 | +3.2 |
| 1 cent lower | 12 / 25 / 31 | 19 / 19 / 44 | +2.8 |
| 1 cent higher | 0 / 6 / 31 | | +4.4 |

Each row is one render of the 16 roots; one note is 6%. The 0.75 cent
and 1 cent lower rows are the engine with the split built in, the others
the same split through a comparison build. The parallel plane lasts and the
tuning follows it, so the normal plane takes the split, and lower brings
the onset glide toward the recordings'.

**Why it was held.** The split at 0.75 cent fails unit suites written
to forbid what it does. `ChorusRegression` guards against an
upper partial's beating envelope, from the pre-polish chorus defect.
`ModalTuning`, `PitchGeometryCache` and the equal-tuning checks hold each
plane to the requested pitch: the split put the loaded E2's late mode
1.7 cents and the D string's 5th fret 3.4 cents off. A blind listener
heard the 2026-09-30 per-plane retuning as detuned (above). It also lifts
Jumbo Steel Pick's notes from C4 up by 2-4 dB over their first seconds:
at one pitch the two planes' paths partly cancel at the microphone, and
the split turns that into a slow beat. The A-Z limit lets a listening test
choose between defensible candidates. It does not let one loosen those
contracts. Retiring them is the owner's call.

**The letters, for that call.** E3, A3, D4, G4 and B4 held 2.3 s each at
velocity 84, then an open E major chord held 4.5 s, through Dreadnought
Steel and Jumbo Steel Pick with `AcustraRenderEventList`, 48 kHz in
256-frame blocks with the same seeds. A is 1.9.7 (`99d19a8`); B parts the
planes by 0.75 cent. B was matched to A on whole-file RMS, −0.19 dB
(Dreadnought) and −1.20 dB (Jumbo). The set is in the project files
(`acustra/listening-tests/2026-10-30-realism/2-string-planes/`), with
its key.

**The verdict.** The owner chose B by ear ("B is better", 2026-10-30), which
licensed reworking the guards that forbid the split. 1.9.9 ships it as a
pure delay on the normal plane, 0.75 cent of its period on top of the tuned
loop (`normalPlaneLagPeriods`), and the coupled pair's common tuning
(`coupledPolarisationDetune`) now centres the pair with that lag in it.
Through the same `--beating` reading, Jumbo Steel Pick's H2-H4 beat in
0 / 12 / 31% of notes and Dreadnought Steel's in 0 / 19 / 25%, against the
listened B's 0 / 6 / 31 and 6 / 19 / 25. What changed in the tests, each
with its reason beside it:

- `ChorusRegression` keeps E3's H5, which the split beats at 0.36 Hz, too
  slowly to show in its window, so it still catches a per-plane end-delay
  chorus. Open G's H8, beating at 0.68 Hz, 8-11 dB across the window, by
  design, is retired.
- `ModalTuning` checks the normal plane is the longer one in place of one
  shared length, and seeds its root search at +-1 cent too: the fifth
  fixture's fourth member sat between the old seeds. Every fixture's
  centre stays within 2 cents.
- `PitchGeometryCache` compares the resting reference with the parallel
  plane, which carries no split.
- `Engine`: the steady-pitch window reads the normal plane's early sustain,
  0.73-0.75 cent flatter on every note, and is judged against the request
  less the split. The A string's 5th fret joins open G as an unresolved pair
  whose FFT peak (+4.2 cents) lies outside its poles (centre -1.9, strongest
  -0.2), which `ModalTuning` checks. Finger velocity articulation at the
  fixed observer keeps its 3 dB on six notes; C5 and F#5 fell to 2.10 and
  0.79 dB and keep only their centroid rise.

**What it cost.** That last one is audible. In unison the two planes' upper
partials partly cancel at the microphones, more on soft strokes, and parted
they drift out of it, so soft notes come out brighter. From velocity 20 to
112 over the 16 roots, Parlor Steel Fingerstyle now brightens 1.9 dB against
3.4 (1.5 against 2.3 from C5 up), and Jumbo Steel Pick 5.9 against 5.6. The
listening set played velocity 84 only, so this was not part of what the
owner heard. Velocity brightness was already short of the recordings (Known
gaps).

## 2026-10-30 — a plectrum lands a little differently every time, 1.9.7

**What was decided.** How far the Pick lands from its place from one pluck
to the next. Acustra's ±0.02 of the string came from the archtop's three
takes per note (2026-09-30 and before). Once the coherent hand holds the
string, 0.30 of it is the pluck's own draw and 0.70 the hand's slow drift.
The embedded reference bank holds Karoryfer's Shinyguitar, a picked
flat-top with four round robins of every third semitone in four velocity
layers. `Tools/compare_reference_takes.py` reads it as Aculele's
`compare_sample_packs.py --takes` reads the ukulele packs (Aculele's
decision log, 2026-10-29): once each take's level and tilt are taken out, a
note's partials scatter 1.70, 1.92, 1.85 and 2.93 dB from take to take in
the four layers, E2 to C6. A force or a release angle moves every partial
together; only a moving pluck point scatters them one by one. The same
notes through Jumbo Steel Pick (velocity 80, four takes, 4 s apart)
scattered 1.56 dB, through Dreadnought Steel's Finger 2.03 dB. A pick meets
the string near the bridge, where a shift moves the comb least.

| Jumbo Steel Pick | level SD | brightness SD | tilt SD | comb scatter |
| --- | --- | --- | --- | --- |
| Shinyguitar, four layers | 0.48-0.92 | 1.24-1.86 | 0.51-0.83 | 1.70-2.93 |
| 1.9.6, ±0.02 | 0.92 | 1.04 | 0.67 | 1.56 |
| ±0.03 | 1.00 | 1.40 | 0.84 | 1.93 |
| ±0.04 | 1.18 | 1.64 | 0.95 | 2.24 |
| ±0.06 | 1.28 | 1.18 | 1.07 | 2.46 |

Halving the ±1 dB force residual, or removing it, changed none of these by
more than 0.06 dB: the level spread is the pluck point's too.

**The letters.** A phrase of notes 300 ms apart, velocity 88: B3 eight times,
E4 E4 G4 G4 A4 A4 B4 B4 twice, E2 four times and E3 four times, through
Jumbo Steel Pick and through Piezo Stage Steel, each rendered with
`AcustraRenderEventList` at 48 kHz in 256-frame blocks with the same seeds.
B was matched to A on whole-file RMS: −0.02 dB (Jumbo) and −0.01 dB (Piezo
Stage).

- A: the shipping engine, `2244ae8` (1.9.6).
- B: the Pick's spread ±0.03.

**What was chosen.** B, under the owner's standing rule to accept
candidates over the baseline, and because it is the spread whose scatter
lies inside every layer's. The owner has not heard the set; the key is
kept with it in the project files (`acustra/listening-tests/2026-10-30-realism/`).

**What it licensed.** `takeSpread` = 0.03 under Pick in
`AcustraEngine::initialisePluck`; Finger and Thumb keep 0.02. The suite
caught one defect on the way: an explicit MPE CC74 point took the Pick's
spread, so CC74 no longer named one point under every technique; the
explicit point keeps 0.02. Two fixtures that read one seed's draw were
rewritten as what they meant. `PickingChangesTheContact` compared held
displacements, which sat 0.01% apart at velocity 0.9 once the draw moved;
it now compares held force, displacement over `p (1 - p)`, the engine's own
compliance law. `PiezoClipAliasing` drove the full chain at fixed
multiples chosen above the 1.9.6 strum's first clip; the wider draw lowered
that strum's peak and put its 44.1 kHz threshold at 1.354, over the list's
1.35, so the drives are now the same 27-43% and 36-56% past the measured
threshold. `PhysicalHandGeometry` reads the Pick's drift from 0.03.

**What it did not close.** Nothing measures a finger's or a thumb's spread
on a steel string, and the bank's centroid spread (README, Known gaps) is
not this measure.

## 2026-10-29 — the thumb lets go as the Finger's pad does, 1.9.5

**What was decided.** Whether Acustra takes Aculele 0.4.27's thumb law
(that repository's `Docs/decisions.md`, 2026-10-29). 1.6.3 scaled the
release edge by `1/v` when the force went from `v²` to `v` (2026-10-22,
below). The Finger also scales it by the force's power `0.6165625`, so its
radius goes as `v^0.233` and its contact time as `v^-0.767`. The Thumb kept
the `1/v` alone, and its contact time went as `1/v²`. On Mahogany Steel Thumb
a velocity-16 A2 let go over 928 samples, two of its periods, against 13.6
at velocity 127. The slip that follows is shifted so the line starts at
rest, in a loop up to 13% longer than the line, and that shift put back the
treble the slow release had taken. The A2's 2.5-6 kHz share over its first
5-155 ms fell 8.5 dB from velocity 127 to 80, then rose 5.0 dB again to 48.
Over E2-E5 on that preset, every note fell 4-11 dB to velocity 64-96 and
came back to within 3 dB of its velocity-127 share at 16. A pad's contact
grows with its force (Hertz: radius as `F^(1/3)`). Nothing says a thumb's
shrinks, and the thumb is the same flesh as the Finger's pad.

**The letters.** A thumb arpeggio, A2 E3 A3 C4, played five times at
velocity 112, 80, 56, 36 and 22, on Mahogany Steel Thumb through
`acustra::Performer` at 48 kHz in 256-frame blocks with the same seeds.
Matched on whole-file RMS: A was moved by +0.02 dB and B by −0.02 dB.

- A: the shipping engine, `fc43ff1` (1.9.4).
- B: the Thumb's pad takes the Finger's force law.

The 2.5-6 kHz share of each pass's first two seconds reads −31.8, −36.4,
−33.7, −30.7 and −30.8 dB in A, and −30.8, −34.6, −37.6, −37.6 and
−36.8 dB in B.

**The owner did not choose a letter by ear.** B was accepted under their
standing rule of 2026-10-28, "in general, tend to accepting candidates - they
are almost always better". The page, beside Aculele's pair, stays up for
them to judge: <https://claude.ai/artifact/4eBCYAhDu4t9QeFJkAszHh>.

**What it licensed.** B ships in 1.9.5. That A2 lets go over 72 samples at
velocity 16, a ratio of 5.3 to velocity 127 where it was 68, and its share
falls at every step to velocity 48, 10.6 dB in all (`Acustra.ThumbDynamics`).
Velocity 127 renders the same samples. Between soft and full a thumb note
darkens more gradually than before, so a medium stroke is brighter: the
Mahogany Steel Thumb demo, at velocity 88-112, is 1.8 dB brighter at
2.5-6 kHz, and the other seven demos render the same bytes. Soft and medium
thumb notes sit nearer the linear force law: an E2 at velocity 64 stood 8.1 dB under
velocity 127 and now stands 6.7 dB under, against the law's 6.0.
`PhysicalHandRealism`'s independent prediction of the Thumb's release time
took the `1/v` edge, and takes the new law. `ChorusRegression`'s Thumb
references were observed under the `1/v²` release; they now scale by the
slip's one-pole gain at the partial under the new release time against the
old (1.62 for E3's H5, 1.73 for G3's H8), and keep their six-decibel
bracket. The construction loudness calibration's `--check` holds every
Thumb cell within ±1 LU (−0.43 to +0.68 LU on the stereo microphones), so
`ConstructionLoudnessData.h` was not re-pinned. The same check's Pick
headroom rule fails on seven Pick cells, their hardest case peaking at
−1.00 to −1.53 dBFS under cuts of 0.76-0.84 LU. Pick renders the same
samples with this change, so that failure predates it and stays open.

**What it did not license.** No thumb's contact was measured; the law is
the Finger's authored keyboard response. Below velocity 32 a thumb note
still brightens again by 1-5 dB at 2.5-6 kHz, and the Finger by up to 3 dB:
the same shift, which this does not remove (README, Known gaps).

## 2026-10-28 — the plectrum keeps its edge at every force, 1.9.2

**What was decided.** Whether Pick stops shrinking its edge radius as
velocity rises. 1.6.3 moved the playing force from `v²` to `v`. To keep the
soft-to-hard articulation, it also scaled every technique's release edge by
`1/v` (2026-10-22, below). The plectrum's slip time is the edge radius over
the string's speed, and that speed already follows the held force. With
both scalings the slip lengthened as `1/v²`, as it had under the `v²` force
at the fixed fitted edge. A soft stroke was let go over much of a string
period, which cost its level as well as its treble. At velocity 16, on a
fresh device from E2 to E5, Jumbo Steel Pick stood 7.8 to 16.4 dB under
1.6.3's own linear law, and the default patch under Pick 9.7 to 16.5 dB.
Aculele found and fixed the same fault.

**The fit history.** The edge was fitted at 0.15 mm on 2026-09-27 across
the picked archtop's four velocity layers, under the `v²` force. It was
pinned by ear at 0.1162 mm on 2026-09-28 (Set 14). The fit moved the
model's soft-to-loud H5-H12 over H1-H4 rise (v16 to v112) from +0.65 to
+4.07 dB, against the recordings' +8.43 dB. The fitted value is a radius:
nothing in the fit says the radius shrinks with force. The 1.6.3 scaling was
authored to keep the old velocity-to-release-time mapping, not measured. B
keeps the fitted radius and lets the string's speed carry the force, as the
edge model (`τ = r/u`) states.

**The letters.** Each letter played 120 BPM eighth notes: an E-minor
pentatonic line from E3 to G5, rising in velocity in equal ratios from 16 to
127 and falling back, then B3 four times at 20 and four at 40. Three presets
were rendered, the three that pick: Jumbo Steel Pick, Palm Muted Steel Pick
(without its CC2 mute) and Piezo Stage Steel. Each went through
`acustra::Performer` at 48 kHz in 256-frame blocks with the same seeds. Each
B was matched to its A by whole-file RMS, with trims of −0.04, −0.38 and
−0.62 dB. The loud notes dominate that figure, so the soft notes stay louder
in B, as the change makes them.

- A: the shipping engine, `c4973bc` (1.9.1).
- B: the plectrum keeps its fitted edge at every force. Finger and Thumb keep
  their `1/v` edge scaling.

In the phrase, B's notes at velocity 16 are 5.7 to 10.3 dB louder than A's,
2.7 to 4.1 dB louder at 34, and within 1.5 dB from 50 up. On a fresh device at
velocity 16, B stands 1.2 to 3.1 dB under the linear law (Jumbo Steel Pick),
1.3 to 3.7 dB (default patch) and 0.7 to 4.3 dB (Palm Muted Steel Pick).
The Rack wrapper's E2 velocity steps under Pick go from 14.5-14.9, 9.6-9.9
and 6.8-6.9 dB per doubling to 7.3-7.4, 6.8-6.9 and 6.3-6.4 dB; a linear
law gives 6.0 dB.

Soft notes still darken. Over seven notes from E2 to E5, the median
H5-H12 over H1-H4 rise from v16 to v112 goes from +4.5 to +3.3 dB on Jumbo
Steel Pick, from +2.5 to +5.5 dB on the default patch, and stays at +4.1 dB
on Palm Muted Steel Pick. Under A several notes grow brighter again below
about v32 as they get softer, by up to 2.9, 5.0 and 4.1 dB on those
patches. Under B that reversal is at most 0.9, 1.7 and 3.7 dB, the last on
the one note where A has it too.

**The owner did not choose a letter by ear.** Their standing rule is "in
general, tend to accepting candidates - they are almost always better", and
B was accepted under it. The set is kept in the project files, not in Git
(`acustra/listening-tests/2026-10-28-pick-edge/`), so it can still be judged.

**What it licensed.** B ships in 1.9.2. The edge keeps its by-ear 0.1162 mm,
now read as the radius at every force.

**What it did not license.** No plectrum edge or player's release speed was
measured. The edge was not refitted under the linear force law, and the
archtop corpus benchmark was not rerun. The model's soft-to-loud brightness
rise remains about half the recordings'.

## 2026-10-28 — every pluck draws its own force and angle, 1.9.1

**What was decided.** Whether Acustra takes Aculele 0.4.15's option D,
which the owner chose by ear on the ukulele (that repository's
`Docs/decisions.md`, 2026-10-28). Acustra drew its ±1 dB force residual only
when the same note repeated on the same channel. A melody of different notes
at one velocity therefore plucked every note at one force, and each release
angle varied by under 1°.

**The letters.** Each letter played 100 BPM eighth notes at velocity 88: a
G-major line up and down the treble strings, then across the lower strings,
then B4 four times and a held B4. Three presets were rendered: Dreadnought
Steel, Mahogany Steel Thumb and Jumbo Steel Pick. Each went through
`acustra::Performer` at 48 kHz in 256-frame blocks with the same seeds.
Each B was matched to its A by whole-file RMS, with trims of 0.00, +0.09 and
−0.03 dB.

- A: the shipping engine, `a8ff0d5` (1.9.0).
- B: every pluck but a strum's draws the mean-one ±1 dB residual. Within
  the hand's two-second memory on the string, it fades out as the commanded
  force changes. Each release angle turns by 2° SD about the share's own
  angle.

Each B note's 30-250 ms level differed from A's by an SD of 0.56, 0.65 and
0.64 dB, over ranges of −0.99 to +1.06, −1.08 to +1.42 and −1.13 to +1.55 dB.

**The owner did not choose a letter by ear.** Their standing rule, given the
same day, is "in general, tend to accepting candidates - they are almost
always better", and B was accepted under it. The set is kept in the project
files, not in Git (`acustra/listening-tests/2026-10-28-pluck-variation/`),
so it can still be judged.

**What it licensed.** B ships in 1.9.1. The port differs from Aculele in one
place. A second contact on the same sample keeps that stroke's draw and fades
it the same way, rather than drawing again in full. Drawing again would make
the residual jump between the same sample and the next one, which
`ContactRelease`'s scheduled-versus-direct check caught.

**What it did not license.** No guitarist's force or release angle was
measured. The ±1 dB stays an authored figure under the Eastman takes' 1.09
and 1.47 dB spread. The 2° is the harpists' reading (Chadefaux et al., JASA
131 (2012), Table VI) that Aculele's owner chose by ear. Aculele's other
0.4.15 change, releasing every string at one force, was not ported.

## 2026-10-22 — retain the candidate's decay with the newer dynamics

After the eight-song comparison of the installed released 1.3.3 package
(identified by the owner as 1.3.3f2) against Rack 1.6.2f1, the owner chose
the candidate, then explicitly clarified: keep the newer 1.6.3 dynamics
already on main and "apply the best of both". The accepted combination is:

- the 1.6.2 candidate's string-loss, key-up damping and player-loaded body
  model, retaining its natural resonance and decay;
- 1.6.3's linear playing-force response, matching hammer/pull response and
  bounded ±1 dB strum residual;
- the Rack wrapper's later repeated-note ownership and note-release fixes.

Canonical 1.6.3 already combines those physical models and dynamics. The
changes from 1.6.2 affect pluck/contact force and connected-note excitation;
they do not change the body-loading, string-loss or key-up damping laws.
Retain that source and the newer Rack fixes. This decision requires no DSP
retune, version change, level matching or normalization. Changed excitation
can still change the emitted level and spectrum; this is not a claim of
waveform identity with the older candidate.

The audition's B was canonical `fc69dd0` / Rack `9fc5ff5c` (1.6.2f1), not
1.6.3. Both letters used the same eight factory MIDI songs, preset values,
48 kHz/64-frame Rack-native rendering, 2x quality, zero gain trim and
eight-second tails. The frozen listening pack is
`acustra-ab-133f2-vs-162f1-20261022`, SHA-256
`130bf73fb1d1e8b239e16ee0c13813f7dd1307f22551bbcd32bb7da460fa9b9c`.
Its key records the old public package's omitted f2 suffix and the Open G
demo's single-track controller mapping. No per-song votes were supplied.
Retaining the later dynamics is the owner's explicit product instruction,
not a new blind listening verdict on 1.6.3.

## 2026-10-22 — softer velocity contrast and steadier strums, at the owner's request

On 13 October the owner asked for less level contrast between velocities,
for repeated strums to lose their dramatic accents, and for the desktop
plug-in to start at 10% Room. That work stayed on
`codex/acustra-rack-polish-20261012`. On 22 October they asked for its
useful parts to be taken, so 1.6.3 ports it onto 1.6.2:

- playing force follows `v` instead of `v²`, with the release edge scaled to
  keep the soft-to-hard articulation;
- hammer-ons and pull-offs follow the same law;
- strum members draw a ±1 dB force residual instead of GuitarSet's ±7.74 dB;
- the plug-in's Room default is 10%.

This reverses the wider response of 2026-10-10. No listening test was run:
the direction is the owner's request, not a choice between letters, and
every term is an authored keyboard response rather than a measurement.
Before/after renders and levels are in
[the notes](research/responsive-dynamics-2026-10-22.md).

## 2026-10-22 — player body contact shipped, by ear, over the A-Z limit

The owner asked whether the unmerged body-contact damping (1.10.0 on
`codex/acustra-player-contact-20261020`) brings something more. Two letters
on factory preset 1, at the same gain because the amount of after-note ring
was the question (key in the project files,
`acustra/listening/2026-10-22-player-body-contact/`):

- A: the shipping 1.6.1 engine (the branch with `playerBodyLoading` off,
  byte-identical to canonical `cb6aebc`).
- B: the same with the fixed torso/back and forearm/top loss on.

Measured, B against A: 0.10 to 0.17 dB less energy while notes sound and in
the gaps after releases, 0.7 dB less late in a held chord's tail; the
difference signal sits 31 dB under A. The owner heard B as great and chose
it. Its two loss strengths and four corner frequencies are authored, not
measured, so under this repository's A-Z limit a listening preference alone
would not license them; the owner shipped B knowing that, as the owner's
product decision. This is a choice by ear, not a measurement: nothing here
establishes the coefficients as player data. Shipped as 1.6.2.

## 2026-10-22 — 1.7.0 to 1.9.0 renumbered 1.6.1

The owner asked for the version to come down to the lowest number Reason
will accept, since nothing after 1.3.x had been released. The Rack Extension
already built 1.6.0f1 to f4 on this engine, and Reason refuses a later build
whose version is not higher (it compared 1.9.0d1 against 1.6.0f4), so 1.6.1
is the floor: the source versions 1.7.0, 1.8.0 and 1.9.0 become one 1.6.1,
and the Rack device follows as 1.6.1d1. This was the owner's product
decision, not a listening verdict. Entries below keep the numbers they were
written with.

## 2026-10-20 — add a fixed held-player body load

The user found the after-note resonance too loud/long and asked to model a
guitar held against the torso and under the forearm, then rebuild. Version
1.10.0 (shipped as 1.6.2) adds two restrained positive inverse-Q loss terms to the existing
calibrated body. They act continuously, including while notes are held;
string release and palm muting retain their existing mechanisms. Radiation,
reciprocal bridge and the tuning observer share the loaded poles. No new
control or parameter is introduced; old sessions intentionally hear this
version's held-body response.

The contact envelopes are authored physical approximations, not measured
player coefficients. The user authorized this direction; no new listening
preference or same-instrument held/free calibration is claimed. The
[research note](research/player-contact-2026-10-20.md) records the law,
limits and independent validation. The older Classical 78 implementation
remains historical and is not restored.

## 2026-10-20 — every contact its own pitch: the middle ground, by ear

The user asked for minor, almost inaudible differences so that no two notes
sound the same. Repeats of a note sounded at one pitch (eight plucks of A3
within 0.04 cents). GuitarSet's note-to-note scatter about each take, string
and fret (`Tools/MeasureFrettedPitchScatter.py`, robust sigma) is 2.38 cents
fretted and 1.78 open; how much is the pitch tracker the data cannot say, so
it bounds each spread rather than fixing it. Three letters, RMS-matched, on
repeated A4/G4 eighths, a fretted octave and four G-major strums through
factory preset 1 (key in the project files,
`acustra/listening/2026-10-20-fretting-pitch/`):

- A: the shipping 1.8.0 engine, no per-contact pitch.
- B: fretted only, uniform +/-2.73 cents (the finger's excess over the open
  strings, 1.57 cents SD); open strings exact.
- C: the whole scatter as real sound, fretted +/-4.12, open +/-3.08.

The user heard B and C as both great and chose a middle ground between them:
fretted +/-3 cents, open strings and harmonics +/-1. That is a choice by ear
between the measurement's two readings, not a fit; each half-width lies
inside its measured bounds. `PerformanceRealism::frettingPitch` off renders
byte-identically to 1.8.0. Shipped as 1.9.0, renumbered 1.6.1 on 2026-10-22.

## 2026-10-17 — Half-step down removed

The user asked for the Half-step down tuning to be removed everywhere, after
the product page was found listing four tunings while the Rack Extension
offered five. From 1.8.0 (renumbered 1.6.1 on 2026-10-22) the engine, the plug-in and the Rack Extension offer
Standard, Drop D, DADGAD and Open G. No build with it was released, so a
stored Half-step down is not migrated and plays Open G, the last choice. This
was the owner's product decision, not a listening verdict.

## 2026-10-15 — sound-refinement candidate accepted

After receiving the repaired A/B comparison page, the user chose “go with
candidate and push.” Both refinements from the ten-direction screen are
accepted: the quieter independent Pick-contact burst and the 150 Hz narrowing
of the room's bass side. Both remain enabled by default, with no new host or UI
parameters. The accepted DSP is byte-identical to the frozen candidate used
for the audio comparisons and validation. No per-pair votes or detailed listening
judgments were supplied, so this records the overall acceptance only.

The [private comparison player](https://acustra-sound-ab.voho-evangelist.chatgpt.site)
serves the unchanged audio together with repaired loading, seeking and A/B
switching. See the [research report](research/sound-refinements-2026-10-15.md) and
[player repair evidence](https://github.com/protocodus/virtual-instrument-acustra/blob/1023937601cc7973785dd912addec3f5481273d9/Docs/validation/sound-refinements-2026-10-15/player-fix/readme.md).

## 2026-10-15 — ten sound screens, two bounded refinements for A/B

The user requested research and experiments toward a clean, pleasant, smooth,
natural and mix-ready sound without new UI parameters. Ten directions were
screened against the current 1.5.0 engine. Two are implemented: Pick's independent
contact-noise burst runs at half amplitude, leaving its calibrated pitched
release intact, and a 150 Hz high-pass narrows only the room's stereo side in
the bass while retaining its original mid. Each has an independent offline
`PerformanceRealism` switch; no host control or saved parameter ID is added.

These are authored sound choices backed by isolation measurements, not a
listener verdict or newly measured physical constants. Larger pluck changes,
reduced strum variation, capture cuts/tilts and stronger room anti-aliasing were
rejected or deferred because of collateral changes or insufficient musical
evidence. In particular, current reference notes do not justify the presence
cuts suggested by an older capture report. The existing microphone voicing and
all earlier accepted performance rules remain in place. See the
[ten-experiment report](research/sound-refinements-2026-10-15.md) for measurements,
sources, reproducibility, validation and the matched blind A/B protocol.

## 2026-10-14 — the 1.5.0 listening verdict: all seven ship

The user listened to the blind A/B pack for the seven playing-physics
changes (`Tools/BuildPlayingPhysicsReview.py`) on a page that kept the key
away, choosing one take a pair, and picked the candidate in four of nine:
the dead strokes, the strum scatter, the picked pairs and the whole picked
song. They picked 1.4.0's behaviour over the finger chords, the measured
release fall, the stroke span law and the stroke edges with their refit
tilt, and the 1.4.0 engine over the whole fingerstyle song. After seeing the
key the user chose to ship all seven as they are, so four changes ship
against the user's own blind pick, as measured corrections rather than
choices by ear; each keeps its `PerformanceRealism` switch. Each pair is
one forced choice by one listener, and the seeded draw put the candidate on
A in pairs 1 to 5 and on B in 6 to 10 while A was picked six times in nine,
so a preference for A cannot be excluded. See
[the report](research/playing-physics-2026-10-13.md).

## 2026-10-14 — a stroke's edges are lighter; the upstroke tilt refit

1.4.0 tilts an upstroke's strings by 0.9 dB a string toward the treble,
the line GuitarSet gives when each string's upstrokes are compared with its
downstrokes across a whole take. That comparison mixes what else the
strokes held: the corpus's upstrokes reach the bass strings half as often,
and the playing-physics report had found a stroke's first and last strings
lighter. Fitted jointly inside each stroke (`Tools/MeasureStrokeEdges.py`,
2,344 picked strokes of four to six strings, each string against its own
channel's median in the take and then against the rest of its stroke), the
entry string sits 1.47, 1.76 and 2.15 dB and the exit string 1.86, 1.81
and 2.20 dB under the strings inside on the three attack measures, in
either direction, and what is left of the upstroke's tilt is 0.09, 0.13 and
0.68 dB a string. A stroke of three or more strings now strikes its entry
and exit strings 1.8 and 2.0 dB lighter (the Performer names them in
`beginStrum`; each string captures its part at note-on), and the upstroke's
tilt is 0.30 dB a string; the 1.2 dB offset between strokes stays
(`PerformanceRealism::strokeEdges`; `Acustra.StrokeEdges`; `Acustra.StrokeDepth`
keeps testing the 1.4.0 line with it off). This changes what the user heard
and preferred in 1.4.0, as a measured correction; in the 1.5.0 blind pack the
user picked the 1.4.0 tilt over it and then chose to ship it (the verdict
entry above). See [the report](research/playing-physics-2026-10-13.md).

## 2026-10-14 — a small stroke crosses each string more slowly

Every stroke crossed each string in the same time for its velocity, so a
two-string stroke spanned a fifth of a six-string one. GuitarSet's picked
strokes do not (`Tools/MeasureStrokeSpan.py`, 6,915 strokes of two to six
strings, attacks re-detected): within each take, against the take's own
four-string strokes, the time a string is a median 1.48 times as long over
two strings, 1.15 over three, 0.96 over five and 0.85 over six. Simulating
each take's strokes with each string's own scatter and measuring them the
same way, the spacings crossed to the -0.36 power (90% -0.41 to -0.31) is
closest to that profile. The pooled medians fall faster (12.2 ms a string
over two strings to 5.3 over six), but they mix the takes' different speeds
and stroke sizes; a log-log regression within takes reads -0.41, and it
rests on the scatter's tails where the medians do not. A stroke's span now
grows as the spacings' 0.64 power, from the six-string stroke, which keeps
its speed map (`AcustraEngine::strumDelaySamples`): at MIDI 96 the engine's
strokes take 9.7, 7.6, 6.5, 5.9 and 5.4 ms a string over two to six
strings, and picked pairs sound 9.6 ms apart on average, 8% within 2 ms
(`PerformanceRealism::strokeSpanLaw`; `Acustra.StrokeSpan`). Not chosen by
ear. See [the report](research/playing-physics-2026-10-13.md).

## 2026-10-14 — a pick's two-note group is a stroke

Two notes on one sample under Pick sounded both strings at once: only three
or more were swept. A plectrum cannot reach two strings at once, and
GuitarSet's picked comping agrees (`Tools/MeasureTwoStringStrokes.py`): of
1,526 isolated two-string groups on adjacent strings only 5% sound within
2 ms of each other, a median 13.0 ms apart, 61% low string first and 34%
high string first, as down- and upstrokes would. Under Pick a two-note
group is now a stroke across its two strings, swept, alternated and
scattered as a strum, with a dead stroke on any string it crosses between
them (`PerformanceRealism::twoStringStrokes`; `Acustra.TwoStringStrokes`).
Its direction is the one the picked-note rule already gave it. Fingers and
the thumb still sound two notes together, though the corpus's finger-played
pairs are not simultaneous either (8% within 2 ms, in no preferred order);
that belongs to the fingers' own timing. Not chosen by ear. See
[the report](research/playing-physics-2026-10-13.md).

## 2026-10-14 — a strum's strings scatter about its sweep

Every swept stroke put each string exactly where the wrist's arc and the
stroke's speed draw placed it, so every strum sounded its strings in string
order and repeated strokes kept one shape. GuitarSet's picked strokes do not
(`Tools/MeasureStrumScatter.py`, 2,430 strokes of four to six strings,
attacks re-detected): each string sits a robust 4.53 ms off its own stroke's
least-squares sweep, and only 65%, 49% and 34% of four-, five- and
six-string strokes sound in string order. The same rule finds 1.27 ms on
the engine's unscattered strokes (an off-tree probe reading each string's
bridge force), its own error, which leaves 4.35 ms. A take's slower strokes
scatter no more than its faster ones (0.86 times, at 1.43 times the time a
string), so the scatter is a time, not a place on the sweep. Each string a
planned sweep reaches, dead strokes included, now takes a uniform draw of
4.35 ms standard deviation after the stroke's speed draw, the earliest on
the note-on and none past the next stroke's predicted start
(`AcustraEngine::strumScatterSamples`, `Performer::flushNoteGroup`). Read
back by the same rule the engine's strokes scatter 4.79 ms and sound 60%,
47% and 38% in string order (`PerformanceRealism::strumScatter`;
`Acustra.StrumScatter`). Not chosen by ear. See
[the report](research/playing-physics-2026-10-13.md).

## 2026-10-13 — the release fall follows GuitarSet's measured curve

1.4.0's release fall was authored: one semitone approached with a quarter of
the hand's T60, stopping at 86%. GuitarSet's hex-pickup pitch tracks now
measure it (`Tools/MeasureReleaseFall.py`, 4,329 fretted note ends): the
pitch holds for the first 4 dB the note loses, then falls about 2.3 cents a
dB, 29 cents at 12.5 dB down and 80 at 35 dB, while 394 open-string ends stay
within a few cents. The authored curve fell more than twice as far by 10 dB
(49 cents against 22) and reached 86 cents. The fall now follows the measured median against
the hand's own damping, 60 dB per T60, and stops at 35 dB down; a firmer
key-up still falls faster. Nothing else of the 1.4.0 mechanism changes
(`Acustra.ReleaseFall` tests the new law). The user heard and preferred
1.4.0 with the authored curve; this is a measured correction, and in the
1.5.0 blind pack the user picked the authored curve over it and then chose
to ship it (the verdict entry above).

## 2026-10-13 — a strum mutes the strings it crosses

A chord voiced with a gap (E2, B3 and E4 say, or 30% of a keyboard's
triads and sevenths in a probe of the hand allocator) let the pick pass
through the strings in the gap without touching them. GuitarSet's hex
channels show what a guitarist does instead (`Tools/MeasureMutedStrokes.py`):
683 strings crossed but left out of the chord rise a median 9.4 dB when the
pick reaches them, where a string beyond the stroke's end rises 0.0 to 2.4
dB; they are struck a median 4.6 dB under the string's own played attacks
and fall 20 dB in 13.8 to 14.8 periods. The Performer now gives each such
string a dead stroke at its place in the sweep, and `muteStroke` plucks it at
0.589 of the force under the finger's touch, a 43-period T60 that holds from
the moment the chord is fretted and also stops whatever the string carried,
handing it back to the open string after that T60 and 80 ms. Held and
pedalled strings are left alone. A local finger contact was tried and left
out: its position is not measured and it made the engine fall faster than
the corpus (`PerformanceRealism::mutedStrings`; `Acustra.MutedStrings`).
Not chosen by ear. See [the report](research/playing-physics-2026-10-13.md).

## 2026-10-13 — fingers pluck a chord of three or four strings together

Under Finger every chord of three or more notes used to be strummed at a
pick's speed and alternated down and up. A fingerstyle hand plucks three or
four strings with the thumb and fingers at once. GuitarSet's finger-played
bossa nova comping shows it on the hex channels, every attack re-detected by
one rule (`Tools/MeasureFingerChords.py`): 59% of its 1,219 chords arrive in
no string order where 46% of the 4,637 picked strokes run low to high, a
three-string chord spreads a median 13.2 ms against a pick's 20.1, and the
top string leads by a few milliseconds instead of sounding last. Under Finger,
with no direction latched, a chord on three or four strings now takes the
measured lag behind its highest string by rank (0, +2.27, +4.85 ms; 0, +2.36,
+6.98, +3.06) plus a draw of 4.47 ms standard deviation, the three-string
residual's robust spread; the earliest string sounds at the note-on. It takes
a single note's pluck and is not a stroke, so the strum alternation is left
where it was. Five and six strings, Pick, Thumb and a latched C0/C#0 strum
exactly as before (`PerformanceRealism::fingerChords`; `Acustra.FingerChords`).
Not chosen by ear. See [the report](research/playing-physics-2026-10-13.md).

## 2026-10-13 — upstrokes lean treble, picked notes alternate, released notes fall

The user asked for a few novel ways to make the guitar more real, across
sound, resonance, playing, attack, release, sustain, artifacts and dynamics,
with A/B tests and no new parameter or GUI change. Three behaviours were
chosen because a real guitar has them, Acustra did not, and evidence sizes
them; all act on a performance rather than a calibrated single note, so the
recording benchmark and construction loudness calibration are untouched.
Rejected candidates and why are in [the report](research/stroke-release-realism-2026-10-13.md).

- **Stroke depth.** Measured on GuitarSet's 180 comping takes, each string
  against its own downstrokes on its own hex channel
  (`Tools/MeasureStrumDirection.py`; GuitarSet's annotated onsets trail the
  attacks by about 16 ms, and an uncorrected first pass reported a ±5 dB
  profile from that alone). A line through each take's up-minus-down
  attacks rises 0.76-1.03 dB per string toward the high E and sits 0.89-1.59
  dB under the downstroke mid-neck, on three attack measures. An upstroke
  string is released at `-1.2 + 0.9 (k - 2.5)` dB of its downstroke force.
  A first version dropped the offset as the players' accents; its upstrokes
  came out about 1.3 dB louder at the microphones, which no take shows, so
  the measured offset is kept and its cause stays unseparated.
- **Alternate picking.** Under Pick a single note or two-note group is a
  stroke of the same hand as the strums, with their dotted-eighth rule and
  keyswitch latch; a stroke within 30 ms of the last continues it. An
  upstroke reverses the sideways release as a return strum already did, so
  the saddle's moments now add on the treble strings and cancel on the bass:
  an isolated upstroke radiates 2.1-3.8 dB more than a downstroke on the G,
  B and high E and 0.6-1.0 dB less on the low E and A. Whether a plectrum's
  upstroke differs that much is the ear's call. Finger and Thumb are
  unchanged.
- **Release fall.** A released fretted note falls toward the previous fret,
  one semitone approached with a quarter of the hand's T60 and stopped at 86%
  when the note is 30 dB down, after Roland's US 7470851 B2 (the fingertip
  "becomes the endpoint node"; "the pitch drops about a half tone" as the
  envelope nears zero). It lengthens each loop's configured delay: moving
  the string as a slide re-solved its dispersion every control period and
  cost half again a callback, overrunning at 96 kHz/32 frames.

Each has an offline `PerformanceRealism` switch; all three off reproduce the
previous engine bit for bit on every review score. New `StrokeDepth`,
`AlternatePicking` and `ReleaseFall` suites; `StrumDirection`'s exact
return-stroke check now runs with the depth off. Nothing was chosen by
ear. The user listened to the blind A/B pack
(`Tools/BuildStrokeReleaseReview.py`) and judged the candidate better, so
all three ship on, the upstroke level difference included. That is one
listener's overall verdict, not per pair, and the seeded draw put the
candidate on A in all four test pairs, so it cannot exclude a preference
for A. Version 1.4.0.

## 2026-10-13 — name the damping gesture Mute

The user requested the simpler **Mute** label for Bridge Hand. The desktop
instrument exposes this playing gesture through CC2, so its Picking tooltip
and current user-guide controller labels now use Mute. No parameter ID,
controller mapping, DSP source or sound behavior changes. This ships as
version 1.3.4 build 2; the Rack panel receives the corresponding caption.

## 2026-10-13 — retain chord strokes, separate release contacts, offer piezo polarity

The audible-opportunities investigation identified two state defects rather
than a new physical-model tuning. A same-sample chord plan may move a common
tone to another string; release-join now respects that plan, retaining the
old string wave through the existing tail path. The regression witness is
Bm to E inside the release-join window, where the new B3 stroke was lost.
No-plan and same-plan joins retain their existing behavior.

Every damping contact now freezes its own travel geometry. Its original
Thiran fractional response runs before the integer flight time, which is
stored in the existing bounded arrival queue. Old packets keep their arrival
times when a later contact starts. Before replacing a fractional section,
its zero-input residue is queued down to the existing waveguide floor, with
a finite worst-case bound. This preserves the established transfer response
apart from floating-point contribution ordering; it adds no delay bank or
real-time allocation. The new overlap/copy/reset/tail contracts accompany
the public open-string to fret-12 regression.

The user requested a switch after the mixed piezo polarity probe showed
opposite preferences for different notes. Piezo Polarity therefore defaults
to Normal and affects only Piezo Mix beneath the microphones. Inverted is
optional, smoothly approached with the existing 20 ms parameter follower.
The dedicated Piezo bus and Piezo-only Capture remain unchanged. The appended
host parameter defaults to Normal in old sessions. Both interfaces expose a
rear control and a textual state indicator; the VST gains a Back view with
its existing capture controls. No blanket listening improvement is inferred
from these numerical checks. Source version 1.3.4; Rack revision 1.3.2f1.

## 2026-10-12 — the Piezo Mix blend stays as it is

The default Piezo Mix (20 %) deepens the Parlor Spruce's F#5 (-7.5 to -14.3
dB against its neighbours) and the Jumbo Spruce's C5 (-2.8 to -8.5). Measured
offline over all 12 constructions, by exact superposition of the microphone
and piezo renders: inverting the piezo, or shifting it -1 to +1 ms in either
polarity, does not fix those notes without moving the cancellation. Inverting
digs new holes (Parlor E5 -10.2, Jumbo B4 -10.0) and is worse on 5-6 of 12
constructions. The most consistent shift (inverted, 0.625 ms later) leaves
Parlor F#5 at -12.6, makes chords less even and changes the low end and
loudness of every saved session with a piezo. The holes start in the
microphones' top-string response, where the bridge's rocking moment sets the
phase string by string. Two independent agents reproduced the figures and
refuted a blend change as a fix. Kept: polarity, timing and the 20 % default.
Nothing was chosen by ear; whether these notes matter remains the owner's
question. See [the report](research/piezo-blend-2026-10-12.md).

## 2026-10-12 — an idle plug-in instance sleeps

Launch audit item robustness-idle-cpu. Implementation choices, measured and
tested; nothing was chosen by ear, and no host has run it yet. Revised after
review: the first version (52b18c3) cleared a residue under -120 dBFS when it
went to sleep, which changed a chord struck soon after; sleep now waits for
the engine's own idle flush and, in every case tested, changes no sample.

- **The rule is the Rack Extension's** (`Acustra.cpp`, `WriteOutputs`),
  **plus the engine's flush.** The plug-in stops computing the strings once
  no string is played (`getActiveVoiceCount() == 0`: nothing held,
  sustained by CC64 or the Sustain switch, released and damping, or
  waiting in a strum), Main and the enabled Piezo bus have stayed under
  1e-6 (-120 dBFS) for 0.5 s, more than `Performer::strumRestSeconds`
  (2 s) has passed since the last struck key, and the engine accepts the
  suspension: `AcustraEngine::suspend()` refuses until its idle flush
  (`processIdleFlush`) has cleared the instrument, which needs no tail,
  contact or re-pluck arrival left and everything before the output gain
  under 1e-11 for 80 ms. An instance never played sleeps after 0.5 s; a
  played one, in the off-tree probe's cases (a chord, two strums, loud
  strums at +6 dB, Room 100, one A3, a pedal-held E4), 7-10 s after its
  output fell under -120 dBFS, 12-17 s after its last key. A block whose
  MIDI holds a Note On that is not a stroke keyswitch wakes it (a
  superset: an unplayable note counts), as does a changed engine
  parameter, which then waits the 0.5 s again so its glides and
  construction fades finish rendering. Every other message (controllers
  including CC64, bend, pressure, keyswitches, RPNs, All Notes/Sound Off)
  reaches the sleeping engine through the Performer, in order and at its
  sample. Host reset, Panic, state load and prepareToPlay need nothing
  extra: a reset leaves a silent engine asleep, prepare wakes it, and the
  next struck key always wakes it.
- **Unlike the Rack, time runs on while it sleeps.** The Rack plays
  zero-sample Performer blocks, so its engine and strum clocks stand
  still; its 64-frame batches make that deterministic. A plug-in's blocks
  vary, so a stood-still clock would make the next note depend on where
  the host's blocks fell, and the picking hand's posture follows the
  engine's sample clock: an off-tree probe that froze both clocks for
  0.7-1 s moved the next note by 0.011-0.013 on a 0.06 peak. So the engine
  gained a suspended mode (`AcustraEngine::suspend`/`resume`): `suspend()`
  zeroes the level observers, which after the flush only decay towards
  zero and gate on 2e-7; suspended, `process()` writes the zeros the
  flushed instrument would have rendered and advances only the sample
  clock and the control-rate state (`updateControlState`: bridge hand,
  vibrato, construction, string configuration); a `noteOn` that sounds
  resumes it at its sample. The Performer is unchanged and its clock
  runs, so Gather Chords' queue and the strum alternation keep real time;
  the strum-rest condition is kept for parity with the Rack. Suspended
  blocks allocate nothing (PerformerTests). The Rack adapter is unchanged;
  it could adopt `suspend()` with a later pin, and since `suspend()`
  refuses until the flush, it cannot cut a tail whatever the caller's
  level check.
- **The waking block renders from its start**, not from the note: the
  flushed engine renders exact zeros up to the note (tested), so this costs
  at most one block of computation and no sample, and the Performer's
  same-sample ordering is never split.
- **Exactness, measured.** Against a Performer that never sleeps, fed the
  same MIDI and controls, the processor's Main and Piezo outputs differ by
  0 (largest absolute difference) over whole runs: in PluginProcessorTests
  a six-string chord released at 0.4 s, sleep at about 12.75 s, then
  another chord 1.25 s later at blocks of 61 and 512 frames and with
  Gather Chords, and the events, first-strum and Gather Chords tests
  below; in an off-tree probe (the review's, with its notes moved after
  the later sleep), a chord or A3 0.05-4 s after sleep following one
  chord, two strums, loud strums at +6 dB or Room 100, Output raised from
  -24 to +6 dB before the note, blocks of 1, 64, 512, 4096 and random
  1-1024 frames (also identical to each other), strums across sleep at
  60 and 200 BPM, CC1, CC2, bend, CC64, MPE member bend, CC74 and
  pressure, keyswitches, the Sustain switch, Panic, prepareToPlay at
  96 kHz, notes at frame 0 and 63 of a block, and Capture switched to
  Piezo with the Piezo bus off (Main). Rejected: clearing the residue at suspension, by the
  Rack's timing alone (the first version, sleeping at 4.47 s after the
  chord): a lone A3 after sleep differed by up to 7.8e-6 but a six-string
  chord by up to 5.8e-4 (-64.7 dBFS, 62-64 dB under the chord) until the
  never-sleeping instance's own flush 8-12 s after sleep (review probe);
  the dropped residue's level, under 1e-6, did not bound the difference.
  Freezing without any flush: 2-4e-6 on a note whether it came 2.3 s or
  20 s after sleep. Waking for every controller: unneeded, as above.
- **CPU, rough** (off-tree `processBlock` probe of the real processor,
  20,000 timed 64-frame blocks at 48 kHz after 2 s preroll, five
  alternating runs per build of baseline 932a4f9 and 52b18c3, GCC 13.3
  -O3 -flto, 4-CPU Intel Xeon 2.1 GHz shared with another test suite,
  load about 1): idle, median of run medians 63.6 µs before and 0.46 µs
  after (p95 under 0.8 µs); playing (a six-string strum every 0.5 s with
  a note between), 84.1 µs before and 85.8 µs after. An earlier session
  on the same code before comment-only edits measured 61.4 → 0.46 µs idle
  and 82.8 → 79.5 µs playing, so playing is unchanged within this
  machine's noise. The revision changes only when `suspend()` accepts and
  drops the clearing it did, not the suspended or the playing path, so
  these were not re-measured; a played instance now computes its silent
  tail for 7-10 s longer before it sleeps. Not a quiet-machine
  measurement and no guarantee for another host or processor.
- **Coverage.** PluginProcessorTests (all comparisons exact): an idle
  instance sleeps after 0.5 s, bypassed too, with exact zeros on Main and
  Piezo while asleep; a played one sleeps at the end of the block in
  which the reference reaches exact zero, then a chord after sleep as
  above; controllers sent to the sleeping instance after an automated
  Output and Shape change has woken it and it has slept again (CC64, bend
  with its RPN range, the upstroke keyswitch) take effect as on a
  never-sleeping instance; the first strum after sleep is a downstroke; no
  sleep while a key is held, while CC64 or the Sustain switch holds a
  ringing note past the time the same note alone would sleep, or while
  Gather Chords holds notes; a note after host reset, Panic,
  prepareToPlay, a state load, All Sound Off or All Notes Off while asleep
  sounds and shows; the editor of a sleeping instance shows it ready with
  0 strings and paints. PerformerTests: the engine refuses to suspend with
  held strings and while the released chord's residue rings, accepts once
  it has flushed, writes silence without allocating while suspended,
  resumes at a struck note, and with a vibrato started while suspended the
  whole run is bit for bit the never-suspended engine's. The plug-in
  suite's CTest timeout is 180 s (it was 90 s): the sleep tests render
  13-19 s of audio each, twice.

## 2026-10-12 — plug-in launch fixes: Standalone MIDI, editor size, rates, version

Implementation choices made while fixing the launch-readiness audit's
plug-in items; nothing here was chosen by ear or by the owner, and nobody
has used these changes in a host yet.

- **Standalone MIDI inputs.** JUCE 8.0.14's `StandaloneFilterApp` opens
  every MIDI input only on Android and iOS
  (`juce_audio_plugin_client_Standalone.cpp`, `createPluginHolder`). Two JUCE
  routes were not taken: a custom application
  (`JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP`) copying that 119-line class to
  pass `true`, and setting the holder's public `autoOpenMidiDevices` from
  the processor's constructor before `init()` starts its timer, which leans
  on the holder's construction order. Both would also re-enable, half a
  second after every launch, an input the user had turned off, since JUCE's
  timer enables every device it has not seen in that run. The processor
  instead, in the Standalone wrapper only, enables each input the first
  time the application sees it (at launch, after the holder restores its
  saved devices, or on a device-list change) and lists it under
  `autoEnabledMidiInputs` in the Standalone's settings file; a listed
  input is left to the saved Audio/MIDI settings. JUCE saves those
  settings only when the application quits cleanly, so a pass that enables
  an input saves them with the list, and a crash cannot leave an input
  listed but never enabled. Inputs are listed by JUCE's identifier. On
  Linux (ALSA) that is the sequencer client and port number
  (`juce_Midi_linux.cpp`), which ALSA assigns, so a device can come back
  under another number: a keyboard that returns under a new number counts
  as new and is enabled even if it had been turned off, and a different
  keyboard that takes a listed number is not enabled. The Linux build
  machine used has no ALSA sound or sequencer devices, so the enabling has
  been built but not run with a MIDI device.
- **Editor size.** The editor opens at the width saved with the session,
  or its design size, made smaller at its proportions when the user area
  of the display under the mouse, less 48 points for a window's title bar,
  has less room; its minimum falls to fit a smaller display, never below
  0.6 of the design size (672 × 588). A host's plug-in window header taller
  than a title bar can still push the bottom edge off a small screen; no
  host was measured. The width the editor was last resized to is a
  property of the saved state's root, beside `stateVersion`, not a
  parameter. The width it picks when it opens is not recorded, so a
  session saved on a small display reopens on a larger one at the width
  it had before, or the design size. A state loaded while the editor is
  open sets the width the next editor opens at; the open editor keeps its
  size.
- **Rates outside 8-384 kHz** are silent, with UNSUPPORTED RATE on the
  status line, instead of off pitch. Building the plug-in on the extended
  768 kHz layout was not done: it is a separate engine ABI, measured at
  14.2 MB per engine on 2026-10-11 (Docs/guide/extended-sample-rates.md), and its
  CPU at those rates is unmeasured.
- **HiDPI wood texture: not changed.** The only textures are
  `walnut-satin.png` (1254 px square) and `cedar-background.png`
  (1536 × 1024). The editor paints them to the screen with high
  resampling quality, and the string display caches its walnut backdrop at
  the display's density. At 2x the panels sample about one texel per
  physical pixel at the design size and are magnified about 1.2x at the
  maximum, while the full-editor walnut behind them is magnified about
  1.8x at the design size and 2.3x at the maximum. Drawing that background
  1:1 at 2x would need a texture of about 2240 px (design size) to 2912 px
  (maximum) on its long side.
- **Version on screen.** The subtitle reads the version and build number
  from `AcustraBuildIdentity`; referencing it keeps the identity record in
  each binary, where the linker had dropped it.

## 2026-10-12 — the full range and the default sound, measured

The mid-band dip's sweeps stopped at E5, the plug-in plays to C6, and none
measured the default sound with its 20 % piezo. Measured now over E2-C6
on the four Spruce Shapes (`Tools/MeasureNoteEvenness.py --last 84`;
`AcustraPerformanceRenderer` gains `--piezo-mix`). The dip lowers every
Shape's RMS deviation over the whole range at Room 0.5 (Dreadnought 3.93
to 3.32 dB, Auditorium 3.44 to 3.20, Jumbo 3.74 to 3.25, Parlor 3.91 to
3.42); the E2-E5 sweeps' E5 figures were edge effects (Auditorium E5 +4.1
with both neighbourhoods, not +8.4). Above E5 nothing changes; the Jumbo's
D5 (+8.1) and the Parlor's top notes (C6 +6.8, G5 +6.6, A#5 -7.8) are the
largest left.

At the default Piezo Mix of 20 % the piezo meets the microphones'
antiresonance in opposite phase on two Shapes: the Parlor's F#5 falls
from -7.5 to -14.3 dB against its neighbours (5.4 dB lower in level than
without the piezo) and the Jumbo's C5 from -2.8 to -8.5; on the
Dreadnought and Auditorium the piezo fills the hole instead. The Parlor's
default sound is the least even (3.90 dB RMS against 3.42 for its
microphones alone). Recorded as an open question for the owner, by ear:
whether this matters, and whether the piezo's polarity or default level
should follow the Shape. Nothing in the sound changes with this entry; see
[the report](research/mid-band-dip-2026-10-12.md#over-the-full-range-and-at-the-default-piezo-mix).

## 2026-10-12 — the mid-band peak takes a dip; the hole stays

The entry of the same day that measured the body's mid-band peak and hole
and left them weighed a construction-following dip and a boost at the
antiresonance. On the user's direction ("use candidate", given without a
listening verdict) both were built and measured, and the dip ships. The
engine locates the pair per construction from its own summed microphone
response at prepare (`AcustraEngine::locateMidBand`): the deepest
antiresonance between 450 and 800 Hz, where the measured bank's same-sign
residues cancel 36-40 dB under the mid-band peaks, and the highest point
within a fourth below it, three and a half semitones down. That rule, not
the response's tallest point, finds the note the sweep hears: the
Dreadnought, Auditorium and Jumbo have a lower mid mode (320-416 Hz) as
tall in the pressure response that plays only 2-3 dB over its neighbours,
and the upper one (404-614 Hz across Shape and Wood; 419-605 on Spruce)
that plays 8-11 dB over (5.4 on the Parlor, whose lower mode, at 461-486
Hz, puts A#4 +5.2 over and stays). The summed pressure takes -9 dB at Q 8
there, the eighth section of the capture filter after the air-mode dip;
the piezo never passes through it. Under 44.1 kHz the pair is the one a
48 kHz build of the same construction places: there the bank drops modes
above 0.46 fs whose cancellation forms the hole, and at 8-10 kHz the dip
had followed the moved hole to a weaker mode (the review below).
Measured on the E2-E5 sweep (velocity 96, Finger, stereo mic, Room 0.5):
Dreadnought A#4 +11.4 to +5.0 dB over its neighbours, RMS deviation 4.20
to 3.52 dB; Auditorium C5 +8.4 to +3.8, 3.51 to 3.20; Jumbo G#4 +10.5 to
+5.7, 3.81 to 3.22; Parlor D#5 +5.4 to +2.2 and D5 +4.5 to +1.4, 3.35 to
2.71. The holes move 1-3 dB nearer their neighbours because the
neighbours fell (C#5 -12.4 to -11.0, D#5 -10.3 to -8.4, B4 -10.6 to -9.3,
E5 -10.4 to -7.7).

The boost at the hole (+8 dB, Q 8) was measured and not shipped. Against
the dip alone it raised each hole's note about 1 dB (0.8-1.4 dB in level)
but lifted the note above it 4.4-5.0 dB against its neighbours
(Dreadnought D5 +4.9 to +9.4, Auditorium E5 +8.4 to +12.8, Jumbo C5 -2.8
to +2.2) and the second partial of the note an octave under, so the
Dreadnought's, Auditorium's and Jumbo's holes came out 0.2-0.6 dB deeper
against their neighbours, and the RMS deviation with it was 3.80, 3.66,
3.19 and 2.67 dB against the dip's 3.52, 3.20, 3.22 and 2.71. Those holes'
notes are radiation nulls whose fundamental carries only -7 to -15 dB of
the note's sustained power, so a boost at the fundamental reaches little
of the note; they stay, as the entry below said they would. A fuller
account, with the before/dip/boost table of every mid-band note on every
body, is in [the report](research/mid-band-dip-2026-10-12.md).

Levelled: the dip took the default cell's calibration phrase from
-27.7532 to -28.2795 LUFS, and since every other construction and capture
is levelled to that cell, the whole instrument went half a dB quieter
with it: the Rack's piezo patch fell under its bank's loudness window
(-28.22 dBFS against a -28 floor). So the dip carries a level restore
sized on that phrase (+0.5263 dB, `originalMidBandLevelDb`), as the
fitted contour's did, and every construction is re-levelled to the
restored default by `Tools/CalibrateConstructionLoudness.py`. The mono
microphone, the right channel at its own reference, rose 0.15 LU
against the pair on the default construction under the dip (the dipped
mode radiates more to the left microphone), from 0.85 to 1.0002 LU over
the default's stereo loudness, past the calibration's 1 LU tolerance;
its default cell is pinned at 1 in the generated tables, so the mono
microphone takes -1.0 dB (`originalMonoLevelGain`), which puts the
default's mono capture on the target every other cell is levelled to
(0.85 dB under where 1.3.1 played it against the pair). Measured after
the re-levelling: the calibration's `--check` holds every cell and
capture (stereo mic -0.00..+0.50 LU, mono mic -0.00..+0.50 LU, piezo
-0.92..+0.50 LU), and the construction loudness fixture reads
-2.85..+1.74 LU over its 51 renders, the quietest Parlor Spruce Finger
(was -2.57; the dip costs the Parlor's fixture phrase about 0.3 LU more
than its calibration phrase, inside the 3 LU contract). The full DSP
suite and the plug-in suites pass with every fixture as on main.

Reviewed before merge by four independent finders and a skeptical
verifier for each (DSP contracts, tests, levelling and the Rack, the
documentation against these logs): 22 of 26 findings were confirmed and
fixed. Besides the low-rate rule above, a hole at the walk's band edge is
no longer taken for an antiresonance, the locator test's bounds were
tightened from 0.05 dB to the float rounding they absorb and it now
checks that every rate from 8 to 192 kHz dips the same peak, and a
fixture relaxation made for the candidate before its level restore
(the ConstructionHistory natural-decay window, which the restored engine
passes on every cell) was reverted. The rest corrected numbers in these
documents; every rendered sample at 48 kHz is byte-identical to the
reviewed build.

Nobody has listened. A blind pack (A/B, the key apart) was rendered for
the user with main's engine (`c4596b4`) and this one on the Dreadnought
and Auditorium. The user directed that the candidate ship on the
measurements; a measurement establishes where the peak was and how far it
fell, not whether the guitar sounds better for it. Version 1.3.2.

## 2026-10-12 — the default sound: the plug-in's, with a bit of piezo

Asked whether the Rack's defaults should follow the plug-in's (Body Amount
70 % against 82 %, Piezo Mix 20 % against 0 %), the user chose "the
default with a bit of piezo". The Rack's Body Amount default moves to the
plug-in's 82 %; the plug-in's Piezo Mix default moves to the Rack's 20 %,
so a new instance of either starts with the same balance and a bit of the
under-saddle piezo beneath the microphones. A session saved before Piezo
Mix existed still loads at 0 %, as a session saved before Release Noise
or Room keeps its silence and its dry room: a changed default never
changes a saved sound. This is a chosen default, not a listening verdict:
nobody compared the two balances blind.

The user also directed, without a stated listening verdict, that the
strum rule, the keyswitches, the range rule and the Parlor air-mode dip
stay as merged, and that the mid-band candidate (the entry below) be
built and shipped rather than held for a listener.

## 2026-10-12 — the MIDI layer audited again: the queue keeps the newest value

A second read-only audit of the Performer and the plug-in wrapper (one
finding real, four contract gaps) after the strum, keyswitch and range
changes. Fixed: a full Gather Chords queue dropped the incoming continuous
message rather than the oldest, so a flood of 1100 wheel values followed
by the wheel's release lost the release and left the vibrato on until the
wheel moved again (the same for a bend's return to centre and a CC2
un-mute); it now evicts the oldest continuous event for a new one of any
kind, so the last value survives, and messages it would ignore (program
change, polyphonic pressure, system bytes) are never queued, so they
displace nothing. A note group stamped by an offset that decreased within
the block (allowed, and used by the layout-parity renderer for key-up then
key-down string by string) keeps its arrival order, as before, and its
stroke interval is now measured from the rendered position rather than
backwards; the direct path applies the same
one-to-three-byte gate as the queued one. In the plug-in, Panic is
consumed before the on-screen keyboard adds its events, closing the
window in which a key pressed after `requestPanic()` cleared the keyboard
started before the reset and never ended; `processBlockBypassed` plays
the block's MIDI silently so a key-up delivered while bypassed is not lost
and held notes continue when the bypass ends; `reset()` is a Panic. Each
has a test (Performer: the flood keeps the wheel's release, ignored
messages drop nothing, decreasing offsets keep their order; plug-in: bypass
and reset). Clean on inspection: velocity-0 Note On, short messages,
same-sample Off/On, keyswitches on every channel and under Gather, the
Sustain hold beside the pedal, channel-mode messages, RPN/NRPN state,
pitch bend edges, MPE scope, block-boundary clamping, reset and prepare.

## 2026-10-12 — the mid-band peak and hole, measured at Room 0.5 and left

With the air-mode dip on every body, the largest deviation on the E2-E5
sweep (`Tools/MeasureNoteEvenness.py`, velocity 96, Finger, stereo mic, at
the plug-in's Room 0.5 rather than the report's dry engine) is the body's
400-660 Hz modes on every Shape: a peak with a hole one to three semitones
above it. Dreadnought A#4 +11.4 dB over its neighbours and C#5 -12.4 (RMS
4.20 dB); Auditorium C5 +8.4, E5 +8.4 and D#5 -10.3 (3.51); Jumbo G#4
+10.5 and B4 -10.6 (3.81); Parlor D#5 +5.4 and E5 -10.4 (3.35). The
authored recording contour already cuts 250 and 500 Hz by 6 dB (Q 1.2),
fitted to real flat-top recordings, so this is modal, not a broad tilt.

Two mechanisms were weighed and neither built. A construction-following
capture dip at the dominant mid mode, like the air-mode dip, takes 3-4 dB
off the peak and nothing off the hole, so a 20 dB contrast becomes 17; a
boost at the antiresonance would need the summed response's minimum
computed per construction, which no tool does yet. Lowering the plate
modes' Q (the 2026-10-11 candidate, 0.7 of the flamenca's) spreads the
energy into the hole as well, but the model and parameter audit pins the
radiation to each mode's measured damping. The real flat-top's own sweep
is as uneven on the eight notes available, so whether the listener hears
this as a fault or as a guitar is not known: it is the next sound item
for a session with a listener, not a measurement to act on alone.

## 2026-10-12 — the Parlor takes the air-mode dip, levelled inside its contracts

The entry below measured the Parlor's dip and held it because, re-levelled
to the calibration target, Parlor Spruce Finger would play -3.07 LU on the
construction loudness fixture, 0.07 past its 3 LU. Of the two ways it named
to let the Parlor take the dip, this takes the one that loosens no
tolerance: the Parlor's Finger and Thumb cells now sit 0.5 LU over the
calibration target on every capture (`Tools/CalibrateConstructionLoudness.py`,
`CROSS_PHRASE_LIFT_LU`, inside the calibration's own 1 LU and recorded in
the generated header), its Pick cells follow the headroom rule as before,
and the dip's upper bound moves from 117 to 130 Hz so the Parlor's air
mode (121-128 Hz as Spruce, Mahogany and Maple place it) is inside it; the
dip itself (-2.5 dB, Q 2.5) is unchanged. The Parlor already played the
fixture's chord-and-strum phrase 2.87 LU under the default with its
calibration phrase on the target, so the half LU also brings that material
nearer the other bodies.

Measured (sweep at velocity 96, Finger, stereo mic, Room 0.5): the Parlor's
B2 +5.7 to +4.6 dB over its neighbours, A#2 +4.0 to +3.4, RMS deviation
3.44 to 3.35 dB; A#3 (+5.6) and the E5 hole (-10.4) unchanged. Levelled:
the fixture reads -2.57 LU on Parlor Spruce Finger (was -2.87; every other
cell between -2.5 and +1.9) and the calibration's `--check` holds every
cell and capture inside its tolerance. The Engine, Capture, CaptureVoicing,
MicrophoneBalance, BodyShape, GuitarModels, ConstructionMatrix,
ConstructionHistory, ConstructionLoudness, ConstructionLoudnessCalibration,
PiezoCircuit and OutputBuses suites pass. Nobody has listened: a blind
Parlor pack (A/B, the key apart) was rendered for the user, and the change
goes up as its own pull request for that verdict rather than being merged
on the measurements. Version 1.3.1.

## 2026-10-12 — the Parlor's air-mode dip, measured again and still held

The Parlor's B2/A#2 lift is the largest low-end resonance left after the
air-mode dip (every other Shape takes it). Measured on a scratch build with
the dip's cutoff raised over the Parlor's air mode (117 to 130 Hz; nothing
else changed), on the E2-E5 sweep at velocity 96, Finger, stereo mic, Room
0.5: B2 +5.7 to +4.6 dB over its neighbours, A#2 +4.0 to +3.4, the sweep's
RMS deviation 3.44 to 3.35 dB; the next peak, A#3 at +5.6, is untouched,
as is the E5 hole at -10.4. The dip lowers the Parlor's calibration phrase
by 0.78 LU on Spruce Finger (0.86 Thumb, 0.88/0.95 Mahogany, 1.08/1.24
Maple) and the construction loudness fixture's phrase by 0.98 (Spruce
Finger, -2.87 to -3.85 LU from the default). Re-levelled to the
calibration target, Parlor Spruce Finger would play -3.07 LU on the
fixture, 0.07 past its 3 LU contract, with Mahogany Finger at -2.95; every
other Parlor cell lands between -2.0 and -2.5. That is the 2026-10-11
finding (the dip costs the fixture's phrase 0.2 LU more than the
calibration phrase) measured again, and the tolerance is not loosened to
fit a refinement, so the Parlor keeps its lift. A dip shallow enough to
fit (about -1.6 dB) would take B2 only to about +5.0 dB.

What would let the Parlor take the dip is a choice, not a measurement:
widen the fixture's tolerance for the Parlor by a quarter LU, or let its
Finger and Thumb cells sit about half an LU over the calibration target
(inside the calibration's own 1 LU), which also lifts a Shape the fixture
already finds nearly 3 LU quiet on its chord-and-strum phrase. Neither is
taken here; both are the user's call. Nobody listened to the scratch
build and it ships nothing.

## 2026-10-12 — only the tuning's range answers

The user asked that the instrument allow only the guitar's range for its
tuning and ignore lower and higher notes. Lower notes were already ignored
(no string frets them). Higher ones, above the twentieth fret of the
highest string, reached the open strings' natural harmonics since
2026-09-25: a note at an exact multiple of an open pitch within 25 cents
was played as a node touch. That reach is retired: canSound and noteOn now
answer only fretted pitches, and planChord no longer keeps a string aside
for a harmonic. The node-touch projection itself stays in the engine,
unreachable from any pitch. The range per tuning is E2-C6 (Standard),
D2-C6 (Drop D), D2-B5 (DADGAD, Open G) and D#2-B5 (half step down); the
plug-in's keyboard already showed it. The tests that proved the harmonics
sounded, kept held strings and were damped like their open string go with
the feature; one range test takes their place, and the stress test that
mixed harmonics into muted chord changes plays the top frets instead.
Demo renders made before this date still describe two natural harmonics.

## 2026-10-12 — strum direction: a dotted-eighth window and keyswitches

The user asked how to choose between a downstroke and an upstroke, since a
chord's strings ring in the opposite order on each and the difference is
audible, and offered three rules: a keyswitch, an interval rule (notes
closer than a sixteenth alternate, otherwise a downstroke) or leaving the
two-second alternation as it was. Assessment given and agreed: the
two-second rule alternates any two strums less than two seconds apart, so
slow chords came out down, up, down; an interval rule is the right first
step, but at an eighth rather than a sixteenth, because the commonest
strumming pattern, eighth-note down-up, has consecutive strums an eighth
apart and a sixteenth threshold would make them all downstrokes; and a
keyswitch is the override no automatic rule can replace (deliberate
upstroke accents, syncopation). The user chose the interval rule plus the
keyswitch.

Shipped: a strum within strumAlternationBeats, a dotted eighth (0.75 beat)
at the host tempo, of the previous one alternates; a later one, or any
after the two-second rest, is a downstroke. The dotted eighth rather than
an eighth absorbs humanization, swung eighths (whose long gap is two thirds
of a beat) and triplets, and still leaves quarter-note chords all
downstrokes. Keyswitches C0, C#0 and D0 (MIDI 24-26, under Drop D's low D)
latch downstrokes, upstrokes or automatic until the next keyswitch, reset
or prepare, on every channel; they never sound, take no string, and are
not gathered into a chord. No parameter and no saved state. The plug-in
prints the keyswitches with the mod wheel's and pitch bend's roles on its
strings panel; the Rack Extension prints the same on its rear panel.

Considered and not shipped: reading a spread chord's arrival order as its
roll direction (lowest key first, a downstroke). Under Gather Chords the
order is known, but a sloppy triad starts with its lowest or highest key
two times in three by chance, which would randomize the direction of live
chords; a sequencer's chord lands on one sample and carries no order.
Deferred: a rule on the host's beat position, down on the eighth grid and
up between, which is what the hand does and which the interval rule gets
wrong for two upstrokes a beat apart; it waits on a listening pass of the
interval rule. Nobody has listened to either yet.

## 2026-10-12 — the air-mode dip, heard: B over main

The user listened to the blind A/B pack rendered for the 2026-10-11 air-mode
dip and preferred B. A was main at `dbd939b` (the balanced observation
blend, no dip); B was this engine (`8cfcec6`, the -2.5 dB dip at the
construction's air mode on every Shape but the Parlor). The pack: the
strummed phrase (E A D G E at 100 BPM), seven single notes (E2, G2, A2, A3,
E4, A#4, C#5) and the A4-D5 melody, each on the Dreadnought and the
Auditorium, stereo mic, Finger, Room 0.5, 24-bit at one shared gain, with
the key in a separate file. The verdict was "B is better", given before the
key was read; the user did not single out a piece or a Shape. This is the
listening verdict the 2026-10-11 entry below said the measurements could
not give, and the dip ships on its strength. The Parlor's A#2/B2 lift and
the mid peak and hole were not part of the pair and stay as recorded there.

## 2026-10-11 — lower the new-instance Release Noise default to 10%

At the user's request, Release Noise now starts at 10% instead of 70%. This
changes the control's default, including the native editor's parameter reset,
without changing the DSP gain law or its 50% nominal reference. Explicit
saved values retain their levels; states without the parameter still load at
0%. The bare engine default remains 0%, preserving offline reference and
test semantics. This supersedes the new-instance default in the historical
2026-09-30 listening decision, not that session's saved settings or evidence.

## 2026-10-11 — adopt the balanced microphone observation blend

After research into studio placement and trials of individual and combined
observers, the user approved implementing the balanced blend. The mixture
retains 40% of the preceding capture, 20% unboosted measured treble pressure,
and 10% each of three low-mode spatial projections and the measured microphone
mix. It is fixed across constructions and notes. No new EQ, physical damping,
body/bridge coupling or piezo change is part of this decision. A flat
microphone-only gain subsequently restores preceding phrase levels, preserving
the existing independent loudness guard without changing the chosen balance.

The [production implementation and native A/B](research/studio-capture-implementation-2026-10-11.md)
reduce fundamental prominence around Parlor B1, Auditorium A1 and Jumbo E1–F1.
They preserve body/Piezo traces while retaining local resonant note peaks and
some partial cancellation. The projected geometry is a declared approximation,
not a new spatial measurement. The user's implementation approval and the
numerical validation are distinct from a new listening verdict on this build.

## 2026-10-11 — consistent released-load observation and callback work

The existing instrument's piezo now includes the released crown load already
applied to its bridge and body, at the same per-string saddle sensitivity.
The [force-unit and circuit evidence](research/piezo-release-load-2026-10-11.md) records
the original overload-test failure, the established passband distinction,
and a failing antialiasing-bypass negative control. Circuit gain, construction
trims and the listener-chosen release share are retained. This supersedes the
direct-force omission in the 2026-10-01 headroom decision; it is not a claim
that the release envelope has been measured on a physical pickup.

Sparse repeated-contact events and setup-time body coefficient preparation
remove redundant callback work. Exact parity covers the contact state and
42 callback/continuation cases, including the accepted 48 kHz wet reference.
Final combined-model evidence is in the [completion report](release/project-completion-2026-10-11.md).
The [moving-stop timing limit](research/moving-stop-limit-2026-10-11.md) remains explicit;
a partial delayed-read patch would conflict with local contacts and captured
tails. No unsupported playing techniques are added.

## 2026-10-11 — preserve Room absorption across sample rates

The existing eight-line mono-send room remains the accepted design. Each line
now keeps its 48 kHz reference decay at DC and 8 kHz (fs/4 when the internal
rate is below 32 kHz), accounting for prime-rounded delay lengths. Previously
its high-frequency target followed Nyquist, so the 8 kHz decay changed with
the host rate. The original 48 kHz coefficients are unchanged exactly.

This is a rate-consistency correction, not a new listening choice. The separate
RoomAbsorption contract checks the actual complex transfer functions against
the original reference: 128 line/rate cases, stable passive coefficients and
relative decay errors below 2e-6. Full final-model validation is recorded with
the project completion evidence. The previously rejected two-microphone room
is not restored; pair-mid cancellation remains an explicit capture limitation.

## 2026-10-11 — model and parameter consistency audit

The audit starts from the latest fetched main and remains scoped to ACUSTRA.
It removes a Q floor that overrode two fitted broad resonances, regenerates
the affected Pick level trims, preserves playable chord planning in the
presence of duplicate/unreachable notes, respects queued-strum pedal
ownership, and recovers from invalid master tuning. Room and Release Noise
now expose their existing parameters on the custom panel. Parameter IDs,
defaults, compatibility slots and saved-state migration remain unchanged.

These are model, contract and numerical corrections with no new listening
verdict. All 83 tests and the full construction calibration pass. The
existing broad-Q transfer-convention approximation and the 96 kHz/32-frame
six-string re-pick CPU limit remain explicit in the
[audit and retained evidence](research/model-parameter-audit-2026-10-11.md).
## 2026-10-11 — the MIDI layer audited: two Gather Chords defects fixed

A read-only review of the Performer, the plug-in's processBlock and state
code and the engine's note entry points found direct mode sound and two
defects under Gather Chords, both reproduced by new Performer tests that
fail on the previous engine and pass now.

A full gathering queue (1024 events, the window plus one block) dropped
whatever arrived next, so a Note Off, pedal-up or All Notes Off behind a
dense controller stream was lost and its string stayed held for ever, with
the outcome depending on the host's block size. The queue now drops the
oldest queued continuous gesture (bend, pressure, an ordinary controller)
to make room for any message that starts or ends a note or sets a mode;
only when nothing continuous is queued is a message itself dropped. The
count of lost events is unchanged in meaning.

Gathering pulled a later Note On of the lead's channel ahead of a key-up
of the same key sent between them. When another note had already taken
that key's string the key-up was stray and harmless in direct mode, but
pulled ahead of it the new note was released under a held key. A key
released inside the window now ends the chord, as a repeated key does.
MPE member channels are no longer gathered at all: their notes are
allocated one at a time and their CC74, pressure and bend precede each
note, which gathering reordered. The window's latency is unchanged.

One spec gap closed with them: CC124-127 also act as All Notes Off
(MIDI 1.0's channel-mode rule). A non-finite master tune is handled by
the engine's own master tuning (the model and parameter consistency
audit above), which reads it as zero. Four limits the
audit named are recorded in README Known gaps rather than changed: the
MPE zone is not saved with a session, CC96/97 are ignored, the Sustain
switch acts at block starts and is not delayed under Gather Chords, and
Panic leaves the bridge hand (CC2) where it is.

## 2026-10-11 — an air-mode dip, by measurement

The user asked for a smooth studio sound without unwanted resonances or
boominess. Nobody listened in this pass, so it measured
([the report](research/studio-smoothness-2026-10-11.md), with the new
`Tools/MeasureNoteEvenness.py`) and then applied one bounded, authored
change in a direction the listener had already chosen, sized by the sweep
rather than by ear. The sweep's deviations were the air mode's low peak
(F#2/G2 +4 dB on the Dreadnought, G#2/A2 +5.7/+3.3 on the Auditorium,
whose A2 the user named as boom on 2026-10-09, A#2/B2 on the Parlor) and
each Shape's ±10 dB mid peak and antiresonance hole from the body's
400-600 Hz modes (A#4 and C#5 on the Dreadnought). The room adds nothing
below 160 Hz; the air-mode gain chosen by ear does not move the low peak;
the real flat-top's own sweep is as uneven as the model's on the eight
notes available.

Applied: a -2.5 dB, Q 2.5 dip on the summed microphone pressure at each
construction's own air mode (g21's lowest mode as the Shape and Wood place
it, so it follows the construction as the fixed 125 Hz refinement of
2026-10-09 could not), after the balanced microphone observation blend
approved the same day, which had not removed the sweep's air-mode excess
(the Dreadnought's G2 still +3.1 dB over the blend, the Auditorium's G#2
+5.5). The dip is the same kind of capture refinement the user confirmed
as "less boom" on 2026-10-09. It touches neither the measured body data,
the piezo's saddle force, parameters nor layout. Every construction but
the Parlor takes it, by the air mode's frequency (under 117 Hz: the Jumbo's
at 84-91 Hz, the Dreadnought's at 94-101, the Auditorium's at 106-113; the
Parlor's at 121-128). The Parlor's A#2/B2 lift (+3.5/+5.3 dB) is as large
but stays: its margin on the cross-phrase construction loudness fixture
(Parlor Spruce Finger at 2.87 of the 3 LU allowed) has no room for the
0.2 LU more the dip costs that fixture's phrase than the calibration
phrase, and that tolerance is not loosened to fit a refinement.

A second candidate, 0.7 of the flamenca's Q on the plate modes between 350
and 900 Hz, measured well alone (A#4 +9.8 to +8.0 dB) but was dropped when
this branch merged main: the model and parameter consistency audit above
pins the radiation to each mode's measured damping, and the approved blend
states that no physical damping change is part of it. The mid peak and
hole stay as measured. A deeper dip (-4 dB) was tried and sized back: with
its level restore it put the Parlor past the fixture's tolerance, and the
-2.5 dB dip takes no restore at all.

Measured on the sweep over the merged main (neighbourhood deviation,
velocity 96, Finger): the Dreadnought's G2 +3.1 to +2.0 dB and E2 -4.3 to
-3.1, F#2 +4.3 to +3.7; the Auditorium's G#2 +5.5 to +4.6 and A2 +2.7 to
+1.9 (its Maple box's A2/A#2 +3.8/+5.1 to +2.8/+4.3); the Jumbo's E2 +2.6
to +2.3; RMS deviation 3.71 to 3.63 on the Dreadnought. The default cell's
stereo phrase loses 0.24 LU (-27.5164 to -27.7532 LUFS, inside the
construction loudness contract), the dipped constructions were re-levelled
to it by `Tools/CalibrateConstructionLoudness.py` (new `--shapes`), and
the Parlor's Finger and Thumb cells keep their gains. Against the embedded
recordings the descriptor loss moves within one percent of main's: the two
picked archtop sets closer (-0.7% and -0.9%, attack and body terms), the
eight finger flat-top notes further (+0.6%, the attack term). This is a
measured smoothing; the listening verdict came the next day (the
2026-10-12 entry above: the user preferred this engine, B, over main, A,
on the blind pack), and the numbers here are not what decided it.

## 2026-10-11 — a Sustain switch beside the pedal

The user asked for a sustain mode against the normal one, where a key-up
mutes its string, as a switch a host can automate, with the sustain pedal
doing the same. The engine already had the pedal's hold per channel, so
the switch is that hold on every channel at once (`setSustainHold`), with
the pedal and the switch letting go independently: the same `letGoUnlessPedalled`
path serves a pedal-up and the switch going off, so a channel whose pedal
is still down keeps its notes either way.

Two readings of "raise the finger" were considered. Lifting the fretting
finger and letting the string ring at its open pitch is physically what a
careless release does, but it would turn an arpeggio over a held chord
into open strings nobody played; a guitarist letting a chord ring keeps the
shape held. The switch therefore keeps the hand on the fret, exactly as the
pedal does, and is documented as such. The switch is a playing control, not
an `EngineParameters` member, and takes effect at the start of the block it
changes in, before that block's MIDI, so a key-up in that block is held
when the switch came on with it. Like the pedal it never catches a key-up
already in its release window.

Verified by bit-exact comparison against the pedal in the Performer suite
(on, off, under Gather Chords, under an MPE member's pedal, on channel 6,
and under Reset All Controllers), by the plug-in's parameter contract
(appended, automatable, off by default, AU version hint 12) and by a
hold/release sequence through `processBlock`. No sound change: every
existing suite's output is unchanged, since off is an exact no-op.

## 2026-10-11 — restrained sliding-finger roughness

The requested moving-finger sound is confined to actual longitudinal contact
on held wound strings. It follows continuous speaking-length motion, using
its own deterministic roughness stream and the existing Release Noise amount.
Ordinary notes, stationary hands, plain strings and MPE member tension bends
receive no new noise. Existing hammer/pull and release contacts remain.

The source is an authored, deliberately quiet transverse approximation.
Handling-noise research supports the speed dependence but does not identify
our string set's wrap pitch, absolute force, or a full longitudinal mode bank.
The initial level was reduced a further 8 dB following the user's instruction
not to overdo it. Parameters, defaults and layout are unchanged. See the
[model, measurements and validation](research/fret-motion-2026-10-11.md). This local
candidate has no new listening approval, push, merge or install.

## 2026-10-11 — continuous hand geometry and material-driven Wood

The user requested another implementation pass, extending the scope beyond
five changes to open/fretted behavior, remaining limitations and Wood. This
candidate corrects plain-steel stiffness, expresses shared hand travel in
metres, follows a continuous posture through rests, makes damping contact
fractional, and uses actual stopping geometry for release and vibrato.
Wound-string release brushes follow continuous relative slip speed where
the front end supplies release velocity. Rack uses the nominal brush.

The Wood audit found authored species factors but no material mass in the
bridge residues or broadband conductance. Representative density and
orthotropic elastic constants now drive an effective plate substitution,
including coupled air/top participation. Unmeasured species damping is not
invented. The supplied Maple/Mahogany article's numerical claims could not
be traced to a primary experiment; primary acoustic-guitar studies support
treating mass, stiffness, instrument geometry and component role separately.
The [Wood report](research/wood-materials-2026-10-11.md) records those sources and limits.

These changes are physically motivated and independently checked, not a
new listening verdict. Parameters and layout stay unchanged. Construction
levels are recalibrated, and review audio includes native and matched Wood
comparisons plus the stronger physical piezo-preamp saturation found at
extreme bridge plucks. The [candidate report](research/material-gestures-realism-2026-10-11.md)
records validation, corrected test references and remaining limitations.
Approval and merge instructions for the preceding candidate are not treated
as listening approval of this new one.

## 2026-10-11 — physical-hand feedback and continuous dynamics

The user liked the five physical-hand changes and requested continuous
dynamics instead of four velocity layers. The four values were listening
score probes, not synthesis layers; the demo now follows a smooth crescendo
and diminuendo on one string. The force/contact model remains continuous.

The audit found one real discontinuity in repeated-note variation: its force
residual switched off whenever velocity differed from the preceding stroke.
It now fades smoothly with the commanded force difference and elapsed hand
memory, retaining the existing bounded, mean-one residual and protecting
deliberate accents. The fade is an authored performance policy, not a fitted
motor-control law. No parameters or layout changed. The user subsequently
approved the continuous candidate and explicitly requested that it be pushed
and merged to main. This is user approval of the candidate, not an independent
perceptual measurement. See the [implementation and continuity evidence](research/physical-hand-realism-2026-10-11.md#follow-up-continuous-dynamics).

## 2026-10-10 — quiet strokes and repeatable construction selections

The user asked for more dynamic range, genuinely quiet low velocities, and a
check that Wood/Shape round trips recover the same construction. The fitted
brightness depth had also changed the pluck-force exponent to 0.766875,
boosting soft strokes. Playing force now follows normalized MIDI velocity
squared, independently of brightness calibration. The physical contact sees
that lower force; this is an authored response, not a fitted guitar velocity
law or an output attenuator. Full velocity keeps its force reference.
Finger's effective edge follows an independent fixed nominal-force response
to retain the established release timing and soft-to-hard colour. Holding
that edge constant at the much smaller force failed valid articulation
checks; the accepted response passes all eight original per-note gates.
Its exponent is authored to preserve that response, not a measured skin law.

The audit also found direction-dependent floating-point endpoints in the
construction level references and string delay follower. They now use the
existing control-glide completion rule and reach the exact target. Body and
bridge coefficients themselves did not accumulate changes. Silent round
trips and cleared-wave tests are sample-exact; a guitar still ringing retains
its physical waves and natural performance variation remains intentional.

[The measurements and regression scope](research/dynamics-construction-2026-10-10.md)
record the quieter layers, pitch/timbre limits, and the construction witness.
No listening preference has been established for this new velocity response.

## 2026-10-10 — picked wound strings keep their top end short: heard and approved

The user heard the blend (winding friction 4.5e-4) blind against main
([the report](research/string-hf-loss-2026-10-10.md), section 12). They would take
the blend except on picked notes: "B absolutely not" on the picked open
strings, rated 3 against main's 6. The rest was close. They asked for
something between the two that keeps main's picked notes.

The picked wound strings' 4-16 kHz rang 16-27 dB over main's for 0.4 s.
Friction's loss grows linearly with frequency, while the bending loss it
replaced grows as the cube. So the wound strings keep both:
- half the blend's friction, 2.25e-4;
- half main's former bending loss, 0.0175, in place of the plain steel's.

Picked, their 4-16 kHz over 0.05-0.4 s matches main within 0.1 dB.
Fingered, brightness sits halfway between main and the blend. No loss law
depends on what plucked the string.

Heard blind against main (`3a86286` against `0adcfd2`, on the strumming song
and the open, picked and wound passages), the listener approved it. They
preferred it on the picked open strings and on the wound strings, and had
no preference on the fingered open strings or the strumming. Every track was
rated 5 against 5.

## 2026-10-10 — string loss angles: heard, and a blend asked for

Work package A gives the strings constant loss angles in place of the wound
strings' by-ear cube-law bending factor ([the report](research/string-hf-loss-2026-10-10.md)).
The user compared its candidate, winding friction 1.3e-4, with main, blind
(section 11):
- **Overall:** approved.
- **Preferred main:** the open strings, fingered and picked; the wound
  strings; and the strumming song.
- **Preferred the candidate:** two songs and the piezo passage.
- **Comments:**
  - the candidate was "too much" on the picked open strings and on the
    wound strings;
  - main was too bright on the fingered open strings, which "might sound
    better if more blended" with the candidate.

They chose a blend, then a short blind A/B. The blend is friction 4.5e-4,
whose brightness sits 0.44-0.58 of the way from main to 1.3e-4 on the
committed source. Its construction tables were regenerated by their tool.

The blend exposed three test failures, each fixed at its cause:
- the constant-loss section's corner set, which already missed at
  untested middle String Ages, now covers them;
- the piezo clip test's drives now start where the less peaky strum clips;
- String Age automation, whose step grew five times, now glides within a
  fixed deadline.

The blend is the candidate for that A/B. It is not a listening verdict, and
1.3e-4 stays the documented alternative until the A/B decides.

## 2026-10-10 — bridge-hand damping keeps its time scale under pitch movement

The hand's high-frequency loss was applied once per vibrating-string round
trip but calculated at the original MIDI pitch. A raised slide or tension
bend therefore shortened the hand's decay time beyond its existing mapping.
Both the main string and retained-wave CC2 path now calculate that loss at
their own current/captured frequency. No calibration or control changes.

Across 324 slide-versus-equivalent-fret comparisons, the maximum mismatch in
added hand decay falls from 51.0249 to 0.00194243 dB/s; the hand-rate variation
under pitch changes falls from 127.101% to 0.000480667%, on the 2026-10-06
baseline and again on main `844cf2f`, where it was rebased. Renders without
hand pressure stay byte-identical. This is a
physical consistency correction, not a listening verdict or a new recording
fit. Local before/after phrases and the Rack integration workflow are documented in
[the evidence note](research/palm-mute-pitch-2026-10-06.md).

## 2026-10-10 — the strings end on the bridge: heard and approved

The user asked to develop the physical-model evaluation's proposals: no new
parameters, existing ones refined, and audible improvements and important
missing phenomena first. Finding 1 was that the strings ended on a spring to
ground, DAFx-26's fixed-end saddle-to-pin tail at a 3.25 mm stub. Above each
body mode it resonated with the body's mass and drained the strings at 6 to 34
times the bridge's own conductance. On a pin bridge both ends of that segment
are on the bridge, so it now presents nothing, and the strings drain into the
measured bridge alone ([the report](research/saddle-termination-2026-10-10.md)).

Two by-ear choices had been heard through that spring, and both were carried
forward to the level that was heard:
- **The release thump.** The 2026-10-01 spring-back share of 0.8 now reaches
  the body 4.8-5.1 dB louder, so the share falls to 0.45.
- **The Dreadnought anchor's air ratio.** It was chosen at 98 on 2026-09-24,
  when the listener heard the air transient at 99 Hz. It is now 109, which
  puts A0 at 94.2 Hz, where both recorded dreadnoughts ring, the 94 Hz
  experiment the 2026-10-02 entry had held back because the spring kept the
  transient off the pole. T1 sits at g21's measured 178.5 Hz under the same
  detune, 176.3 Hz.
- The anchor's other by-ear values are unchanged.

The listener heard main against the change in a blind, level-matched A/B
built by `Tools/BuildRealismListeningTest.py`. It covered the five realism
songs dry, plus low notes on the Dreadnought, Parlor and Jumbo, held chords,
the release thump with Finger and Pick, and the Auditorium on its mono
microphone. The listener preferred the change on 9 of 12 passages and
recorded "approve candidate".
- **Preferred for main:** open-road strumming (naturalness 6 against 4) and
  the body-transition study (5 against 4).
- **Comments:** the Parlor's old version was "very boomy", both were
  "maybe too boomy in certain frequencies", and the pick thump would be best
  "between A/B but closer to B", the change.
- **Blindness:** ten votes were cast blind. Two, the repeated-note groove
  and the mono Auditorium, were saved again after the reveal, and both favour
  the change.

The strummed chords measure 3-5 dB more at 63-160 Hz than main. That is
re-checked after the capture voicing's refit, which is predicted to take
3.1-3.5 dB from 100-125 Hz, before anything by ear is changed.

## 2026-10-10 — a two-microphone Room: heard and not adopted

A room fed both microphones of the spaced pair was tried: a gap-free late
field from 9 ms, side reflections placed by time, a spaced pair's
diffuse-field coherence, and absorption designed at the room's own rate
([the report](research/room-2026-10-10.md)). The listener heard it against the
earlier room in a blind, level-matched A/B of the five realism songs at
Room 0.5:
- evening fingerpicking: the earlier room, naturalness 6 against 4;
- connected melody and repeated-note groove: the earlier room, with equal
  scores;
- open-road strumming: no preference.

All four votes were blind, and the listener's decision was to keep the
baseline. The room merged with the bridge work before that verdict was
applied, and was reverted afterwards. The report remains the record.

## 2026-10-10 — physical-model corrections from the evaluation

These are numerical corrections. Only the bridge work above was heard.
- **Glides settle exactly.** Body, Width and Output used to stall on a
  subnormal near 7e-43, slowly wherever the host does not flush subnormals.
  They now snap to their target like Piezo Mix.
- **Shape's plate modes take the top's mass.** A plate mode keeps its
  continuous residue when its pole moves, so its peak goes as residue x Q / f.
  The old law scaled the residue with the area, putting plate peaks at A^2.
  The residues now follow 1/A, and at the bridge heave 1/A, cross A^-1.5 and
  rock A^-2. The Dreadnought is bit-identical; the other Shapes move as the
  README's release history says. Not heard on its own.
- **Constructions re-levelled.** `ConstructionLoudnessData.h` was rewritten
  by its tool for the bridge and the plate law. Every construction and
  Picking is within +-1 LU and every native strum within its 9 dB guard. The
  default construction plays 1.28 LU quieter until the capture voicing's
  refit restores its level.
- **Calibration tools compare like with like.** Each recording is now scored
  against the capture it matches, not the L/R average of the spaced pair,
  which cancels a band neither microphone lacks
  ([the record](research/capture-observation-2026-10-10.md)). No shipped voicing
  changed. The refit is planned after the string-loss work and will be heard
  against the voicing approved on 2026-10-09.
- **The listening builder matches across gating jumps.** It now finds a
  whole-file gain inside the unchanged 0.05 LU tolerance on quiet passages,
  where it used to oscillate.

## 2026-10-10 — remove the Bellido 1978 (Classical 78) guitar model

The user asked to remove the Classical 78 model completely, with the code and
parameters only it used. Remove the Bellido 1978 Model (Mores archive g35, a
classical guitar strung with steel): its measured body and bridge banks, their
bridge-radiation twins and cedar wood reference, its two microphone peaks and
trim, its pluck-polarisation, release and sustain policies (the 2026-10-09
Classic choices), the player-contact body loading only it enabled, the
broad-loss corner scale and fresh-energy matching only it used, and the
Bellido half of the 2026-10-02 model-convergence voicing. The Original keeps
the brightness tilt that voicing gave it, now `microphoneTiltGain`, so its
sound is unchanged.

Compatibility follows the earlier retirements. The desktop `guitarModel`
parameter keeps its ID, AU version hint, index and two choices as a hidden,
non-automatable legacy slot beside the three already there, so hosts that
address parameters by index keep every later one; nothing reads it, and a
session that chose the Bellido reloads every other setting on the Original.
The Rack Extension keeps its released `guitar_model` property inactive, as
Maremba keeps its retired ones. The 2026-10-02 convergence, 2026-10-07
Classical capture and 2026-10-09 Classic attack/sustain entries below remain
as history; they no longer describe a shipping guitar.

This is a removal: it adds no listening decision and no CPU claim. Matched
native renders of every remaining construction and control case are
byte-identical (see [the removal record](research/classic78-removal-2026-10-10.md)).

## 2026-10-09 — remove unavailable feature code and archived experiments

The user requested a project cleanup and explicitly chose removal of archived
experimental source too. Remove the shipping-zero axial, direct-radiation,
impact, contact-noise/click and end-correction paths, their inactive calibration
fields and obsolete tool interfaces. Remove archived prototypes and patches,
while preserving current scientific references, saved-session compatibility,
historical reports and released packages.

The accepted microphone, Classic attack and gentle-warming sustain choices
remain. Matched native renders are byte-identical across 280 construction and
control cases. This establishes sound preservation within that test coverage;
it adds no listening or CPU-speed claim. See
[the cleanup record](research/project-cleanup-2026-10-09.md) for scope and validation.

## 2026-10-09 — reduce microphone boom and adopt the selected Classic attack and sustain

Original Auditorium's close/mono contour emphasized the played A2 fundamental,
rather than a freely ringing body mode. Remove its 125 Hz presence peak and
lower its low shelf, with a scalar correction for the reference phrase. The
user confirmed less boom. Classic's revised capture contour alone remained
banjo-like; retain the measured bridge/body and record that limitation.

The user preferred the fixed physical-string pluck direction and identified
the remaining cue as a sharp or tinny attack. Removing the Pick kinetic
release entirely was too dull. The smaller half-share comparison was rated
"Natural guitar attack"; the full-slip Thumb was described as improved and
requested to remain as is for now. Adopt those Classic-only release choices
by ear, preserving Original/Finger arithmetic and measured construction data.
Production uses the new release's actual work, followed by the existing fresh
direction-energy and retained-wave merge contracts. Diagnostic energy matching
is not a new production source of work.

The accepted-attack checkpoint passes all 75 suites, strict default/extended C++17,
216 phrase checks and the existing Pick level policy. Canonical source and
renderers match that tested snapshot exactly; nine affected suites pass again.
Incorrect-source negative controls demonstrate the new release checks. See
[the investigation](research/microphone-resonance-2026-10-09.md) and its compact evidence
for scope and tradeoffs. These checks verify implementation and the selected
audition's transfer, rather than complete realism across every construction.

The user then authorized sustain exploration and identified the remaining cue
as "Tone stays too static as it fades". They selected the gentle broad-loss
corner option (0.75 of the previous value) for both Pick and Thumb. That
Classic-specific intrinsic profile is now applied, including Finger and
sympathetic strings, so a held string keeps its loss when the UI technique
changes. Original keeps its previous profile. Runtime loss, phase fitting,
configuration keys and completed dispersion-design validity agree on the
active configured model; existing pitch/B tolerances remain intact.

The current adoption passes all 76 suites and 12 affected canonical checks.
All 221 reviewed non-Docs source/build/test/tool files and both renderers match
the frozen tested snapshot. All 216 phrase levels, 360 native strums and the
existing Pick headroom policy pass with the same guards. The final calibrated
Pick/Thumb traces reproduce the selected experiment's physical waves and fade;
output gain changes preserve its harmonic evolution. Finger's broader transfer
is checked separately and has no inferred listening verdict. See
[research/classic78-sustain-integration-2026-10-09.json](https://github.com/protocodus/virtual-instrument-acustra/blob/1023937601cc7973785dd912addec3f5481273d9/Docs/research/classic78-sustain-integration-2026-10-09.json).

The new final sustain construction player covers all 24 guitars, all three
techniques and both affected microphones: 144 cells and 288 bass/upper phrases
with the same playback gain. All 144 Original native/PCM phrases remain exact
to the previous accepted-attack checkpoint. File, score, source-freeze and
browser checks pass. The focused final sustain player supplies applied
Pick/Thumb audio alongside the immutable selected experiments. These records
provide full construction review coverage without claiming a listener has
accepted every construction. Earlier players and their frozen evidence remain
preserved as historical checkpoints.

## 2026-10-08 — reduce ring indexing, retain scalar bridge behavior

Version 1.1.2 replaces delay-index wrapping loops with an unsigned power-of-two
mask, preserving the physical and active ring slots for negative indices too.
The Rack adapter separately reduces unused output and control work. Combined
SDK screening reduced median mean callback cost by about 3.8–4.7% across three
workloads; those short SDK runs do not establish a desktop percentage or prove
high-rate callback deadlines. The demanding 192 kHz/4x bend case still misses
its budget in some blocks.

A broader paired bridge SIMD guard was exact but slower in SDK screening, so
it was removed. An exact per-process sample-rate ratio hoist also failed to
improve its comparison and was removed. Keep the rejected snapshots and raw
runs; do not repeat them as presumed wins. No capture, solver, coefficient,
precision, timing or voice-scheduling changes are included. See the
[CPU report](benchmarks/cpu-optimization-2026-10-08.md) for absolute timings, parity scope,
remaining limitations and validation evidence. This is a numeric optimization,
not a listening-based sound change.

Release CI also exposed three pre-existing GCC shadow warnings in the
extended-rate C++17 target. Rename only those locals and retain `-Wshadow
-Werror`; changing warning policy or arithmetic is unnecessary. Preserve the
first macOS build and create a fresh build number from the corrected source.

## 2026-10-08 — keep pitch geometry and restored parameters consistent

The follow-up audit found an incomplete voice-configuration cache key. A legal
extreme MPE member bend can hold the output at the waveguide's frequency limit
while a manager slide still changes the string's physical length. The old key
then reused stiffness, longitudinal and loss coefficients from the previous
geometry. The key now includes exact sounding length, speaking fret and loss
design frequency alongside its existing inputs. Cached and forced
configuration must agree even when the final frequency is unchanged.
For example, E2 with a -48-semitone member bend and a manager slide from
0 to +0.5 semitones stayed at the lower pitch limit while its cached delay
target lagged the recalculated target by about 42 samples at 48 kHz. This
repairs a bounded-pitch edge case, not an authored change to the normal tone.

Malformed saved parameters also needed handling before JUCE state replacement:
an explicit NaN Output value could mute the instrument and an invalid Room
value could survive another save. Non-finite saved values now use the declared
parameter default; missing legacy Room and Release Noise still restore their
intentional silent values. Legacy Body Material values are bounded before
integer rounding so extreme finite inputs migrate deterministically.

The cache regression covers 24 upper/lower pitch-limit cases across both
models at 44.1, 48 and 96 kHz and fails against the preceding revision.
A separate 36-case comparison with that frozen revision preserves every
stereo and pickup sample over 884,736 frames of ordinary notes, slides,
member bends, pressure, re-plucks and releases, including all three picking
techniques and dry/Room 50%. Malformed-state tests check declared defaults,
modern Capture precedence, finite re-save/reload and legacy wood endpoints.
All 70 DSP/tool tests, both native host suites and the C++17 compatibility
build pass; Linux VST3 and Standalone builds also succeed.

## 2026-10-08 — preserve modal cancellation in microphone correction

The body/capture audit found that Original's per-mode microphone weighting
could turn an intended low-mid cut into a boost. Its existing six-section
contour now filters summed microphone pressure, with double precision for
accuracy at high host rates and bank-local histories through construction
fades. The physical resonances, bridge and string excitation are retained;
Classical 78 keeps its microphone contour and float arithmetic.

Queued construction tuning now observes the configured bridge instead of a
hybrid of that bridge and the latest host request. Output scales existing
room energy together with the dry microphones. Microphone construction gains
are refreshed; Pick piezo trims on both models fall 0.11–0.33 dB to restore
the existing headroom allowance. The fixed seven-sample pipeline remains.

Matched native renders show less low-mid emphasis around B3–G4 and a restored
weak B4 fundamental; phrase balance moves little. This is not a uniform bass
cut or a claimed listening win. The velocity and sample-rate tests now isolate
their mechanisms from microphone coloration and different random attack
waveforms, while retaining their original reference thresholds and adding a
native brightness check. Evidence, tradeoffs, reproducible comparisons and
validation are in the [body/capture report](research/body-capture-2026-10-08.md).

## 2026-10-07 — reduce repeated work while preserving the new model

The CPU pass keeps the published natural-performance sound and MIDI behavior.
Profiling traced dense Gather spikes mainly to repeated attack construction,
especially Pick Gaussian evaluation. Pure pitch geometry is now cached by its
complete exact inputs; re-pluck work and merge passes share their already
computed fractional alignment using existing scratch storage. Pick Gaussian
tails use exact binary64 saturation only under nearest rounding, with the
original libm path for other modes and the complete contact edge.

Final audio/state comparisons use each frozen revision's own headers and
matched toolchains. Timing is measured separately with inherited denormal
handling and the FTZ/DAZ mode used by JUCE, because that setting changes Pick
cost substantially. No sound-quality switch or reduced physical model is
introduced. Results, deadline limits, libc diagnostic side effects and platform
coverage are recorded in the [CPU report](benchmarks/cpu-optimization-2026-10-07.md).

## 2026-10-07 — connected performance gestures with ordinary MIDI playability

Following the request to implement the proposed realism work while keeping
the instrument easy to play, four small mechanisms are enabled together:
Finger burst bandwidth follows actual contact release, recent strokes share
bounded hand position/pressure, note endings use a local relaxing contact,
and Classical 78 receives a fixed authored player-contact loss. No new panel
control, saved parameter, lookahead or pitch drift is introduced. Explicit
velocity/MPE intent, sustain and the global 1/32-note join remain authoritative.

The bass Finger attack correction is measurable but not an across-the-board
recording-score improvement. Original's known Finger total changes +0.12%,
Classical 78's isolated contact total −1.20%, and unknown-tool Martin transfer
worsens. The release/body assumptions and correlated hand statistics are
authored, not fitted human measurements. The hand's convex blends reduce
marginal level scatter, which is evaluated at native phrase levels rather
than concealed with per-note makeup. A rejected release prototype left a
static deformation and late tick; the selected relaxing contact avoids it.

Independent review also corrected continuous body-residue scaling and
preserved queued gesture/direction snapshots. Validation, exact ablations,
recording tradeoffs, listening material and CPU measurements belong to the
[natural-performance report](research/natural-performance-2026-10-07.md). This records
an implementation decision with signal evidence, not a claimed listening win.

## 2026-10-07 — Classical 78's close microphone capture

The user identified an unnatural G4 emphasis and requested its cause rather
than a one-note fix, explicitly allowing microphone changes. Fresh raw g35
measurements confirm the prominent pressure response beside the soundhole
at 10 cm; the fit does not invent or over-amplify its peak. The sustained
sound follows the played note, and removing the static pluck preload does
not resolve it. Phrase loudness makeup further emphasizes this register.

Classical 78 now applies two broad microphone-output sections, 500 Hz
−6 dB and 1.4 kHz +6 dB, both Q 1.2. This is an authored, recording-supported
capture contour, not an exact reconstructed distant microphone. It filters
the summed pressure, preserving complex modal cancellation and all physical
poles/residues. Original is unchanged. Filter histories follow each bank
through reset and model/construction fades; Bellido's microphone levels are
recalibrated while its absolute pickup reference is preserved to rounding.

Eleven capture alternatives were retained. Direct relocation to the measured
bass-side bridge microphone, broad high shelves and copied Original voicing
had poorer transfer. The selected native correction improves overall
descriptor scores on Eastman Finger/Pick and Martin, and on each pitch
register; G4's harmonic balance improves while its total descriptor score
still worsens 0.90%. No listener preference is inferred. Matched native
listening, calibration, tests, CPU evidence and the limits of two-way room
coupling are recorded in the [capture report](research/classical78-capture-2026-10-07.md).

## 2026-10-07 — Finger release compared with real recordings

The renewed goal explicitly requested audible realism benchmarked against
real recordings. Finger now applies the existing 0.2 mm release slip in full,
retaining the displacement's AC-spread normalization. Thumb keeps its
selected reference ratio, and Pick is byte-identical. This is an isolated
revisit: earlier full-slip experiments bundled Thumb and/or a weaker burst
and assessed Finger against a picked-note velocity target. That target does
not identify a Finger law and is not reused here.

Verified Eastman Finger descriptor error falls 5.25%/5.11% on Original/Bellido;
upper-partial balance moves about 2.3 dB closer on most pitches and repeated
takes. All known picked-note scores remain exact. Aggregate six-player
GuitarSet spectral, convergence and chroma errors improve, with mixed clips.
Martin's brighter, unknown-tool recordings worsen 3.52%/1.84%, including
spectral/body terms, and bass attack noise remains substantially excessive.
Those transfer tradeoffs are retained rather than treated as listener votes.

The darker tone exposed existing hand-back loss and live-tuning anchor-force
steps. Bounded finite ramps preserve their physical targets and original
audio limits, including reset and interrupted-retune cases. They add small
inactive checks, whose runtime cost is included in the final benchmark.

The selected change is a Finger contact-spectrum improvement; no universal
realism verdict follows. The [recording report](research/recording-realism-2026-10-07.md)
records paired real/before/after audio, source integrity, exact assumptions,
individual results, CPU measurements and regression verification.

## 2026-10-07 — audible gesture realism with bounded runtime cost

The user requested clearer audible realism improvements with CPU cost in
mind. Automatic return strokes now reverse their fresh parallel string
release and contact sources; scheduled notes capture direction, while old
waves and travelling packets retain theirs. This is an authored gesture
approximation, with no listener verdict inferred.

Attacks now follow slide-adjusted length/fret geometry and tension-bend
release speed. Queued attacks use controls at contact, and non-48-kHz Pick
repeats refresh their reference grid through an exact attack-configuration
cache. Existing filter histories remain intact. Ordinary unbent tone is
byte-identical over 162 final comparisons. Matched musical renders show
substantial changed strum/slide audio; common native levels are preserved.
Implementation, listening provenance, CPU protocol and validation are
recorded in [the gesture report](research/audible-realism-2026-10-07.md).

## 2026-10-05 — lower CPU with exact audio preservation

The user requested lower CPU usage while preserving sound quality. Fixed
derivative and string-delay geometry now use exact input-bit caches, while
x86-64 GCC/Clang SSE2 builds advance each bridge mode's heave/rock pair in
two double lanes. Signal history, recurrence grouping and serial mode sums
retain their original order; other targets keep scalar bridge processing.

Frozen before/after comparisons pass 320 GCC configurations and 35 Clang
configurations with identical audio bits and public states. All ten freshly
rendered demos match the preceding global 1/32 release archive byte-for-byte.
Across 18 cloud callback configurations, median processing-time reduction is
14.3% with GCC and 4.8% with Clang; the 48 kHz/128-frame GCC tremolo case
improves 17.0%. Twenty targeted suites and the native host-tempo suite pass.
These measurements preserve the existing sound; they establish no new
listening preference. See [the protocol, results and provenance](benchmarks/cpu-optimization-2026-10-05.md).

## 2026-10-05 — a global 1/32-note release window

The user proposed joining neighboring tremolo notes, chose a gap of up to
one 1/32 note, then directed: "ok lets use 1/32 everywhere for now".
Every ordinary Note-off now ends MIDI ownership immediately while physical
damping and its release touch wait for that musical interval. An eligible
same-pitch/channel stroke on the same string within the inclusive window
cancels the pending damping and uses the continuing-string contact.
Unrepeated notes therefore also ring for the extra interval.

Host and offline-score tempo determine the duration, with a 120 BPM fallback;
live tempo changes preserve the remaining beats. Note-on timing, Gather and
reported MIDI latency retain their existing behavior. Pedal-up and explicit
All Notes Off/All Sound Off keep their direct controller semantics. The
window is an authorized performance rule, not a measured finger-contact
duration. This supersedes the immediate ordinary key-up contract recorded
below; the continuing-string work and Recuerdos holds remain. See
[the implementation and comparison protocol](research/release-join-2026-10-05.md).

## 2026-10-05 — one continuing tremolo string and Recuerdos articulation

The user reported that Recuerdos sounded robotic and plucky, then clarified
that a new hit should merge with the already vibrating string. The preceding
contact correction still kept independent old/new string branches and did
not fulfill that physical interpretation.

Elapsed same-pitch normal-string repeats now keep one waveguide and bridge
port per physical string. An ideal stopped contact passively conditions the
existing local displacement and cyclic motion; the new release adds to that
continuing wave, preserving its phase and filter histories. A shared force
gain bounds sampled wave-energy growth by the nominal new release's work.
This is a conservative authored work map, not a measured finger trajectory
or whole-instrument passivity proof. Different-pitch plucked refrets retain
the provisional tail transition.

Recuerdos also interpreted every written short melody duration as a damping
gesture. Its melody now remains held through the thumb slots until the next
melody attack, with pitches, onsets, velocities and accompaniment unchanged.
The MIDI contract stays explicit: Note-off begins damping unless sustain
holds the note. No timing jitter or widened random force spread was added.
See [the implementation and comparison protocol](research/recuerdos-tremolo-2026-10-05.md).
The comparisons do not establish a listening preference; no new user verdict
has been recorded yet.

## 2026-10-05 — repeated-string contact and sample-accurate release history

The user requested more realistic repeated strumming of one string, especially
tremolo. A same-pitch re-pluck now conditions the captured old wave at the new
fractional contact point before the existing release starts. A minimum-energy
constraint in the sampled slope norm removes its old displacement there without another force,
position or noise draw. It retains the existing tail loss, avoiding the old
shift-and-average projection's undamped near-node accumulation. The sampled
energy identity is a numerical guard, not a whole-instrument passivity claim
or a listening verdict; the separate-tail transition remains provisional.

Delayed releases also now record their actual sample rather than the block's
starting timestamp. A negative-first equal-velocity regression reproduces the
old audible difference between scheduled and immediate releases at the same
sample. See [the implementation and listening protocol](research/repeated-pluck-contact-2026-10-05.md).
Fresh before/after audio uses identical scores and common gain; no user verdict
on naturalness has yet been recorded for this change.

## 2026-10-04 — ten-change candidate accepted; finger movement needs fret noise

The user listened to the original-song A/B package comparing
`567cf692b975addeded686b38f161b95ea212691` with the ten-change DSP candidate
`9dc7ac9fbb26f44fbbafad987d8c3539d4681c19` and said:

> candidate passed everywhere. just in connected melody - there should be probabyl some fret noise caused by moving finger

This accepts the existing candidate across the passages and requests a small
follow-up in the connected melody. It is the user's qualitative verdict;
no naturalness scores, exported voting JSON or recording-loss improvement
are inferred from it.

Explicit finger transitions now include brief, filtered fret friction. Its
independent random stream does not consume picking or key-up draws. Wound
strings and longer movements get a larger roughness share. The smooth contact
and friction together retain the same at-most-2% source slope-energy budget,
begin/end at rest, travel through the string/body, and remain attached to the
old wave if a re-pluck retains it. The level/spectrum are authored listening
choices, not fitted measurements of a fret-motion recording.

A new focused A/B compares the approved candidate with this addition on
Connected melody, in Dry and Studio room modes. Only that passage requires
another vote. After this focused package was delivered, the user instructed:

> otherwise - switch to candidate and push

This authorizes adopting and publishing the current candidate, including the
fret-friction follow-up at `ace1ab6660a69ad03c984cfaa6466975c5e6d42b`.
No separate scores or exported votes are inferred. The follow-up passed seven
affected native tests and fourteen browser checks in each review layout;
direct-file navigation was skipped because managed Chromium blocks it.
The other four demo songs remain byte-identical in both Dry and Studio room
modes. Both connected-melody pairs are matched to the same measured LUFS.

## 2026-10-02 — Rack design source and string display correction

The d8/d9 Rack builds selected the SDK main checkout, which still held the
older 6U cedar/ebony artwork. The approved spruce/rosewood panel and padded
7U controls were in the separate `codex/acustra-control-spacing` worktree at
`b28a7bb`. Installed, staged and source panel hashes were identical, so the
rollback came from source selection, not a stale installation. The fretboard
had also been implemented only in the JUCE editor and was absent from Rack.

The corrected Rack candidate restores that design, preserves the existing
control positions, and extends the device to 9U with six physical strings and
frets 0–20. It consumes the shared engine's read-only string activity observer;
transient RT properties carry frets, held/released/sympathetic state, harmonic
status and quantized reaction-force activity. Animation uses 24 Hz publication, plus immediate wake/reset updates,
with cached static art and no extra per-sample synthesis.
The build records the Rack design source and the current DSP snapshot as
separate inputs, and validates both consumed GUI formats and installed assets.
This correction retains the reciprocal brightness voicing and 0 dB default.

## 2026-10-02 — bring each model about a quarter toward the other's brightness

The user requested that Original and Bellido 1978 move about 25% toward each
other after comparing their brightness. This is an artistic voicing request,
not evidence that either measured guitar or its bridge is wrong. A small
reciprocal logarithmic tilt brightens Original and warms Bellido by 0.4375
dB/octave around 1 kHz, bounded at 60 Hz and 10 kHz. It changes each completed
radiation mode's complex residues once, after the high-frequency continuation
has been generated, so the continuation is not colored twice. No second
instrument, mode, output filter or per-sample operation is added.

Matched renders cover Dreadnought/Spruce and Auditorium/Mahogany, all three
picking styles, ten notes and both microphone captures. Over 3–500 ms, the
mean treble/low energy gap moves from 5.60 to 2.97 dB: Original moves 23.95%
and Bellido 23.10% toward the other. Stereo and mono, individual notes and
later decay windows differ; 25% is a broad brightness target, not a waveform
crossfade or a promise for every note. Tools/FitModelConvergence.py records
the metric and analytical seed separately from the actual modal renders.

Each model keeps its bridge feedback, string calibration, poles and mode
counts. The mode residues retain their phases and relative microphone
proportions; the phase of their sum can change. Paired corrected/bypass
renders at 48 and 96 kHz check identical physical bridge observers and
dedicated piezo samples while microphone audio changes. Construction loudness
trims are regenerated separately to keep the captures and models level with
the updated default; Main's piezo level follows that calibration, while its
pickup tone and the dedicated piezo output do not change. This preserves the
requested 0 dB plug-in gain default.

## 2026-10-02 — natural harmonics preserve available strings and ringing repeats

D6 can sound as the G string's sixth or D string's eighth harmonic. The
allocator preferred the sixth even when G was held and D had just been
released, dropping the held G unnecessarily. B6 has the equivalent high-E/B
choice. Natural harmonics now prefer unused strings, then key-up strings,
before taking held keys; the lower-node and existing tie preferences remain
within each availability class. A released harmonic repeats on its ringing
string, following the regular allocator's continuity rule. Its current
tuning must still reach the requested pitch within the existing 25-cent
tolerance. No contact/body parameter, visible control or legato changes.

Both presets at three rates cover 96 availability cases, 12 repeats and six
retuning cases. The pre-change library fails 192 assertions in 48 affected
fixtures. The four affected native suites, strict C++17 compilation and JUCE
processor test pass. All 246 existing recording renders and all twelve full
score reports, descriptor counts and residual arrays remain exact. Those
MIDI 40–84 recordings guard the established tone; they do not test the new
above-fretboard behavior. Public A/B examples expose the higher-node timbre
and preserved note without an inferred listener preference.

An additional frozen GuitarSet annotation replay checks the earlier sounded
chord-attack commitment. On six fixed twelve-second excerpts, each model
removes two collateral remaps/reattacks, retaining all 315 explicit attacks
at their supplied sample and losing no held keys. This is an event/assignment
measurement, not a waveform score. The two affected passages also widen
positive-fret spans from 0/1 to 10/7; preserving sounded strings can exceed
the hand's stretch. The existing 12 occupied-string takes in 88 synthetic
rolls remain disclosed. Fewer extra attacks therefore do not establish
uniformly more physical chords. Timing annotations, collapsed MIDI channels,
fixed velocity and omitted fractional bends limit the comparison. See the
[playing verification](research/realism-playing-verification-2026-10-02.md).

## 2026-10-02 — seed uncertainty and source geometry do not select a sound change

The 32-seed native Finger audit shows that the earlier fixed burst draw
inflated aggregate rate spread. Both declared windows, all channels and
individual unadjusted bootstrap intervals remain retained; per-note
differences and capture cancellation remain. This does not establish a
sample-rate defect, Finger velocity ground truth or a new listening choice.
The earlier width screen's failed gate remains failed.

Rotating Finger's burst toward the selected stroke direction preserves its
Euclidean gain-vector norm, not injected work. Bass attack descriptors improve
on both presets, but three individual corpus comparisons fail the declared
1% total/body guard. Common pluck centers fail seven of twelve comparisons;
their static normal release force changes with the geometry, so body-term
changes cannot identify comb alignment alone. Both source candidates remain
excluded. Full outcomes and frozen methods are in the
[seed and geometry report](research/realism-seed-and-geometry-2026-10-02.md).

The primary IDMT-SMT-Guitar archive was also inspected for stronger Finger
references. Its acoustic pieces have chord/pattern labels; note/string/Finger
XML belongs to electric recordings. It does not supply identified acoustic
Finger velocity tiers. No source gain or velocity law is fitted to it.

## 2026-10-02 — bounded Finger and low-body screens reject further timbre changes

The both-model baseline now supports native candidate comparisons. Finger
aperture widths 1.25 and 1.5 improve Eastman Finger and bank flat-top
descriptor totals by less than 1% on each preset, preserving Pick audio,
onset and played pitch. Both fail the declared velocity-brightness gate;
some baseline rate/model cells already fail it, and the threshold is not
relaxed. A before-feedback initializer diagnostic has nearly invariant
velocity contrast across rates and bodies, so the larger acoustic variation
needs downstream attribution rather than a release-law retune.

Integrated partial/channel checks retain the acoustic rate variation.
A native single-field burst ablation, preceded by 96/96 baseline byte parity,
reduces the per-model median rate span from 1.263/1.561 to 0.205/0.194 dB.
This identifies a contribution in the fixed draws, not a systematic rate
defect. Absolute contrast and model differences remain. The listener-selected
burst and the failed width-screen gate stay unchanged.

Lifting existing T1 microphone residues reduces Eastman's early 165-region
error but worsens Martin and other bands. A native Original-only T1 Q×4
changes radiation and reciprocal bridge poles together, with fixed residues.
It improves Eastman Finger total by 0.562%, but bank development total
worsens 3.221% and Martin 1.695%; body errors worsen 1.466–4.799% on five
of six Original splits. Bellido remains byte-identical. The separately
predeclared full-corpus total/body 1% guard rejects Q×4. The earlier regional
no-regression check was exploratory and assessed after initial measurements;
it is not recorded as a preregistered threshold.

None of these sound changes enters production or overrides a listener
choice. All candidates, source hooks, methods and evidence are retained in
[the bounded-screen report](research/realism-screens-2026-10-02.md).

## 2026-10-02 — recording baselines cover both current presets

The realism goal continues across Original and Bellido 1978. The external
and bank recording renderers lacked a wood option, so selecting Bellido did
not render its Auditorium/Mahogany preset. They now accept the same offline
`--body-material` choice and record the wood actually synthesized; omitted
wood remains Spruce, preserving existing commands. This adds no product
control or production sound change.

Fresh measurements use Original/Dreadnought/Spruce and
Bellido/Auditorium/Mahogany. The bank's known picked rows use Pick, its
flat-top rows Finger; Eastman follows its labels, and Martin retains the
declared unknown-tool Finger assumption. Historical Finger-rendered bank
scores remain separate. Bellido is closer on the picked archtop bank and
Original on these flat-top recordings, so no overall model winner is chosen.
Both source bodies were measured nylon-strung and are adapted for steel;
played recordings of other steel guitars provide transfer evidence.

The shared Eastman Finger attack discrepancy supports a bounded contact-width
screen, with unchanged velocity-relative slip and the prior listener choices
fixed. Martin and recorded velocity contrast remain hard guards. Radiation
residue and reciprocal-pole experiments likewise remain offline until they
pass discovery, other-note and cross-corpus checks. Measurements and limitations
are in [the current-model baseline](research/cross-model-recording-baseline-2026-10-02.md).

## 2026-10-02 — live chords keep their attacks; low ringing gets a coupled probe

After merging PR #12, the user approved the recommended follow-up. A live
forming chord can now move only attacks that have not fired. An already
sounded note retains its physical string, including while it waits for an
explicit repeat. Pending moves retain their original delay and duplicate
owners. The exposed C4–E4–G4 roll no longer adds a second C4 attack when G4
arrives; no latency or visible control is added.

The allocation compromise is explicit. Some exposed rolls keep wide
fingerings, and twelve of 88 hand-timed stroke fixtures have no free string
that can fret their final high note. The incoming note takes a held string
under the normal six-string allocator. Same-sample and Gather plans retain
every note in those shapes. The listener can review both the ordinary roll
and this dense-roll limitation; the patch is not recorded as a choice made
by ear. The report is
[research/realism-attribution-2026-10-02.md](research/realism-attribution-2026-10-02.md).

The ringing probe retains all six reciprocal ports and traces individual
body contributions and string motion. Its perturbations use public
Standard/Drop D tuning and passive added low-E loss. A custom-tuning helper
failed an independent comparison against public Drop D and was discarded;
its measurements do not support the conclusions. A sympathy-off difference
changes the mechanical load and cannot isolate string radiation.

Spatial CC2 damping remains a measurement task. Available targets have no
contact-position or pressure labels; a passive spatial contact also needs
an energy balance covering the string, transport filters and retained waves.
The existing damping law is retained.

## 2026-10-02 — realism consolidation and correction to the air-decay claim

The user approved pursuing promising realism work and consolidating existing
branches only where they add realism, without new visible controls. Most
useful branches are already integrated. Rejected pick-click, high-loss,
anechoic-body and full joint-body experiments are not restored; removed
legato stays removed. The complete branch disposition and measurements are
in [the consolidation report](research/realism-consolidation-2026-10-02.md).

Two playing corrections are implemented. The Performer now plans a fretted
shape before scheduling its strum, so the stroke follows physical string
order and skipped-string distances. CC2 reaches the pressure-dependent loss
of retained re-pluck tails while their captured pitch, intrinsic filters and
10 ms damping stay fixed. Tests cover crossed voicings, sparse strokes,
controller fallbacks, pressure applied/lifted after capture and dissipative
returned-wave behaviour. No control is added.

The earlier entry's claim that 85–105 Hz envelope T60 established matched air
decay was too strong. The model's intrinsic default pole is 84.68 Hz,
Q19.31, free T60 0.501 s; its dominant rendered low transient is near 99 Hz
with fitted T60 about 0.45 s. A broad-filter source-domain fit, tested for
window sensitivity and nearby-tone attribution, finds screened apparent
decays of 0.646 s on Eastman picked, 0.508 s on Eastman finger and 0.552 s
on Martin. These include room and capture effects. The original entry below
is retained as the historical claim, superseded by these measurements.

A modest Original-only air-Q extension to 23.5 is included for review. Its
shared radiation/bridge poles remain matched; rendered T60 rises to about
0.50 s with onset level changing about 0.06 dB. Higher modes, Bellido Q,
frequencies and the accepted spring-back share stay fixed. The four flat-top
descriptor sets improve slightly; picked archtop training/validation regress
about 0.6%. This is a measured candidate, not a choice already made by ear.
Original construction gains are remeasured to retain loudness parity.

Pre-onset open-tone projections do not support earlier-note carry-over as a
general explanation for the Eastman finger discrepancy. Its larger apparent
open-tone level is dominated by a rapidly dying 165 Hz component that may be
a body mode as well as a string partial. Martin's air level is low, but the
Eastman does not support a universal increase. Neither sympathy nor air gain
is boosted. The intrinsic 94 Hz retune remains an experiment because the
loaded transient does not sit on that intrinsic pole.

## 2026-10-01 — at the user's request, continued: what the open items need

After the spring-back was heard and merged the user asked to "solve all of
these - start with those that are clear (not need listening tests)": the
open items the entry below left, natural harmonics quiet under the knock,
the hardest playing at the limiter, the air mode low and short, the Finger's
attack bright. Measured first, the first two turn out to need no change to
the engine, and the last two are choices a listener made, so they go to a
listening set.

Natural harmonics. Read in the string - the delay line one period long right
after the pluck, each mode's slope energy - E6, the open high E's fourth
harmonic, keeps the modes its pluck put on the multiples of 4 to within 1.2
dB with every Picking, and what leaks into the others is 17-98 dB down: the
node projection (2026-08-31) is exact. The harmonic is quiet because of
where the hand plucks. With the Finger it meets the open high E at 0.237 of
the string, beside the fourth harmonic's node at 1/4, so the multiples of 4
hold 27.8 dB under the pluck's energy; with the Thumb at 0.328 13.9 dB, with
the Pick at 0.099 7.4 dB. F#6, the B string's sixth, sounds 10 dB over E6
with the Finger because 0.237 is no node of it. The entry below compared the
radiated harmonic with an ideal pluck nearer the bridge; it was wrong, and
so was the README's note built on it. Nothing in the engine changes. A
player moves the hand off a node for a harmonic; the engine keeps it where
Pluck Position puts it, and moving it would be a choice by ear.

The hardest playing. Split by segment on all 24 steel constructions with the
Pick at Touch 1 and Pluck Position 0, the peak is the six strings released
on one sample: +1.59 dBFS on the stereo microphones (20 over the knee),
-0.13 on the mono (5). The two strums, 9 and 4 ms a string, stay under the
knee on 22 on the stereo microphones and at least 1 dB under on 20; the
Bellido Parlor in mahogany and spruce reach -0.04 and -0.06 dBFS. On the
mono they stay at least 1 dB under on 23. The Performer strums any chord of
three notes or more on one channel, so six strings on one sample reach the
engine only from a chord spread over channels (MPE, string-per-channel). To
hold that case under the knee on every construction at the same parity every
construction, the default with it, would be 2.6 dB quieter (3.6 for the
calibration's margin); on 2026-09-29 parity came first as the user asked,
and the level is the user's to change, so it stays.

The air mode. The Dreadnought's air mode sits at 84.7 Hz because the wide
anchor a blind listener chose on 2026-09-24 moves the measured bank's 85-145
Hz modes by 98/107; both recorded dreadnoughts ring at 93-95 Hz. The
candidate moves only that ratio, 98 to 109: the air mode to 94.2 Hz and its
group with it (81.7 to 90.9 Hz), the anchor's plate scale, bass, volume and
asymmetry kept, Q 19.3 kept. Against main, Room 0.5: training +0.2%,
development validation -0.2%, the bank's flat-top +1.1%, Eastman picked
+1.4%, Eastman finger +1.1%, Martin +0.1%; GuitarSet's log-spectral error
13.929 -> 13.911 dB, spectral convergence 0.804 -> 0.802, chroma 0.211 ->
0.210, its 80-160 Hz octave -3.0 -> -1.8 dB against the recordings. Dry:
-1.3%, -1.6%, +1.6%, +1.6%, +1.3%, +0.5%; GuitarSet 14.105 -> 14.091, 0.793
-> 0.799, 0.208 -> 0.208, 80-160 Hz -1.4 -> -0.2. The single-note flat-top
sets prefer the old place by about 1%, GuitarSet the new. That the air mode
"rings too briefly" (the entry below) is not borne out at its own band:
85-105 Hz decays with a median T60 of 0.46 s against the two dreadnoughts'
0.47 (0.52 at 94 Hz). What is short after 100 ms is the 60-180 Hz band as a
whole, 7-16 dB under the recordings at either place. It goes to the listener
as set air-* (A the engine, B 94 Hz).

The Finger's attack. Over the first 15 ms (MIDI 40-66, velocity 91, dry, the
default construction) the Finger puts -17.3 dB of its energy at 2-12 kHz
where the Eastman finger take puts -29.1. The soft burst carries 3.2 dB of
that (-20.5 without it), a fingertip contact three times as wide 1.0 dB
(-18.3). Releasing the Finger and Thumb through the slip in full rather than
as a ratio to the full-velocity slip, with the soft burst halved, reaches
-21.8 (in the attack-share test at velocity 127, -15.5 -> -20.8), but takes
the soft-to-loud H5-H12 over H1-H4 rise from 9.06 to 5.94 dB against the
recordings' 9.0 - the velocity test fails - and an edge that grows as
velocity falls (v^-0.5, v^-1) took it further down (3.0, 1.2 dB): a darker
loud stroke costs the soft strokes their contrast. Against main, Room 0.5:
Eastman finger -6.8%, the bank's flat-top -4.7%, Eastman picked 0.0%
(rendered with the Pick), Martin +6.9%, training +4.1%, development
validation +5.2%; GuitarSet 13.929 -> 14.090 dB, its top three octaves 3-6
dB darker against recordings already brighter than the engine. Dry: -6.1%,
-4.3%, 0.0%, +6.8%, +3.8%, +4.5%; GuitarSet 14.105 -> 14.249. The
finger-plucked flat-top sets want it, the picked sets rendered with the
Finger and GuitarSet do not, and the recordings' velocity contrast is lost;
the remaining brightness, about -21 dB with no burst and a wide contact, is
not the Finger's. It goes to the listener as set finger-* (A the engine, B
darker), the recommendation being A unless B is heard as clearly better.

## 2026-10-01 — at the user's request, continued: the top springs back from the held string

After the entry below was heard and merged, the user asked to "continue
improving". Measured first, against the same recordings, at main (7d53637):
the scorer's body term (40 bands, 80 Hz-8 kHz, a note's 0.08-0.9 s) was
still the largest on every split, and broken down by band it was the model's
spectrum standing too clean wherever a band holds no partial of the note.
Below the note it was a whole component missing. For notes above 200 Hz,
whose 60-180 Hz holds no partial, that band against each note's first
100 ms read, at 0-40/40-100/100-200/200-400 ms:

| | 0-40 ms | 40-100 | 100-200 | 200-400 | noise floor |
|---|---|---|---|---|---|
| Eastman E1D, picked | -17.1 | -20.5 | -21.4 | -31.0 | -44 |
| Eastman E1D, finger | -17.4 | -20.4 | -21.7 | -29.7 | -49 |
| Martin HD28 | -12.1 | -15.7 | -21.9 | -33.6 | -63 |
| main, dry, Eastman picked notes | -30.2 | -35.5 | -43.7 | -57.4 | |

It decays with the note, far over each recording's floor, picked and
finger-plucked alike, and a fine spectrum of the same notes over 40-400 ms
puts it at 93-95 Hz on both guitars: the air mode, ringing on every note
(+12.5 and +8.2 dB against each note's first 100 ms, where the model stood at
-19.7 and -14.9), with the open strings' sympathetic partials beside it
(146.9, 164.8, 196.3, 220.1 and 247.6 Hz: D3, the low E's octave, G3, the A
string's octave and B3). The model's air mode is there - G2 and G#2, on it,
stand 2-5 dB over their neighbours (the entry below) - but nothing on a
higher note excites it: the release of the held
string's static force, the mechanism built and set aside on 2026-09-10,
"exact, parameter-free, and the recordings say no". The recordings that said
no were the bank's archtop and classical rows; the one split of the modelled
instrument's kind, eight flat-top rows, wanted it by 8%, and the entry named
what would license it: "a flat-top recording set of the benchmark's size".
The Eastman's 104 notes and the Martin's 11 are that set.

What ships, rebuilt from that entry's description: the static force the hand
held the string aside with, T y / a on the saddle, read from the line the
pluck writes as 2Z times its steep flank's rise per sample (the normal
plane's share; the parallel plane's acts along the top), enters the junction
as an external force at the string's point on the saddle, (n + 1) d^n times
that kick, d the 10 ms pole: a step high-passed at 16 Hz with no net
impulse, starting on the sample the junction's derivatives re-reference, so
without a click. Nothing is chosen. Its sign is the engine's own: a traced
E5 shows the bridge reading the line's shallow flank first (+6e-4) and its
steep one second (-1.5e-3, 2.5 times, the pluck point at 0.29). The steep
flank is the bridge-side segment that held the force, so against the level
before the release the force while it lasts is zero: the step takes it from
-1.5e-3 toward zero, and the opposite sign would take it to -2.0e-3. That
opposite sign scored better on five of the six sets (by 0.6-2.7%; the
Martin 2.3% worse), all of it in the scorer's body term and in every
register, high notes as much as low: through the junction the step also
moves the bridge under the played string and its body modes, coherent with
the note's own response, and flipped it takes from the partials the model
already carries too strongly against the bands between them (+6 to +15 dB
in the bands holding a partial, -10 to -22 in those that do not, the
breakdown above). The sign is the string's geometry, not the score's.
Applied to the body directly instead, past the bridge's fixed tail
anchors, the step rang 8-9 dB over every recording in the first 100 ms and
put its peak at 80-90 Hz (training +10.6%); through the junction the anchors
take their share and the first 100 ms land on the recordings:

| 60-180 Hz, dry | 0-40 ms | 40-100 | 100-200 | 200-400 |
|---|---|---|---|---|
| Eastman picked: recording / this build | -17.1 / -15.1 | -20.5 / -18.5 | -21.4 / -26.9 | -31.0 / -41.9 |
| Eastman finger | -17.4 / -17.3 | -20.4 / -21.0 | -21.7 / -29.4 | -29.7 / -44.3 |
| Martin HD28 | -12.1 / -16.0 | -15.7 / -19.7 | -21.9 / -28.1 | -33.6 / -42.8 |

After 100 ms the model's ring is still short (below). The piezo does not
take the step into its own weighted sum: fed to it, the player's hardest
Pick strums kept 0.11 dB of the preamp's swing where they keep 0.39, the
overdrive aliasing test failed its bounds, and the preamp's gain was set
without it (2026-09-30), so the piezo reads only the saddle's motion the
step causes. A test-only switch (releaseStepEnabled_) leaves the step out
where a test audits the strings' own waves at the junction: the retained
tail's wave-norm identity and the piezo's unit-weight identity.

The capture voicing was then refitted (Tools/FitCaptureVoicing.py, dry
renders of the five sources, six passes until no gain moved 0.1 dB): its
bass lift had partly stood in for the missing thump. The low shelf at 120 Hz
went from +2.52 to +0.58 dB and the 125 Hz peak from +4.05 to +2.75, so
+1.1 to +1.5 dB at 80-125 Hz where it was +3.3 to +3.8; the mid cut and the
1-1.6 kHz lift moved under 0.05 dB. Its level rose from 3.10 to 3.82 dB to
keep the default construction at -23.24 LUFS, and every construction of
both models was re-levelled (CalibrateConstructionLoudness.py --write-header;
--check holds every cell within +-1 LU and the Pick headroom rule).

Benchmark, shipping calibration and default controls, main against this
build, lower is better:

| | train | validation | bank flat-top | Eastman pick | Eastman finger | Martin | GuitarSet log / SC / chroma |
|---|---|---|---|---|---|---|---|
| main 7d53637, Room 0 | 6.6952 | 6.5136 | 6.7439 | 5.8671 | 6.4892 | 6.5626 | 14.166 / 0.796 / 0.209 |
| this build, Room 0 | 6.7519 (+0.8%) | 6.7685 (+3.9%) | 6.3771 (-5.4%) | 5.4751 (-6.7%) | 6.1932 (-4.6%) | 6.3438 (-3.3%) | 14.082 / 0.792 / 0.207 |
| main 7d53637, Room 0.5 | 6.2551 | 6.1195 | 6.5735 | 5.6299 | 6.2282 | 6.4047 | 13.999 / 0.804 / 0.210 |
| this build, Room 0.5 | 6.3644 (+1.7%) | 6.4139 (+4.8%) | 6.1318 (-6.7%) | 5.1353 (-8.8%) | 5.8787 (-5.6%) | 6.1656 (-3.7%) | 13.903 / 0.803 / 0.211 |

Every flat-top set and every GuitarSet measure dry improves; the bank's
archtop and classical splits, training and development validation, lose
0.8-4.8%, as they did on 2026-09-10: with the step their 92 Hz attack band
reads 13-43 dB over those recordings, guitars whose tops barely ring there.
They are kept as monitors; the instrument modelled is a flat-top, and four
flat-top sources agree. GuitarSet's 80-160 Hz octave, under its recordings
on main by 3.5 dB dry and 5.1 at Room 0.5, reads -0.8 and -2.4. The
attack's 2-12 kHz share over the first 15 ms (MIDI 40-66, dry) is -11.5 dB
picked against the Eastman's -10.5 (main -8.4), and -17.7 finger-plucked
against -29.1 (main -16.9). Note to note
(BodyShapeTests) 2.71 -> 2.64 dB rough, deepest hole 5.45 -> 5.25 dB.

Tried and not shipped. The Finger's and Thumb's release slip applied in full
rather than as a ratio to its full-velocity slip (2026-09-30): at the same
0.2 mm it lowers H10 about 6.5 dB against H1 in every register, toward the
Eastman finger take and the bank's flat-top rows, which are 7-13 dB too
bright at 3.4-8 kHz in their first 40 ms (Eastman finger -5% more, bank
flat-top -1.4%), but the finger's soft-to-loud H5-H12 over H1-H4 rise
falls from 9.1 to 6.8 dB against the recordings' 9.0, the dynamics that test
was built on; and the benchmark's finger rows are compared at an assumed
velocity of 91 on recordings whose dynamics are unknown, so it cannot tell
a brighter release from a different velocity law. Twice the 0.2 mm radius
went further both ways.

What stays open: the air mode rings too briefly. After 100 ms the low band
reads 5-15 dB under the recordings; over 40-400 ms the 90-100 Hz peak, dry,
reads +4.7 and +4.0 dB against the Eastman's +12.5 and the Martin's +8.2,
and 88-106 Hz decays with T60 0.44 s against 0.83 and 0.46. The model's air
mode sits at 84.7 Hz (g21's 92.5 Hz lowered by the wide Dreadnought
anchor's 98/107, chosen by ear on 2026-09-24) where both dreadnoughts ring
at 93-95 Hz; its Q, 19, is the Martin's (about 20) and half the Eastman's
(about 36). The hardest playing's peak before the limiter (the Pick at
velocity 127, Touch 1, Pluck Position 0, six strings on one sample) rises
from +0.91 to +2.44 dBFS on the stereo microphones (21 of 24 constructions
over the knee, from 7) and from -0.63 to +0.85 on the mono (17, from 2); the
default construction's from -3.05 to +0.09 dBFS, 1.1 dB past the knee where
it kept 2.1 dB under it: a hand at the bridge holds the most force against
its note, and six releases add. The piezo's own release is not modelled.

Tests that pinned what the step changes assert the new, each with its
reason: the Pick's attack share bound follows its recording (-10.5 less
2.5 dB; it reads -10.5 at velocity 127 in the test) and its lead over the
soft contacts keeps 5 dB where it kept 6 (the recordings' lead is 18.6 dB,
short for the finger's brightness, not the pick's); a +48 member glide
against a slide reads 5.04 dB where it read 4.89 (the refit voicing at the
two glides' final pitches), its bound 5.5 where it was 5.0, the 25 dB it
guards against untouched.

A listening set was sent with A the main engine and B this build, matched
to -20 LUFS: the two GuitarSet performances beside their recordings, the
same four repertoire excerpts, single notes (Finger then Pick, E3-E5 on the
Dreadnought) and five Pick strums, all at Room 50%.

Heard, the listener answered: "i like the thump but i would maybe make it
80% of the current strength". The step is given back at 0.8 of the released
force (releaseStepShare in initialisePluck), chosen by ear; nothing else
moved. The voicing was not refitted after it: a refit would hand part of
what was taken back to the bass lift, the low end the listener asked to
have less of. Every construction was re-levelled to the default
construction, which reads -23.29 LUFS (0.05 LU under the full release;
--check holds every cell within +-1 LU and the Pick headroom rule). Asked
whether it follows the velocity and the Picking: it does, as the force it
releases does. On E4 and A4 on the Dreadnought, where 60-180 Hz holds no
partial, that band's power over the first 300 ms against the note's over
its first second reads -14.1 to -14.3 dB for the Finger at velocities 0.3,
0.6 and 0.9, -10.1 to -12.0 for the Pick (its hand at 0.40 of the Finger's
distance from the bridge, where the same displacement is a larger force)
and -14.9 to -15.3 for the Thumb (at 1.95 of it), and with the note it grows
about 7 dB from 0.3 to 0.9. At 0.8, against the same main:

| | train | validation | bank flat-top | Eastman pick | Eastman finger | Martin | GuitarSet log / SC / chroma |
|---|---|---|---|---|---|---|---|
| 0.8, Room 0 | 6.7387 (+0.6%) | 6.7221 (+3.2%) | 6.4178 (-4.8%) | 5.4959 (-6.3%) | 6.2364 (-3.9%) | 6.3510 (-3.2%) | 14.105 / 0.793 / 0.208 |
| 0.8, Room 0.5 | 6.3401 (+1.4%) | 6.3571 (+3.9%) | 6.1925 (-5.8%) | 5.1751 (-8.1%) | 5.9352 (-4.7%) | 6.1720 (-3.6%) | 13.929 / 0.804 / 0.211 |

Against the full release the flat-top sets read 0.1-1.0% worse and the
archtop and classical rows 0.2-0.9% better; every flat-top set and every
GuitarSet measure dry still improve on main. In the first 100 ms the low
band (60-180 Hz, dry, 0-40/40-100 ms) reads -16.6 and -20.1 dB on the
Eastman's picked notes against its -17.1 and -20.5, -18.7 and -22.5
finger-plucked against -17.4 and -20.4, and -17.4 and -21.2 against the
Martin's -12.1 and -15.7: the Pick meets its take, the Finger sits 1.3-2.1
dB under its own and the Martin 5.3-5.5 dB under. After 100 ms it reads 7-16
dB under them all, and over 40-400 ms the 90-100 Hz peak +3.3 and +2.7 dB
against +12.5 and +8.2. The attack's 2-12 kHz share is -10.7 dB picked (the
Eastman -10.5) and -17.3 finger-plucked (-29.1); note to note 2.66 dB rough,
deepest hole 5.32 dB; the Finger's soft-to-loud brightening 9.06 dB (the
recordings 9.0). The hardest playing's peak before the limiter falls to
+1.59 dBFS on the stereo microphones (20 of 24 constructions over the knee)
and -0.13 on the mono (5), and the default construction's to -1.20 dBFS,
back under the knee by 0.2 dB. The attack-share test's figures are -15.5,
-15.6 and -9.6 (Finger, Thumb, Pick), inside the bounds set above. A second
listening set, A main and B at 0.8, was sent the same way.

Review (Codex, on PR #10) found three ways the step did not give back the
force the hand held, each verified and corrected; none is a choice. A
re-pluck within the step's 0.4 s reset it: the earlier step's first lobe
stayed on the bridge as a net impulse, at a 10 ms re-pluck 0.99 of the
step's peak. (n + 1) d^n is two one-pole stages at d in cascade, so a pluck
is now one impulse into them and an earlier step runs out beside the new one
(net impulse -0.006 of the peak, the samples the junction re-references
aside). The step took the string's port on every sample, so a bend inside
its 0.4 s rescaled a force already let go; it now takes the port of its
pluck's sample. And a natural harmonic left the step out, on the reading
that a touched string is not held aside; it is, by the picking hand, and the
finger on the node damps only once the string is let go, so a harmonic now
sheds its open string's force (E6 the same as an E4 on the high E). The
single notes and strums move by -89 to -93 dB of their level, the stages'
rounding; GuitarSet's six performances by -89 to -99 dB, and they score as
before to the printed digit (13.929 / 0.804 / 0.211 at Room 0.5); --check
holds unchanged. The harmonic is audible: on E6 and F#6 the 60-180 Hz band
over the first 300 ms now reads -0.2 to -4.9 dB against the note's first
second, where it read -30 to -53, because the engine's harmonics are quiet:
before the step E6 sat 25 dB under an E4 at the same velocity with the
Finger, 20 with the Thumb and 14 with the Pick. (That this was short of
the 8-11 dB a quarter-string node keeps of an ideal pluck 0.10-0.17 of the
string from the bridge was wrong: the next entry reads it in the string.)
The knock is the open string's. A harmonics clip, A this entry's 0.8 build
and B with the corrections, at one gain, went with the second listening
set.

Heard against main and the full release, the listener kept it: "80% is
better, keep it and merge to main". The harmonics clip drew no comment.

A second review asked that two plucks on one sample, a doubled note-on
before any audio, each give back their force. They stay one release: the
first wave goes under the hand before it has sounded, and a hand that let go
and held the string again in no time put back the force it had let go.
Added, a doubled note's step was 1.95 times a single pluck's, 5.8 dB harder
than the one pluck it sounds as; the engine test now pins it at the single
pluck's (0.95, the second pluck's own point).

## 2026-10-01 — at the user's request: the microphones as a recording hears them, and the room around them

The user asked to "further improve realism of the instrument audibly by
multiple techniques, make the sound more pleasant, natural, balanced,
benchmarking with real audio". Measured first, against every real recording
this session could obtain: the reference bank (archtop training and
validation rows, the eight flat-top rows), the CC0 Eastman E1D dreadnought's
picked and finger-plucked takes (104 notes, Tools/PrepareEastmanCorpus.py),
the CC0 Martin HD28 (11 notes, Tools/PrepareMartinCorpus.py) and GuitarSet's
six performances (a U87 about 30 cm from the 18th fret,
Tools/BenchmarkPerformances.py). No recording is committed.

What the comparisons found, main (4f19875) against the recordings:

- **Balance.** Third octaves over each note's first second, every note
  weighted equally, recording minus model, each source's level removed: the
  sources agree that the model is short about 5 dB at 125 Hz, 4-6 dB over at
  250-630 Hz and 2-7.5 dB short at 0.8-1.6 kHz (the 1.26 kHz band 6-16 dB on
  every source, the archtop's too). Above 3 kHz they disagree: the Eastman's
  two takes and the bank's flat-top want less, the Martin and GuitarSet more.
  GuitarSet's octave bands said the same: 80-160 Hz -10.1 dB, 640-1280 Hz
  -6.0, 1280-2560 Hz -11.9. The 1.26 kHz hole did not move with Pluck
  Position's distance scale (1.8 -> 1.4: -6.0 -> -5.2 dB on the Eastman picked
  rows), so it is the radiation, not the pluck's comb: g21's two microphones
  close over a flamenca's bridge and upper bout, which no recording of a
  steel-string guitar is made from.
- **Dryness.** Between partials the recordings carry 15-25 dB more energy
  than the model over 0.03-0.3 s (0.5-2 kHz: -36/-38 dB against -50/-48;
  2-6 kHz: -23.5/-28 against -48/-49, Eastman picked/finger), and the
  scorer's body term, 40 bands of the first 0.9 s, is the largest term on
  every split. Every recording is made in a room; the model is anechoic.
- **Unevenness.** On the picked Eastman rows the model's notes are about as
  rough as the recording's (2.34 dB against 2.54) but in other places: E2
  6 dB weak, G#3-A#3 6-9 dB loud (the bridge conductance peaks 5-10 times its
  neighbours at 188-210 Hz), C#5 15 dB weak, and the register slopes
  -0.27 dB per semitone against the recording's -0.12.

What ships (each shown to the listener as B against the main engine's A):

1. **The microphones' capture voicing** (Source/DSP/CaptureVoicingData.h,
   Tools/FitCaptureVoicing.py). One smooth gain on every radiation mode of
   the Original's banks, read at the mode's own frequency in
   AcustraEngine::configureBody, as the anchor's bass tilt and Wood's
   brilliance already are: no per-sample cost, it moves with Shape and Wood,
   the piezo never sees it and the Bellido keeps its own microphones. Fitted
   to the consensus of the five sources (the Eastman's two takes as one
   source), engine in the loop, twice: a low shelf at 120 Hz +2.52 dB and
   peaks at 125 Hz +4.05, 250 Hz -6.00, 500 Hz -6.00, 1 kHz +3.30, 1.4 kHz
   +6.00 dB (Q 0.7 and 1.2, every gain bounded to 6 dB), so +3.3 to +3.8 dB
   at 80-125 Hz, -6 dB at 250-500 Hz, +5 to +7 dB at 1-1.6 kHz and nothing
   above 4 kHz, where the sources disagree. A first fit carried a 6 kHz shelf
   of +1.6 dB; it was dropped, as the sources' disagreement there says, and
   because it brightened the Finger's attack, already 8 dB brighter than
   the Eastman finger take (below). captureVoicingLevelDb +3.10 dB keeps the
   default construction at -23.24 LUFS, and the Original's other 35 cells
   were re-levelled (CalibrateConstructionLoudness.py --write-header
   --models original): every construction and capture within +-1 LU, the
   Pick headroom rule held.
2. **Room** (EngineParameters::room, the plug-in's "Room", 50% for a new
   instance, 0 for a session saved before it). A small studio, 5.2 x 4.1 x
   2.7 m, the microphones 0.32 m from the guitar: its ten strongest image
   sources within two bounces as early reflections (the floor's at 5.0 ms,
   then the walls' and ceiling's, panned by side), then an eight-line
   feedback delay network (17-41 ms lines, Hadamard mix, four input
   allpasses) whose field decays in 0.45 s to 1 kHz, 0.36 s at 4 kHz and
   0.26 s at 8 kHz, dense within 20 ms (normalised echo density 0.81 at
   20-50 ms, 0.94 at 50-100). Microphones only, Width applies to it, and it
   is energy-normalised at prepare so its level is the same at every rate
   (it runs at the host rate divided to 64 kHz or under: 148 KB per engine).
   At 0.5 it sits 12.5 dB under a held chord and 10 dB under a released
   phrase, rate to rate within 0.3 dB; 4% of the engine's time while it
   sounds. Zero is an exact no-op: an engine whose room has rung out at zero
   plays the next note bit for bit as one that never had a room, and every
   test and benchmark render that does not set it is dry.

Benchmark, shipping calibration and default controls (Finger; the bank's
archtop rows with Finger as ever), main against this build, lower is better:

| | train | validation | bank flat-top | Eastman pick | Eastman finger | Martin | GuitarSet log / SC / chroma |
|---|---|---|---|---|---|---|---|
| main 4f19875 | 6.9259 | 6.6772 | 6.5531 | 6.1818 | 6.4737 | 7.0697 | 14.419 / 0.828 / 0.224 |
| voicing, Room 0 | 6.6952 (-3.3%) | 6.5136 (-2.5%) | 6.7439 (+2.9%) | 5.8671 (-5.1%) | 6.4892 (+0.2%) | 6.5626 (-7.2%) | 14.166 / 0.796 / 0.209 |
| voicing, Room 0.5 | 6.2551 (-9.7%) | 6.1195 (-8.4%) | 6.5735 (+0.3%) | 5.6299 (-8.9%) | 6.2282 (-3.8%) | 6.4047 (-9.4%) | 13.999 / 0.804 / 0.210 |

The archtop rows were in no fit. Held out from its own fit (the final
structure as a filter on main's renders, each source left out in turn): the
Eastman picked rows -4.8% and finger +1.0%, the Martin -3.5%, the bank's
flat-top +4.1%, GuitarSet 14.415 / 0.806 / 0.216. The two that lose alone are
the finger-plucked sets, the room recovers them (finger -3.8%, flat-top
within 0.3%), and both point at the Finger's attack below. GuitarSet's octave
bands with the room: 80-160 Hz -5.1, 640-1280 Hz +2.5, 1280-2560 Hz -3.7,
2560-5120 Hz -5.0 dB. A longer room (0.5 s) or a louder one (0.65) scored
better still on the notes and worse on GuitarSet's convergence and chroma; a
room scores what the scorer cannot tell from a guitar, so the level is a
small studio's at a player's distance, not the score's optimum.

Note to note, by BodyShapeTests' own measure (E2-C6 with the Finger, 1 s
at the Stereo mic, each note against its seven-note neighbourhood) the
Dreadnought's roughness falls from 3.28 to 2.71 dB and its deepest hole from
9.13 to 5.45 dB (the Eastman takes: 1.8-2.2 and 4.4-9.3 dB). On the picked
Eastman rows' own notes the worst hole is -4.3 dB (-6.7 on main) and the
register slope -0.11 dB per semitone (the recording -0.12). Two things move
the wrong way: on the finger-plucked Eastman rows' notes (several on two
strings) the model's roughness rose from 4.1 to 4.7 dB (the recording 2.4),
the voicing lifting G2-G#2, near the air mode, 2-5 dB over their
neighbours; and E2 is still 6-8 dB weak against them, as on main.

Tried and not shipped, by measurement: removing the authored per-plane
round-trip losses (configureVoice) to lengthen the mids' sustain, which runs
2-5 dB/s fast at 0.3-2.4 kHz late in the note (five splits +3.0 to +4.6%,
the bank's flat-top level);
a softer anchor spring (6 and 12 mm: every flat-top split better by up to
5.3%, but the archtop rows worse and the chord pulls the 2026-09-02 sweep
measured at those lengths, 12-14 cents, are what the user heard as out of
tune); a weaker Finger burst (transientScale 1.0 and 0.4) to meet the
Eastman finger take's attack (its 2-12 kHz share of the first 15 ms is
-27.8 dB, main's -19.4, this build's -14.9), which every split rejects; and
a per-pluck Touch jitter to reach the recordings' round-robin colour, which
moves the 0-40 ms centroid 45 cents per 0.1 of Touch and would need +-0.4.

Tests that pinned the old voicing now assert the new, each with its reason
in the test: the Finger's and Thumb's attack-hiss bounds moved by the
voicing's own 4.1 dB lift of that share (the Pick's 6 dB lead kept), the
String Age re-pluck step's tolerance from 1e-4 to 2e-4 of the peak (the
voicing lifts the 1-1.6 kHz a loss step changes, the step's own change
reading 1.5-1.7 times what it did), and the Shape test reads the box's
plate radiation with the voicing divided out. New: CaptureTests' room and
voicing checks, Acustra.FitCaptureVoicing's self-test.

A listening set was sent with A the main engine and B this build: two
GuitarSet performances beside their real recordings, and four repertoire
excerpts on the Original (Gavotte en rondeau on the Dreadnought, the Sanz
Preludio and Milán Pavana on the Parlor, the Sarabande on the Auditorium),
each pair matched to -20 LUFS. The listener's verdict: "sounds better, pls
merge and continue improving" (merged as PR #9). Recorded as chosen by ear.

## 2026-09-30 — defect: a forming chord's refret kept an impossible new note

Hand-timed strums (notes 5-20 ms apart, not on one sample) came out beyond
one hand: after an open G, an upstroke's B2-G3-C4-E4-B4 as A2 D5 G5 B5 e7 and
a downstroke's A2-C3-G3-D4-G4 as A0 E8 G0 D12 e3. reshapeFormingChord found
a playable shape but discarded it whenever that shape moved none of the held
notes, returning the new note's first, impossible string. It now takes the
shape's string for the new note in that case (E7 and B8 above). Measured: 16
of 88 strums in HandAllocatorTests' new check (11 chords, both directions,
5/10/15/20 ms) were outside the four-fret span before, none after; 400
random 3-5-note strums, none before or after with a same-sample plan.

## 2026-09-30 — defect: the retained tail's port faded out, not cut

Demo renders showed a faint 5-sample tick 240 ms after fretted key-ups
(Lágrima 31.87 s; Planxty Irwin 12.73/41.93/56.37 s) and 1.33 s after open
ones (Recuerdos 64.58 s): the hand-back to the open string
(returnToOpenString) and the quiet-tail retirement both dropped the retained
tail's port from the bridge junction in one sample, stepping the impedance
sum and the bridge motion under every other string. The port now slews out
on the delay's 6 ms time constant (Voice::tailRetiring) and the branch is
dropped at 1e-4 of the string's port. Measured, not chosen by ear: the
7 kHz high-passed output's peak derivative after a hand-back fell from up to
47 dB over its local median to the 13-15 dB of the floor's own peaks on all
nine demos; ReleaseTests' hand-back check (fifth difference of the output
band-limited to 20 kHz) 30-40 dB before, 11-13 dB after. Resets, construction
and tuning changes still clear at once. Merged with the soft finger burst and
the radiation continuation, the fretted-to-open reconfiguration at the
hand-back itself (configureVoice, not the tail) reads 15 dB at 48 kHz and
21 dB at 96 kHz (26 dB before the band limit, the rest ultrasonic); the
check's bound is 25 dB, between the two, and that transient is left for its
own investigation.

## 2026-09-30 — blind verdicts: the strings' excitation - finger release, soft burst, wound ageing, contact ramps, pluck point

A strings/excitation polish pass sent level-matched A/B pairs of five changes
(A the shipping engine); the user's verdict on all of them: "yes pls go with
all proposed". What ships:

- **Finger and Thumb release by the plectrum's slip law.** The held force
  unloads in r/u (u the speed the stroke's own held displacement gives the
  string) over an effective 0.2 mm edge, applied as a ratio to the slip at
  full velocity and rescaled to the displacement the line had, so a
  velocity-127 stroke at the default Touch is the shipped release sample for
  sample and the fitted level law stays; softer strokes are darker. Touch now
  scales the release edge over two octaves for every technique (none at its
  default 0.58; the fingers' boost bounded to three times the full-velocity
  release speed). Finger H5-H12 over H1-H4, MIDI 16 to 112, median over eight
  notes: 2.1 -> 9.2 dB (the finger-plucked recordings 9.0); Thumb 5.4 -> 8.2;
  Pick unchanged at the default Touch (4.5). A second pass proposed a 0.07 mm
  finger edge with a v^-0.04 level compensation; this one was kept because
  it matches the recordings' rise (its own measure 9.6 against 9.0).
- **The Finger's and Thumb's burst: the same corner twice, no white share.**
  2-12 kHz share of the first 15 ms at velocity 127, mean over six notes:
  Finger -15.5 -> -19.2 dB, Thumb -15.5 -> -20.2; Pick unchanged (-10.0).
- **String Age reaches the wound strings.** Their bending loss is scaled by
  max(0.2, 1 + 8 (age - 0.15)), identical at the default age; the plain
  strings' cutoff falls as exp(-0.9 age) (was -1.25). Low E H5-H8 decay over
  0.1-1.2 s: 14.0 / 16.1 / 30.9 dB/s at age 0 / 0.15 / 1 (the engine before:
  15.8 / 16.1 / 18.2).
- **Contact-width ramps.** The wound-string and upper-register aperture
  terms were steps (D to G string, 16th to 17th fret) that changed a note's
  contact by up to 70% between neighbours; they are ramps, full at the same
  ends, half-way at the D and the 16th fret.
- **The pluck point bends toward 0.36 of the string.** Two proposals
  overlapped: fold the point about the string's midpoint, no nearer the fret
  than 0.25 (P3), and bound it at 0.36 (the realism pass: no player plucks a
  note from its own midpoint). Each was run on top of the four changes above,
  with their combination and a smooth knee that bounds the point without a
  dead zone: identity to 0.25 of the
  string, then p' = 0.36 - 0.11^2/(p - 0.14), rising toward 0.36 without
  reaching it. Benchmark (shipping vector; FitPhysicalModel.py per split;
  BenchmarkOpenCorpora.py on the prepared Eastman rows):

  | candidate (on the four changes) | train | validation | flat-top | Eastman pick | Eastman finger |
  |---|---|---|---|---|---|
  | engine before (beb4cd9) | 6.5585 | 6.5809 | 7.1915 | 6.3697 | 6.9126 |
  | clamp at 0.46 (no pluck change) | 7.0398 | 6.9256 | 6.9044 | 6.3728 | 6.7219 |
  | P3: fold, floor 0.25, clamp 0.46 | 7.0216 | 6.8087 | 6.8902 | 6.3728 | 6.7037 |
  | bound 0.36 | 7.0484 | 6.7607 | 6.7707 | 6.3728 | 6.6444 |
  | fold (floor 0.25) and bound 0.36 | 7.0536 | 6.7607 | 6.7801 | 6.3728 | 6.6477 |
  | **knee 0.25 toward 0.36 (ships)** | 7.0303 | 6.7641 | **6.7124** | 6.3838 | 6.6112 |
  | knee 0.25 toward 0.34 | 7.0151 | 6.7339 | 6.7358 | 6.3838 | 6.6232 |
  | knee 0.25 toward 0.38 | 7.0128 | 6.7667 | 6.7547 | 6.3864 | 6.6139 |
  | knee 0.25 toward 0.40 | 7.0367 | 6.7639 | 6.8213 | 6.3910 | 6.6140 |
  | knee 0.22 toward 0.36 | 6.9765 | 6.7496 | 6.7993 | 6.3887 | 6.5877 |
  | knee 0.20 toward 0.36 | 6.8789 | 6.7934 | 6.8700 | 6.3984 | 6.6218 |
  | knee 0.28 toward 0.36 | 7.0369 | 6.7774 | 6.8126 | 6.3763 | 6.6514 |
  | knee 0.30 toward 0.40 | 6.9967 | 6.7620 | 6.9160 | 6.3728 | 6.6355 |

  The criteria were flat-top, validation and Eastman finger together without
  a large training loss, and no dead zones. Every hard limit has them: the
  0.46 clamp leaves Pluck Position without effect for a Thumb from the 11th
  fret up, the 0.36 bound for a Finger from the 19th, and the fold's
  quarter-string floor for a Thumb at the 20th (every stroke past it on
  exactly one point). The knee moves the point at every fret for every
  technique (a Thumb high on the neck, whose hand is past the string's end,
  by fractions of a millimetre per quarter turn, and its partials by more
  than 6 dB across the control) and is the best on the flat-top rows, level
  with the bound on validation, 0.03 better than it on the Eastman finger
  rows, and 0.018 better on training; the Eastman picked rows move 0.011.
  The 0.22 knee is 0.02 better on Eastman finger and training but 0.09 worse
  on the flat-top rows. MPE Timbre keeps its 0.05-0.46 band.

Against the engine before, all five together: training 6.5585 -> 7.0303
(+7.2%), development validation 6.5809 -> 6.7641 (+2.8%), the never-fitted
flat-top rows 7.1915 -> 6.7124 (-6.7%), Eastman picked 6.3697 -> 6.3838
(+0.2%), Eastman finger 6.9126 -> 6.6112 (-4.4%). The training and
validation losses come with the finger release and the soft burst (the
archtop training rows are picked and were fitted with the Finger); the pluck
knee takes back part of them. The listener's A/Bs decide, as recorded.
The construction loudness table was re-measured with the new excitation
(Tools/CalibrateConstructionLoudness.py --write-header): with the old gains
the new strings put the stereo microphones at -1.30..+0.78 LU of the default
(59 of 72 cells within +-1; the Bellido Thumb cells +0.4..+0.8), and
Tests/ConstructionLoudnessTests.cpp's own phrase put the Bellido Auditorium
Maple Thumb 3.3 LU over the default, past its +-3; with the new gains every
cell and capture is within 1 LU (--check passes) and that test's spread is
back inside its bound. The default construction's microphone levels stay
exactly 1.

## 2026-09-30 — blind verdicts: the radiation continued above its band, the Bellido's plate floor, Piezo Mix on one time base

Three changes from the 2026-09-30 body and capture polish were sent as A/B
pairs; the user's verdict on all of them: "yes pls go with all proposed".

- **Radiation above the fitted band.** Each measured bank stops where its
  fit stopped (10 kHz before the anchor's and Shape's moves: 8.1 kHz on the
  steel Jumbo, 11.7 on the Parlor), and above its last mode the radiation
  fell 12-25 dB within a third of an octave, its 16 kHz band 23-39 dB under
  its 2-4 kHz level. configureBody now continues it statistically: modes on
  a 1/16-octave grid at unit modal overlap (Q 22.6) from the bank's top to
  min(18 kHz, 0.45 fs), each part's residues (both microphones, force and
  moment) carrying the power density of the bank's own top octave, with
  deterministic pseudo-random phases, falling 6 dB per octave. Now the
  worst third-octave fall from 1 to 16 kHz is 4.8 dB and the 16 kHz band
  sits 5-12 dB under 2-4 kHz. Integrating it found three things the
  auditioned patch lacked, fixed without changing what was heard at 48 kHz
  on the Original: the continuation is built as 48 kHz modes and converted
  to the host rate as the measured modes are (it had moved the engine's
  3-9 kHz rate check to 0.17 dB; 8-16 kHz now agrees across 44.1/48/96 kHz
  within 0.1-0.16 dB, where the band edge's measured modes alone moved
  0.3-1.1 dB before, a Known gap now closed); every construction holds 19
  continuation slots, silent past the top, so a same-tick Shape/Wood change
  keeps each mode's state; and a bank not ending on a group of four (the
  Bellido's 134 modes) is padded to one, since BodyBank::render sums the
  lanes after the ordered bank from a whole group and the Bellido's first
  two continuation modes (10.4 and 10.9 kHz on its Auditorium) had been
  advanced but never heard. ACUSTRA_BODY_MODE_COUNT 141 -> 160.
- **The plate conductance floor on the Bellido.** Its modal fit loses the
  same high-band conductance between overlapping modes as g21's, so it takes
  the same floor (heave alone, unscaled). Without it its strings kept 4-10
  kHz partials a third of the Original's drain would leave, and it played
  11-15 dB over the recordings at 5-10 kHz against the Original's 1-5. Over
  5-10 kHz the floor triples the Bellido's port conductance.
- **Piezo Mix on one time base.** The piezo chain's output is seven samples
  behind its input at every rate, and the microphones were not, so the blend
  summed the sensors 146 us apart at 48 kHz and 73 us at 96 kHz: a comb
  whose notches moved with the rate. The microphones now wait the same seven
  samples. With Piezo Mix 0, Main is the old output seven samples later.
  AcustraEngine::outputLatencySamples() is that fixed latency;
  Performer::latencySamples() adds the Gather Chords window when on, and the
  plug-in reports that sum (7 samples; 1447 at 48 kHz while gathering). The
  mic x piezo cross-spectra at 48 and 96 kHz now line up within 3-5 us
  (74 us before), and the blend's excess over the power sum agrees across
  the rates within 0.13-0.41 dB on average (0.62-0.94 before).

Benchmark (shipping vector, against main beb4cd9): training 6.5585 ->
6.5421, development validation 6.5809 -> 6.5210, flat-top 7.1915 -> 7.1363
(attack 7.98 -> 7.82, 10.16 -> 9.54, 7.32 -> 7.16; decay 3.53 -> 3.59,
2.42 -> 2.62, 4.28 -> 4.44; flat-top harmonics 8.11 -> 7.87).

Tests that pinned the old behaviour now assert the new: the natural-harmonic
test reads its loudest partial at the saddle, since at the microphones the
Dreadnought's 8.3 kHz body peak lifts the open E's 25th partial (14 dB under
E6 at the saddle, 1.2 dB under its octave at the mics before) 0.2 dB over
the octave; the extreme-plectrum test bounds growth on the ring after 50 ms
(1.3x), because its 8x broadband contact burst now radiates up to 18 kHz
and peaks 3.4-5.1x the plain pluck at onset (1.8-2.6x before).

Loudness. Measured on this build before re-levelling (target the default
cell, -23.31 LUFS), the Original's cells were where they were (stereo mic
Finger/Thumb within -0.14..+0.10 LU, Pick's headroom cut as before), and
the Bellido had moved: stereo mic Finger -0.47..-0.80 LU (median -0.61),
Thumb -0.06..-0.55, Pick -0.94..-1.74. Only the Bellido's 36 cells were
rewritten (new `--models` option; the Original's gains kept, since the
final pass is redone once this and the strings' branch are merged):

    python3 Tools/CalibrateConstructionLoudness.py \
        --renderer build/AcustraPerformanceRenderer --json m.json \
        --write-header --models bellido1978

The Bellido's microphone gains rose +0.06..+1.33 dB (median +0.60), its
mono and piezo trims moved -0.83..+0.58 and -0.60..+0.57 dB. `--check`
afterwards: stereo and mono microphones 72/72 cells within +-1 LU (main
beb4cd9 read 62/72 and 69/72), the piezo 60/72 (main 48/72); the twelve left
are the Original's Pick piezo cells, -1.16..-1.20 LU on main already, and
the mono microphone's Original Dreadnought Maple Pick keeps 1.91 dB under
the knee at +0.02 LU; both are the Original's, left for the final pass.
`Tools/CalibratePiezo.py --headroom-only` passes: the hottest Pick strum
leaves the element at 1.922 V open-circuit (inside 0.7-2.5 V), 1.510 V at
the jack, with at least +4.19 dB left to U1B's swing.

## 2026-09-30 — at the user's request, then by ear: a gentle release sound

The user asked for "a very gentle release sound". Key-up now adds the damping
hand's touch (EngineParameters::releaseNoise, plug-in "Release Noise"): a
short soft-contact force at where the hand lands on the string (fretting pad
18 +- 6 mm behind the fret; the fingertip at the pluck point for an open string
or a harmonic under Finger/Thumb; the palm 28 mm before the saddle under the
Pick), low-passed at the skin's corner (0.6-1.4 kHz), rising over 1.5 ms and
falling over 10-18 ms, launched both ways through its own contact-travel paths
into the loops so the string, bridge and body carry it and the hand's loss damps
it; on the wound strings a faint band-passed brush (2.0-3.5 kHz) as the finger
leaves the winding. Its level is a share of what the string still carries
(the brush of the note's peak), scaled by release velocity ((v/64)^0.75, 0.35-1.7;
none reads as 64) and drawn afresh per key-up from its own random state, so no
other draw moves. The levels are measured targets, not fits: the corpus holds no
isolated release sounds (as the 2026-09-04 squeak entry found). At the 50%
nominal the added sound sits 35-47 dB under the note's attack (median over
staccato chords, bass lines and slow melodies), mostly 150-1500 Hz.

An A/B (A without, B with at 50%: a slow fingerpicked melody, staccato picked
chords, a thumb bass line) was sent; the verdict: "B is better! increase to
70%". The plug-in's default is therefore 70% (about 3 dB over nominal). The
engine's own default stays 0, so the benchmark, every golden render and a
session saved before the parameter existed are unchanged; the player now
passes Note Off velocity to the engine (noteOffWithVelocity). Off, it is
bit-identical to before (the performance battery at 44.1/48/96 kHz and block
sizes 1-4096); on, it is block-size invariant, never raises the battery's peaks
by more than 0.2%, and costs about 2.4% while it sounds.

## 2026-09-30 — blind verdicts: the pluck shape over the loop's period; the doublet stays

Two level-matched A/B pairs from the 2026-09-30 defect audit, the same
31-second phrase each (sustained notes on the low E at frets 14/16/17, A at
9/11, D at 4, open G and B, then E and A major chords), A the shipping engine.

- **Pluck shape: B chosen.** The release shape was laid over the
  `round(targetDelay)` samples it is written on, while the string's period is
  the loop's whole round trip, which its loss, dispersion and bending
  sections lengthen 3-13% past that. Every kink therefore sat that much
  bridgeward of Pluck Position on the string, and the partials missed the rest
  pluck's law by 6-9 dB rms. B scales the kink by the period over the written
  length (bound raised from 0.48 to 0.60 of the line for it); the Pick
  release's 48 kHz reference solve places the same point on its own line.
  Chosen by ear ("B is better"); Pluck Position's by-ear distance scale 1.8 is
  kept on top of it. The model-switch swell under a chord moved from 1.998 to
  2.030 times the louder steady chord with it; its bound is now 2.1. The
  benchmark disagrees mildly (shipping calibration, against the engine just
  before it): training 6.536 -> 6.559 (+0.35%), development validation
  6.432 -> 6.581 (+2.3%, mostly harmonics 9.14 -> 9.57), the never-fitted
  flat-top rows 7.229 -> 7.192 (-0.5%); the ear decides, as recorded.
- **Pitch pull: A kept.** B tuned each polarisation against its own bridge
  port, which puts sustained pitch within about 2 cents at every rate
  (worst late 9.07 -> 2.18 cents on the Dreadnought) but removes most of the
  H1 doublet's beat. The listener heard A as "more aligned" and B as
  "detuned", so the parallel loop keeps sharing the normal loop's
  compensation; the up to 9-cent sustained pull on the low E around frets
  14-17 is the price, chosen by ear.

## 2026-09-30 — the user's choice: the piezo's force unit follows the strings' fit

Not a listening verdict: asked whether the under-saddle piezo should keep the
6.1 mm displacement unit its chain was designed at or follow the strings'
fitted 7.74 mm (README, Known gaps), the user answered "piezo pickup: yes,
fit it".

**The unit.** The piezo's newtons per engine force unit are now the
calibration's `steelDisplacementScaleMetres` per 48 kHz sample, read at run
time (`piezoNewtonsPerUnit_`, set in the constructor, `prepare()` and
`setPhysicalCalibration`): 0.00773577847 x 48000 = 371.3 N with the shipped
fit, was 292.8 N (`PiezoDesign::newtonsPerUnit`, 6.1 mm, the struct
default). The output scale and the 5 pN / 50 nN floors are derived from it.
The level match divides the unit out again, so on its own the change is
bit-identical at the output wherever the chain does not clip (checked on
the loudness grid's performances); the voltages in the chain are 1.27 times
(2.09 dB) higher.

**What that clipped, and the retune.** At the fitted unit the player's
velocity-127 Pick strums (CaptureTests' headroom test) put 2.79 V on the
element (was 2.20 V) and drove U1B 0.81 dB past its negative output swing
(U1B's positive swing kept 0.60 dB, U1A's input range 1.16 dB): the gain
stage's swing, not the input section, ran out. ESP Project 202 sets that
stage's gain with R7 and R8 ("simply reduce the value of R8 and/or increase
the value of R7" for more; the input stage must stay at unity for its
bootstrap), so R7 goes from 10 kOhm to 6.2 kOhm (E24): gain 1 + R7/R8 = 1.62,
1.83 dB less, the smallest standard step that brings the strums back to
about the margin they had. Its load (R7 + R8 || R9 + pot || DI) becomes
6.18 kOhm, so the datasheet swing moves to +3.2537 / -3.8920 V about the
bias (was +3.2625 / -3.9125). Mid-band gain from the element to the DI:
1.256 (+1.98 dB), was 1.551. Below C4's corner the stage still falls to
one; the response from 5 Hz up is unchanged within 0.005 dB after the level
match (at 20 Hz 0.0003 dB and 0.16 degrees; the C4 loop's time constant
(R7 + R8) C4 is now 0.53 s). `Tools/PiezoReference.py` carries the same
R7 and its fixtures are rewritten from it.

| Velocity 127 | Before (6.1 mm, R7 10k) | Fitted, R7 10k | Fitted, R7 6.2k |
|---|---|---|---|
| Player's Pick strums: open circuit | 2.20 V | 2.79 V | 2.79 V |
| their headroom | +1.25 dB | -0.81 dB (U1B) | +0.97 dB (U1B -); U1A +1.16; +0.26 dB with the new pluck shape |
| Pick at the bridge (Pluck Position 0) | +1.66 dB | -0.40 dB | +1.38 dB; U1A +1.65 |
| Reference Pick strum, Touch 1 | +5.13 dB | +3.07 dB | +4.85 dB |
| Hottest reference strum (0.7-2.5 V) | 1.51 V | 1.92 V | 1.92 V |
| CalibratePiezo hottest (Auditorium, Touch 0) | 1.556 V; U1A +6.22, U1B +4.25 dB | | 1.973 V; U1A +4.16, U1B +3.97 dB |

What changes in the chain's character: U1A's input range now sits closer
behind U1B's swing, 1.9 dB for a sine on the positive side and 0.35 dB on
the negative (was 3.7 dB), and on real strums 0.2-0.3 dB behind it, since
the unit, not R7, sets how hard the input section is driven. No playing
reaches either. With the pluck shape laid over the loop's period (the entry
above) the same strums put 2.96 V on the element and keep +0.26 dB. CaptureTests'
clip-aliasing strum (the Pick at the bridge driven past U1B's swing) is
driven 1.25-1.45 times, 1.7-2.9 dB past it, where one drive of 1.66 was
before: the chain stays under -60 dB at every drive (-60.6 to -69.6 dB), and
its margin under a bare clip, which swings with which few samples pass the
rail (at 48 kHz from 6.4 dB under to 0.1 under), is taken over the drives
together: 6.0 dB at 44.1 kHz, 2.7 at 48 kHz, bounded at 1.5 (was 3 dB at
one drive).
Against the rewritten fixtures `Acustra.PiezoCircuit` passes with every
gate unchanged: DC and rails to 0.1 mV, the small-signal response as before
(it is the level match's, and R7 only moves C4's sub-hertz loop), harmonics
within 0.39 dB above the clip and under -149 dB below it. Past the clip the
earlier U1A shows: aliasing 3 / 6 dB over at 1 kHz -70.3 / -61.4 dB at
44.1 kHz and -76.9 / -66.1 dB at 48 kHz (gates -65 / -60), at 3 kHz -52.7 /
-45.6 and -52.8 / -45.2 dB (gates -50 / -45; the last within 0.2 dB of its
gate), against -70 / -66, -77 / -73, -57 / -47 and -53 / -46 dB at the gain
of two; overload bursts' waveforms -51.9, -54.3 and -46.5 dB from the
circuit's (gate -30), C3 and U1A's input after the +3 dB burst within 8.9%
of the circuit's trajectory (gate 10%; U1A's range and the diodes now act
in that burst, which at the gain of two they did not).

**The tools.** `Tools/CalibratePiezo.py` reads the unit from the renderer
(`AcustraPerformanceRenderer --piezo-unit`, which prints the engine's
`getPiezoNewtonsPerUnit()`), not from the struct default; its physical
check is now a 0.51 V step (was 0.41 V). `PiezoDesign::trim` stays 2.4417: the
full run (48 pairs) reads the microphones 0.05 LU over the piezo and
proposes 2.45638, where the same run before the change read +0.05 LU and
2.45625: the residual predates the change (the construction loudness table
refines the level per cell on top of it), so neither the trim nor that
table is re-levelled. Main (both microphones,
Piezo Mix at 0) is bit-identical to before on the loudness grid's
performances; Capture Piezo differs only by the C4 loop's sub-audio change
(-71 to -81 dB of its peak).

## 2026-09-29 — at the user's request: a Piezo Mix knob

Not a listening verdict: the user asked for a piezo volume. The plug-in has a
Piezo Mix knob (PIEZO, 0-100%, default 0, parameter id `piezoMix`, appended
last so every earlier parameter keeps its ID and index). It mixes the
under-saddle piezo, at the level Capture = Piezo gives it (the same Output and
construction reference), into Main beneath whichever microphone Capture
selects, the same signal on both channels. With Capture on Piezo it does
nothing, since the piezo is already the whole output. At 0, the default and
what every older session loads with, the output is exactly what it was. The
separate Piezo output bus is unchanged.

## 2026-09-29 — at the user's request: steel strings only, three woods, one bridge

Not a listening verdict: the user asked for it. They wrote "simplify acustra:
remove nylon model. only keep 3 most different woods. cleanup all leftovers."
and then "the bridge choice does not do much difference". Asked what to keep,
they kept the Bellido 1978 Model, strung with steel.

What was removed:
- The nylon strings: the String Material control, nylon's string set (the
  DAFx-26 EJ45 table, so no licensed material from that paper remains),
  calibration (its MaterialCalibration and the nylon bending-loss, contact
  noise and click values), authored pitch cue, output reference and piezo
  trim, the g34 radiation and bridge banks it played, the unused g36
  candidate, the nylon demo, the nylon-only tools, tests and reports, and the
  University of Iowa nylon corpus from the open-corpora benchmark.
- Cedar, one of the four Body Materials. Body Material is Spruce, Mahogany or
  Maple.
- The Bridge Model control and the measured Fylde bridge bank
  (`MeasuredSteelBridgeData.h`). The Original bridge, steel's own g21 bridge
  on its radiation's poles (what the old default "Original" played), is the
  only bridge.
- The Guitar menu's Classical nylon and Fylde bridge / steel presets, and the
  editor's STRINGS button group. The presets are Dreadnought / Martin style,
  Auditorium / Taylor style and Parlor / Fender style (Spruce, Original), and
  Bellido 1978 (Auditorium, Mahogany, Bellido 1978).

Why Spruce, Mahogany and Maple. The four woods were bounded factors on the
measured body's frequency, Q, brightness and radiation direction: spruce
{1, 1, 1, 1}, cedar {0.982, 0.88, 0.93, 1.04}, mahogany {0.991, 0.82, 0.87,
1.02}, maple {1.025, 1.08, 1.08, 0.96}. Cedar and Mahogany were the closest
pair: 0.10 as the Euclidean distance of the four log factors, the smallest of
the six pairs (Spruce-Maple 0.12, Spruce-Cedar 0.15, Spruce-Mahogany 0.24,
Cedar-Maple 0.27, Mahogany-Maple 0.36). Cedar sits between Spruce and
Mahogany on Q and brightness, so of that pair it is the one whose sound the
other two woods bracket; Mahogany keeps the dark, low-Q end of the range and
Maple the bright end. That choice is a reading of the factors, not a
listening test.

How saved sessions migrate. The plug-in's state carries `stateVersion` = 2.
A state without it is migrated on load: its `stringMaterial` and
`bridgeModel` parameters are dropped, and Body Material 0, 1, 2, 3 (Spruce,
Cedar, Mahogany, Maple) becomes 0, 1, 1, 2, so Cedar plays Mahogany. A
session that played nylon, or the Fylde bridge, plays steel on the Original
bridge (on the Bellido if it chose the Bellido): its construction, tuning and
controls are kept, but it sounds like a steel guitar, since there is no nylon
to play. Everything else loads as it was.

What did not change. Steel rendering is unchanged bit for bit: every steel
construction on the Original bridge in Spruce, Mahogany or Maple, and the
Bellido with steel, renders the same samples as before. The construction
loudness table (`ConstructionLoudnessData.h`, now 72 Model x Shape x Wood x
Picking cells) holds the old steel/Original-bridge cells' values unchanged,
and steel's golden values and hashes in the tests stay as they were: a change
in one would be an engine bug, not a value to re-pin.
The Bellido's wood factors stay relative to the cedar it was built of: Cedar
survives only as that private reference inside the engine, so every Body
Material moves the Bellido relative to its measured cedar exactly as before,
and a Bellido in Mahogany (its preset) plays as a Bellido in Mahogany did.
The Fylde measurement still underlies three derived constants,
`steelTopMobilityRatio`, `steelJointTopMobilityRatio` and the piezo's bridge
conductance, whose values are unchanged; `Tools/FyldeBridgeReference.py`
regenerates them, and its citation and notice stay.

The dated entries below that mention nylon, Cedar or the Fylde bridge are the
record of that time and are left as written.

## 2026-09-29 — at the user's request: engine audit, tests, tools and documentation

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"now, wrap up - walk through the engine and fix any gaps, obvious issues,
and ensure compatibility between different woods, models, et". This entry
covers the audit's findings about the tests, tools, documentation and code
hygiene (F5, F16, F25, F28, F29, F32-F39), one commit each. None of them
changes a sound: 648 hashed renders (every construction on Main and the
Piezo output, 44.1/96 kHz, Mono and Piezo capture, 90 live switches and the
performance battery with its probes) are byte-identical across the group.

Fixed:
- CI's demo check expected 12 WAVs after demo 07 was dropped, so it failed
  every run; it expects 11, and Acustra.DemoCount keeps it equal to the
  renderer's list (F5).
- The engine and processor test binaries crashed when run directly or under
  a debugger: 1.7 MB engines parked on the stack of inlined helpers, hidden
  because ctest raises the stack limit on macOS. The tests hold them on the
  heap, and the C++ suites run under ctest at a shell's 8 MB (F16). Windows
  keeps CI's /STACK flag, since BodyShapeTests' main still holds 1.6 MB.
- Guitar Model went from five choices to two under one ID: accepted, not
  migrated, because no pushed or packaged build had five, while every
  packaged build stores Bellido as normalised 1.0; the choice list and the
  normalised 0 and 1 are pinned (F25; see the 2026-09-25 entry).
- Coverage (F28): Acustra.ConstructionMatrix plays all 1,920 settings of
  Strings x Model x Bridge x Shape x Wood x Tuning x Capture and holds the
  routes and the Bridge choice to their identities; every tuning's open
  strings and retuned gauge are tested; the battery switches every
  construction control and plays Open G and Half-step down; the automation
  stress moves Model, Bridge, Tuning and Capture at seven rates; the
  performance renderer takes all five tunings.
- The Python self-tests say when numpy/scipy are missing, and CI installs
  them and requires them (F29); every tool with a self-test is registered,
  and the open-corpus benchmark has a synthetic smoke test (F34).
- The hand allocator's timing gate takes the best of several passes, so a
  loaded machine no longer fails it (F32).
- The contact noise and click Set 16 rejected are frozen in the optimiser
  (F33, with a correction in that entry).
- The calibration vector is 48 values in README and both renderers' usage
  (F35); the legato leftovers are gone from the current docs (F36); README
  counts one additional measured guitar (F37).
- Dead engine state is removed - BodyMode's own processing, the unread
  fading body copy, the always-identity radiation delay and the
  always-zero sympathetic-force observer - and the engine is 27 KB smaller
  (F38); four -Wshadow warnings are cleared and AcustraDSPCxx17 keeps
  -Wshadow under -Werror (F39).

Measured and left for the user (README Known gaps): "nylon is a bit quite,
normalize it with the steel" was answered by matching loudness over a phrase
set, and it is matched there. Nylon's own dynamics remain: with the fingers,
an open strum on nylon plays 9.5 dB under steel at velocity 0.2, 4.7 dB at
0.6 and 2.5 dB at 1.0 (the Classical preset 8.3, 3.6 and 1.4), while a
single E4 plays 1-9 dB over steel. Evening that out means changing nylon's
velocity response and string balance, which is a sound for the ear, not a
level; it was not done here. One strum across constructions and tunings
also sits -8.0 to +5.5 dB from the default construction's on the same
strings, at the body's resonances.

## 2026-09-29 — at the user's request: every construction as loud as the default

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"nylon is a bit quite, normalize it with the steel", and then "now, wrap up -
walk through the engine and fix any gaps, obvious issues, and ensure
compatibility between different woods, models, et". The audit found that one
output reference per string material left the rest of the construction
unlevelled (F3, F4): the same playing spread over about 15 LU across Model,
Bridge, Shape, Wood and Picking; steel on the Bellido played a median 4-6
LU under steel on the Original with the fingers or thumb, the Fylde Jumbo
with the Pick 5.3 LU over the default, and nylon with the Pick 3-5 LU over
nylon played with the fingers.

What changed: every construction (Strings x Model x Bridge x Shape x Wood)
and every Picking now plays at the default construction's integrated
loudness - steel, the Original guitar on its own bridge, Dreadnought,
Spruce, Finger, on the stereo microphones at the default Output, -23.28
LUFS on the calibration's phrases. `Source/DSP/ConstructionLoudnessData.h`
holds one gain per cell (2 x 2 x 2 x 4 x 4 x 3 = 384; where the Bridge
selects nothing, as for nylon and the Bellido, both Bridge cells hold the
bridge that is played), and the engine multiplies it into the output
reference where the string material's is applied, through the same 20 ms
smoothing, so a Shape, Wood, Bridge, Model, Strings or Picking change
glides the level and never steps it. The mono microphone and the piezo each
have their own factor per cell, so both stay level-matched to the stereo
microphones on every construction, and each capture's level glides as one
value. Only the level changes: on 246 renders across the constructions,
Pickings and captures, every sample, the Piezo output's included, is the
old one times its cell's gain to within 3.4e-7. The table runs from -5.34 dB (steel,
Fylde, Jumbo, Spruce, Pick) to +9.88 dB (steel on the Bellido, Parlor,
Mahogany, Thumb).

Measured with `Tools/CalibrateConstructionLoudness.py`, which writes the
header: a fixed, seeded phrase set (32 strums over a progression, down and
up; 24 single notes low and high on the neck; soft, hard and medium held
chords; velocities 24-127) rendered through the shipping renderer on all 80
constructions that play differently, with each Picking and each capture,
measured as BS.1770-4 integrated loudness. LU from the target, 240 cells
per capture:

| capture | before | within +-1 LU | after | within +-1 LU |
| --- | ---: | ---: | ---: | ---: |
| stereo mic | -9.88 .. +5.34 | 49 | -0.91 .. +0.02 | 240 |
| mono mic | -8.69 .. +6.27 | 48 | -0.91 .. +0.01 | 240 |
| piezo | -6.78 .. +1.64 | 16 | -0.90 .. +0.00 | 240 |

| stereo mic, median LU | Finger before | after | Pick before | after | Thumb before | after |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| steel, Original | -1.53 | +0.00 | +0.16 | -0.00 | -2.18 | -0.00 |
| steel, Bellido | -5.78 | -0.00 | -0.99 | -0.90 | -8.19 | -0.01 |
| nylon, Original | -2.74 | -0.00 | +0.52 | -0.90 | -4.19 | -0.02 |
| nylon, Bellido | -3.17 | -0.01 | +1.51 | -0.89 | -5.08 | -0.00 |

`Tests/ConstructionLoudnessTests.cpp` plays a different, shorter phrase on
all 48 distinct constructions with every Picking (and the mono microphone
and piezo on a spread of them): before, it spread over -9.5 .. +6.3 LU and
158 of its 336 renders sat more than 3 LU from the default; now -2.7 ..
+2.6, and it requires +-3.

Headroom: not met, and the reason. The request also asked for the hardest
playing - velocity 127, the Pick, Touch 1, Pluck Position 0 (an open E
downstroke with two strings repicked into it, all six on one sample, a fast
down-up pair) - to stay at least 1 dB under the safety limiter's knee
(-1 dBFS) on every construction. With the loudness fixed, a construction's
peak is fixed by its own crest factor, and nylon's picked at the saddle is
up to about 7 dB higher than the default's. The default construction's
Pick peaks at -3.48 dBFS (2.5 dB under the knee); to keep 1 dB of headroom
at the same loudness, nylon on the Bellido would need its Pick 5.7 LU under
the default, far outside +-1 LU. Parity comes first, as the user
asked: where a Pick cell's hardest case falls short, that cell sits up to
0.9 LU under the target (inside the tolerance), and no further. Pre-limiter
peaks of that playing, Pick, stereo microphones (80 constructions):

| | before | after |
| --- | ---: | ---: |
| loudest | +6.05 dBFS (nylon Bellido Jumbo Spruce) | +2.76 dBFS (nylon Bellido Parlor Maple) |
| median | -0.15 dBFS | -1.28 dBFS |
| over the knee | 53 | 36 |
| at least 1 dB under it | 21 | 33 |
| steel, Original bridge, at least 1 dB under | 12 of 16 | 12 of 16 (worst -1.52) |
| steel, Fylde / Bellido | 4 / 5 of 16 | 12 / 6 of 16 |
| nylon, Original / Bellido | 0 / 0 of 16 | 3 / 0 of 16 |

The mono microphone goes from 43 cells over the knee to 21 (loudest +5.77
to +1.98 dBFS). The piezo's hardest case was over the knee on every
construction before (median +3.34 dBFS) and is after (median +1.76). With
Finger at Touch 1 and Pluck Position 0 the stereo microphones now peak up
to +3.06 dBFS (from +1.04): the fingers' cells were raised to the target.
Those strokes meet the soft limiter, as picked nylon did before; the other
choice, lowering every construction including the default by 4.8 dB,
changes the default patch's loudness and is the user's to make.

What did not change:
- The default construction renders byte-identically on the stereo and mono
  microphones at 44.1, 48 and 96 kHz, and every steel performance of the
  battery but the one that switches controls live (hash harness: 88 of 648
  renders unchanged, all the default's; every other one is the gain).
- The benchmark. `Tools/FitPhysicalModel.py` is gain-invariant, and its
  renders move only by the gain: 270 of 309 fit renders are byte-identical,
  the 39 nylon rows are the old ones times +3.09 dB (the Classical
  construction's cell) to within 2e-7, and the scores move by float
  rounding: training 6.42616227221714 -> 6.426162492734067, validation
  6.021137726407051 -> 6.0211373472422896, flat-top 7.259164080375022
  unchanged.
- The steel and nylon material references, and the piezo's per-material
  match (`PiezoDesign::trimFor`), which the table now refines per
  construction and Picking.

Awaiting the user's ear, since it changes what sessions play:
- Every construction but the default changes level; saved sessions on them
  play at the new level. Nylon with the other settings at their defaults
  rises 2.11 dB, the Classical preset (Original, Auditorium, Cedar) 3.09 dB,
  nylon on the Bellido's own box and wood 4.08 dB; steel on the Fylde
  bridge 0.75 dB.
- The default construction's Pick plays 1.25 dB and its Thumb 0.07 dB
  quieter; its piezo plays 3.45 dB louder with the fingers (the piezo's
  match used to be one per material, a median over Finger and Pick; with
  the fingers it sat 3.45 LU under the microphones, with the Pick level
  with them).
- A Picking change under a ringing chord now moves its level with the
  table, over the 20 ms glide.
- A Model switch under a ringing chord hands the chord's stored energy to
  the other guitar's bridge and body (entry above: 1.5-1.9 times the louder
  steady chord). Steel from the Original to the Bellido is now 3.3 times,
  since the Bellido no longer sits 5.8 dB under the Original; against the
  Bellido's own chord at that moment it is 4.1 times, from 4.5.
- The Rack Extension's factory patches set their Output to make up for the
  constructions' old levels (audit F12). With the table they all play at
  one loudness at the same Output, so those offsets are now wrong: the
  Rack Extension should go back to the default Output on every patch when
  it takes this engine. Its default patch plays the Fylde bridge, so it
  rises 0.75 dB.

## 2026-09-29 — blind verdict: Set 22 keeps the piezo circuit; it and the lighter steel body join the audit fixes

**Set 22 (blind): the piezo as its real circuit (B, `cand/piezo-circuit`
2aa7e39) against the previous analog piezo (A, 7e3f22d).** Chosen by ear:
B on all five pieces and overall B, with no note. The circuit (entry "Set
20's verdict, and at the user's request: the piezo as its real circuit"
below) ships: Capture = Piezo and the separate Piezo output both play it,
and its reference simulation (`Tools/PiezoReference.py`), fixtures,
`PiezoBlampTable.h` and tests come with it.

**The steel body.** After Set 21 (entry below) the user wrote "ad cpu usage
- as you say, difference is small, so maybe go with the cheaper cpu option,
given it is so much more cpu expensive. but try to get as close to my
preference as possible." `cand/body-lite`, the measured stand-in for the
midpoint at B+D's cost, ships. It is not itself a by-ear choice: it has not
been heard against the midpoint, so it awaits the user's ear.

**Merged with the audit fixes.** Both branches were merged into the audit
branch keeping every change from each side:
- The construction-coherence rule (audit F9, F10, F14) holds for the lite
  body's steel bridge too. Each of E's 8 bridge modes rings on its own
  radiation mode's pole under every Shape and Wood, at 44.1, 48 and
  96 kHz: worst 0.0003 cents, Q within 0.06%. Every blended section stays
  positive semidefinite, and a live Shape or Wood change reaches the joint
  body as a fresh engine does (BodyShapeTests
  `testSteelBlendJointBridgeRingsOnItsRadiation`; it reads 224 cents off if
  the joint bridge takes g21's Shape morph). Shape and Wood switches keep
  the blended body ringing, as F14 does for every bank. Nylon's and the
  Bellido's bridges still follow their radiation (F10), beside the
  blend's own-bridge path.
- Steel on the Original guitar renders bit-identically to `cand/body-lite`
  for every Shape, Wood, bridge and capture. Nylon's microphone renders are
  bit-identical to the audit branch before both merges; only Capture =
  Piezo and the Piezo output differ, as the circuit intends.
- The piezo's circuit output feeds the idle flush (audit F30) beside the
  microphones.

**The piezo re-levelled.** The body merge and the audit's nylon changes
(F10, F19 and nylon's loudness step) moved the microphones against the
piezo. `Tools/CalibratePiezo.py` measured microphones minus piezo at
+0.08 LU (steel) and -0.58 LU (nylon), with the circuit branch's trims.
The trims were re-fitted: steel 2.42002 -> 2.4417 and nylon 2.66409 ->
2.49109, which leaves a residual median of -0.00 LU for both. This is a
level match only; the circuit and its headroom are unchanged (hottest Pick
strum 2.12 V on the element, +1.36 dB to U1B's swing). On Capture = Piezo,
nylon plays 0.58 dB quieter than on the circuit branch.

## 2026-09-29 — at the user's request: engine audit, how the constructions combine

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"now, wrap up - walk through the engine and fix any gaps, obvious issues,
and ensure compatibility between different woods, models, et". This entry
covers the audit's findings about how Strings, Model, Bridge, Shape, Wood
and Tuning combine (F6, F7, F9, F10, F14, F15, F17, F18, F19, F30, F40),
one commit each, each with a test that failed before it where the finding
was a defect.

Defects fixed:
- A Bridge choice the construction does not play (nylon, the Bellido) no
  longer rebuilds the bridge under a ringing chord (F7, a burst 2.6 times
  the chord); the plug-in says where the choice applies (F17).
- Shape moves each bridge mode by the class of the radiation mode beside
  it (F9): the Bellido's bridge T1 took the plate factor and left its
  radiation T1 by a semitone on three shapes.
- A live construction change crossfades the bridge's mobility over 20 ms,
  keeps the same bank's bridge and body modes ringing, and carries the
  bridge's motion across the switch sample (F14): Shape, Wood, Bridge and
  Model ticks above 5 kHz went from 12-48 dB over the steady sound to
  within about 2; a retune from 10-30 to 2-9 on steel.
- Strings exchanged onto stiffer strings keep their waves' power (F6): nylon
  to steel swelled to 2-3 times the louder steady chord, now 1.2.
- An instrument left to ring out reaches exact silence (F30).
- Renders with none of these in them are bit-identical: every static steel
  construction (both bridges), every Bellido construction at its own box
  and wood, every capture, three rates and the performance battery.

Changes of sound, recorded as awaiting the user's ear:
- F19: Body Material now takes nylon's measured body, g34, at the cedar it
  was built of, as the Bellido's already did (it took spruce). The
  Classical preset (Cedar) is now that body as measured and fitted - the
  benchmark's own construction, whose scores are unchanged - rather than
  a cedar warp of it (+31 cents, Q x1/0.88, brighter, radiation x1/1.04
  against before); nylon at the other woods moves by the same factors.
- F10: nylon's bridge and the Bellido's now follow Wood (and Shape, by the
  radiation's own factors) with their radiation, keeping the relation
  they have at their anchor; the Bellido at its own box and wood and
  nylon at the Classical preset are bit-identical. Moving nylon's bridge
  with its fitted anchor transform too, which would align its drains at
  the Classical preset, was built and not shipped: held-out nylon rows
  +2.6%, the Iowa classical +2.1%. That one is for the ear.
- F9 changes the Bellido away from its Auditorium box: Parlor B3's
  fundamental rises from 6 dB under its neighbours to level, G3-A3 on
  Dreadnought and Jumbo drop 2.5-3.8 dB.
- F19 and F10 left nylon's median 0.75 LU under steel's over the grid the
  user's "nylon is a bit quite, normalize it with the steel" was set on,
  so nylon's output reference rises by that again (1.8774 -> 2.0462); the
  medians are equal again.

Measured and left as they are, with numbers in README Known gaps and a
test that keeps them from getting worse:
- F15: notes near strong lossy body modes sound up to about 4 cents from
  their request (5 with the other strings silenced). A first-order pole
  correction recovers at most 2 of those cents and none on the Classical
  C4, so it is not applied.
- F40: finger-played single notes are 1.3-2 times as rough in level from
  note to note as the open recordings, with holes inside their range but
  the Fylde's; it is the measured close-microphone responses, and a refit
  of that data would need the archive and a listening test.
- F18: steel strings on the Bellido keep its classical top's full measured
  mobility (the 0.274 correction belongs to the Original's flamenca proxy);
  its level is the per-construction level question.
- Model switches under a ringing chord still swell to 1.5-1.9 times the
  louder steady chord for about 50 ms (the chord's stored energy through
  another body whose modes start from rest), and an exchanged string set
  still ticks 13-20 dB over the steady sound above 5 kHz.

## 2026-09-29 — at the user's request: engine audit, release and playing fixes

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"now, wrap up - walk through the engine and fix any gaps, obvious issues,
and ensure compatibility between different woods, models, et". An audit of
the engine and the player found defects that were then checked
independently; this entry covers the ones about releasing and playing notes
(F1, F2, F8, F20-F24, F26, F27, F31, F41), one commit each, each with a test
that failed before it.

Defects fixed, where a render changes only where the defect was:
- Released natural harmonics and slid notes are damped by the loop's own
  fundamental (open string for a harmonic, bent pitch for a bend, re-timed
  if the slide goes on after key-up). A released harmonic sat 2-5 dB below
  held where its open string drops 18 dB; it now drops as the open string
  does (F1).
- A strum member whose key comes up before the pick reaches it is still
  plucked and let go then, under the pedal as it stood at the key-up; an
  explicit non-strum delay is still cancelled (F2). Short strummed stabs
  used to lose their upper strings by 16-45 dB.
- An MPE member's master tune is applied once (F20); Reset All Controllers
  also resets the wheel's vibrato (when the channel that set it is in its
  scope) and channel pressure (F21); a pedal pressed after a key-up on the
  same sample no longer catches it (F22); the strum rest is measured
  between strums, not block starts (F23); a note the tuning cannot sound no
  longer delays a strum or sets its speed (F24); prepare() restarts the
  random draws, so a re-prepared engine plays as a new one (F26); noteOn's
  pluck delay is bounded to 10 s (F27, undefined behaviour before);
  finite rates under 8 kHz are clamped instead of replaced by 48 kHz (F31).
- Default steel and nylon renders not touched by these cases are
  bit-identical to 7e3f22d (a harness hashing the performance battery,
  gathering and not, both materials, and probes at blocks 64 and 4096).

Changes of behaviour, recorded as awaiting the user's ear:
- F8: a member bend's tension now stops at twice the open string's r^2
  (six semitones, about twice the tuning tension, where plain steel
  breaks); a wider member glide carries on as a slide. Before, a +48 glide
  reached 170 times the tuning tension and came out 26 dB louder than the
  same glide as a slide, into the limiter; now it is 1.5-3.6 dB louder. The
  bound is physical, not fitted or heard.
- F41: All Notes/Sound Off on the same sample as notes acts before them,
  whatever the host's order, so the notes on its sample sound (a loop's
  first beat after a reset). This reverses the rule recorded on 2026-08-30
  below, that they cancelled those Note Ons.
- F2 changes the rule recorded with the scheduled pluck on 2026-09-02 (a
  release before the pick arrives cancels it silently) for strum members
  only: a short strummed stab now sounds every string.

## 2026-09-29 — Set 20's verdict, and at the user's request: the piezo as its real circuit

**Set 20 (blind): the analog piezo (B, 7e3f22d) against the previous piezo
(A, the 177 Hz load alone).** The user's verdict: overall B; per piece
1 steel pick strums B, 2 steel pick hard accents B, 3 steel travis B,
4 nylon finger arpeggio A, 5 steel soft-to-hard ladder B; and the note
"B is better but maybe too much, i would soften the effect a bit". B
stayed.

**The request.** Then, on the piezo: "on piezo: do accurate analog and
circuit modelling". Not a listening verdict. The approximate chain below
(entry "an analog model of the piezo") is replaced by a real, documented
signal chain modelled at component level, every value from a source or,
where the value is not published, chosen from a documented range and
flagged. The listener's "soften a bit" was taken as a hint that B overstated
the effect, not as a target: nothing was tuned by ear, and whether the
accurate model comes out softer is measured below. Its sound awaits Set 22
(this chain, C, against B, both on Capture = Piezo).

**The chain** (`AcustraEngine::PiezoDesign`, `renderPiezo`), in signal
order:
1. Force. Each string's saddle force weighted as in B (-0.8 to +0.9 dB,
   chosen within the +-1-2 dB of a good install), plus the axial force
   through the strings' rear break angle, sin 25 degrees = 0.42 (chosen
   within a typical 20-30 degrees; B had unit weight; zero either way while
   longitudinalGain ships at 0). In newtons: 292.8 N per engine force unit,
   the fitted 6.1 mm displacement unit (FittedPhysicalData.h) per 48 kHz
   sample; FixedDerivative differences over the 48 kHz period at every
   rate, so the scale does not depend on the rate.
2. The saddle on its element, driven one way by that rigid-saddle force:
   F_p / F_r = Zk Q / (1 + Zk Q), Zk = k/s + c_m, Q = 1/(sM + SZ) + G.
   Compressing the element relieves the force through the saddle's side
   (its mass against the strings' summed wave impedance SZ) and the base's
   (the bridge's conductance G). M = 3.8 g, a bone saddle 72 x 3 x 9.5 mm
   at 1.95 g/cc (chosen within 2.7-5.1 g); k puts M at 6.0 kHz (chosen
   within the documented 5-7 kHz: Fender's "quack" at 6.5 kHz, Zollner's
   stiffness scaled to a saddle, a contact-mechanics estimate near 7 kHz);
   c_m from a loss factor of 1/18 (Zollner's rig Q of 18 as the bound on
   material loss); G = 1.59e-3 s/kg, the mean of Re(Y) over 5-7 kHz of the
   measured Fylde mobility the steel bridge ships (Carcagno et al. 2018),
   saddle removed; SZ = 3.73 kg/s steel, 2.22 nylon (stringImpedance at the
   open notes). The result: a pole pair at 5.98 kHz, Q 3.26 (nylon 3.37),
   +10.6 dB at 5.85 kHz, +0.24 dB at 1 kHz, -4.8 dB at 10 kHz, -18.1 dB at
   20 kHz. Across the documented ranges it runs from Q 2.0 / +6.8 dB
   (M 5.1 g, G 2e-3, loss 0.1) to Q 6.1 / +15.8 dB (M 2.7 g, G 1.05e-3,
   loss 0.02).
3. The element: a charge source across 1.45 nF, 0.2 V/N open-circuit
   (Zollner ch.6, the Ovation EA-68; a strip element's own figures are not
   published, which only moves the headroom).
4. The cable: 3 m of Mogami 2524 at 130 pF/m (length chosen), and a stray
   picofarad at the jack and at the preamp's input (chosen).
5. The preamp: ESP Project 202 Fig. 1 (R. Elliott, sound-au.com), part
   values read off the published figure; one 9 V battery; OPA2134 halves
   (TI SBOS058B). C1 4.7 nF into U1A, a follower whose bias (R1, R2 1 MOhm to
   the rails' midpoint, R3 1 MOhm to its input) is bootstrapped through C2
   33 uF and R4 3.9 kOhm (129 MOhm seen); the op-amp's 6 pF common-mode
   input capacitance; D1/D2, 1N4148s from U1A's input to its output. C3
   220 nF into R5 || R6 (2 x 47 kOhm): 30.8 Hz, the only audible low
   corner. U1B: gain 1 + R7/R8 = 2 (10 kOhm each), falling to one below
   0.48 Hz through C4 33 uF. R9 100 Ohm, C5 10 uF, the 10 kOhm volume pot at
   full into a Radial PZ-DI's 1 MOhm. The LED branch and the supply
   decoupling only load the battery and are left out. Limits, about the
   4.5 V bias: U1A's input at the typical common-mode range, 2 V inside each
   rail (+-13 V at +-15 V), so +-2.5 V (the guaranteed range would be
   2.5 / 3.5 V inside, and make U1A clip first: flagged); U1B's output at
   the datasheet's guaranteed swing for its 6.67 kOhm load, the 10 kOhm and
   2 kOhm rows interpolated in conductance: +3.2625 / -3.9125 V (the
   current datasheet publishes no typical curve: flagged). The diodes
   conduct as Shockley diodes, IS 2.52 nA, N 1.752 (the widely reposted
   SPICE model). The OPA2134 has no output phase reversal. Gain from the
   element's open-circuit voltage to the DI: 1.551 (+3.81 dB) mid-band,
   -1.5 dB at 20 Hz.
6. The level match to the microphones stays (Capture = Piezo level-matched,
   `Tools/CalibratePiezo.py`, BS.1770 median over the loudness grid): steel
   2.42002 (was 2.59727), nylon 2.66409 (was 2.98809); residual median 0.00
   and -0.01 LU. The output is trim x V_DI / (0.2 V/N x 292.8 N/unit x
   1.551): an engine force unit through the flat band leaves at the trim.

**How it runs.** Each stage drives the next without being loaded by it
(op-amp inputs draw no current, and U1B's input stays in range whenever its
output is not at a rail), so the stages are solved in turn, each as
deviations from the operating point: silence maps to exact zero.
- The saddle: matched poles and four least-squares zeros (five from
  88.2 kHz), weighted |H|^-1/2 over 20 Hz-min(20 kHz, 0.45 fs), DC held at
  exactly 1, designed in prepare() for both materials and swapped with the
  material; below 16 kHz four taps and no poles. Float, direct form I.
- The input section: a trapezoidal two-state system (C1's and C2's
  charges) in double; U1A's output stops at its input range; past it the
  diodes take, each sample, the charge that brings their voltage to what
  that current needs (a backward-Euler Newton solve of the diode equation,
  only in the samples they conduct). C1 keeps what it gave up: the bias
  shift a hard overload leaves, recovering over the 1.07 Hz pair.
- C3, C4 and C5: trapezoidal one-poles. C4 always sees U1B's output through
  R7 + R8 (0.66 s); while U1B follows its input that is R8 alone on Y, the
  same equation.
- U1B's clip, its corners band-limited with a 12-tap BLAMP residual (a
  Kaiser-windowed sinc, cutoff 0.45 fs, beta 8, integrated twice, less the
  ramp; `Source/DSP/PiezoBlampTable.h`, generated by the reference tool),
  the corner found on the cubic through four drives and placed on the drive
  U1A's input would give if nothing stopped it. The chain's output is seven
  samples behind its input at every rate; there is no oversampling.
- Exact silence: a force below 5 pN is none; when the input is zero and
  every state is under 10 nV (50 dB under the preamp's own 1.2 uV of noise)
  and the saddle's histories under 50 nN, they are zeroed together. A
  non-finite force resets the chain and returns 0 (captureMix_ times NaN
  would reach Main).
- Observers: `getLastPiezoVoltage` is now the jack's voltage;
  `getLastPiezoProbe` adds the open-circuit voltage, U1A's input and U1B's
  drive. PerformanceRenderer gains `--observe piezo_levels|piezo_stages` and
  `--pluck-position`.

**The reference.** `Tools/PiezoReference.py` writes the same netlist as a
stiff ODE system: the mechanics as elements (saddle velocity, element
compression), the element as a source behind Cp with a 1 TOhm leak, every
node's capacitance (the op-amps' 8 pF differential and 6 pF common-mode
inputs, the diodes' 4 pF, 1 pF strays, 5 m of cable to the DI), the 9 V
supply, op-amp macro-models (120 dB, 8 MHz, 20 V/us through a tanh input
stage, input saturation at the common-mode limits, output limits with a
1 mV knee) and Shockley diodes. It finds the DC operating point by Newton,
the small-signal response from the Jacobian there, periodic steady states
by shooting, and transients with solve_ivp's Radau (rtol 1e-10, 1 nV
absolute, analytic Jacobian checked against finite differences to 1e-8;
Radau and BDF agree to 1e-5 V through a clipping burst). Its own ctest
self-test (`Acustra.PiezoReference`) checks it against closed forms. It
shares no code or coefficients with the engine. Its results are the CSV
fixtures in `Tests/Fixtures`, and `Tests/PiezoCircuitTests.cpp`
(`Acustra.PiezoCircuit`) holds the engine to them:

| Check | Result |
|---|---|
| DC: IN, B | 4.499993, 4.499998 V; U1B's rails and U1A's limits about the operating point equal the engine's to 0.1 mV |
| Small signal, 5-20 Hz | 0.003 dB, every rate |
| 20 Hz-12 kHz, 44.1 / 48 kHz | 0.33 dB, 1.4 deg / 0.23 dB, 1.3 deg |
| 12 kHz-0.45 fs, 44.1 / 48 kHz | 0.57 / 0.36 dB |
| 20 Hz-20 kHz, 96 / 192 kHz | 0.15 dB, 0.38 deg / 0.009 dB, 0.54 deg |
| HD2-HD5 and THD, 1-12 dB over the clip, 100 Hz / 1 kHz / 5 kHz | within 0.30 dB (100 Hz and 1 kHz within 0.13 dB); HD4 of 5 kHz, at 20 kHz, reported only: 1.1-7.3 dB low |
| THD below the clip (-40 to -1 dB) | under -150 dB |
| Aliasing, 1 kHz, 3 / 6 dB over the clip (44.1 / 48 kHz) | -70 / -77 dB; -66 / -73 dB (a bare clip: -53, -49) |
| Aliasing, 3 kHz, 3 / 6 dB over | -57 / -53 dB; -47 / -46 dB (a bare clip: -37, -33) |
| Overload bursts, 500 Hz, +3 / +10 / +20 dB | Vout through the burst within -50 to -55 dB of the circuit's; C3, C4, C5 and U1A's input over the 2.96 s after it within 0.02-4.4% (C4's time constant 0.3338 against 0.3339 s at +3 dB, 0.2993 against 0.2992 s at +10 dB) |

Spec gates changed, each for a measured reason:
- In-band at 44.1 kHz is gated at 0.35 dB, not 0.25: the saddle filter's
  own fit is 0.34 dB off at 11.6 kHz there (no real filter matches the
  analog phase that near Nyquist; the spec's own table gave 0.33 dB).
- Harmonics above 0.375 fs are reported, not gated: HD4 of 5 kHz, at
  20 kHz, comes out 1.2-7.2 dB low, where the BLAMP's kernel rolls off.
- Aliasing 6 dB over the clip at 3 kHz is gated at -45 dB, not -50: the
  BLAMP alone reaches -49 dB there on a bare clip, and U1A's range and the
  diodes, which engage from 3.7 and about 5 dB over U1B's clip, cost up to
  2.5 dB more through C3 and C1.

**Departures from the design spec**, each for a measured reason:
- The spec's 4-point polyBLAMP (Esqueda, Bilbao and Valimaki) was built and
  measured first. Its cubic B-spline droops inside the band: each corner
  leaves an extra 1/6 of its slope change at DC (the sampled residuals sum
  to tau^2/2 - tau/2 + 1/4 against the band-limited 1/12), which moved
  HD2-HD5 by up to 0.7 dB at 1 kHz and 7 dB at 3 kHz against the
  band-limited clip, and on the one real playing that clips (nylon, Pick at
  velocity 127 at the bridge) it left the output 12 dB further from the
  band-limited clip than a bare clip (-52 against -64 dB). The 12-tap
  windowed sinc keeps harmonics below 18 kHz within 0.3 dB, folds back as
  little as the polyBLAMP on sines, and leaves that strum 7 dB better than
  a bare clip (-65 / -72 dB at 44.1 / 48 kHz, against -58 / -64). It costs
  four more samples of latency (seven in all, 0.15 ms).
- The diodes are Shockley diodes, not a fixed 0.40 V drop: at 100 Hz they
  conduct a few microamps (0.32 V) and at 500 Hz, 20 dB over, a few hundred
  (about 0.5 V), and the fixed drop put HD4 at 100 Hz, 6 dB over, 0.8 dB
  off the circuit's (0.12 dB now). The diode equation's backward-Euler
  solution is a function of the drive alone, so prepare() tabulates it
  (1025 points to 8 V past U1A's range, cubic Hermite with exact slopes,
  within 5 nV); a Newton solve per conducting sample cost 13 us per block
  when driven hard, the table 4 us.
- The clip's corners are placed on the drive U1A's input would give if its
  range and the diodes did not stop it. Placed on the actual drive, U1A's
  corner, a sample or less from U1B's at 3 kHz, bent the cubic: 6 dB over,
  3 kHz folded back at -41 dB.
- The op-amp's common-mode input capacitance and a picofarad of stray at
  the jack and the input are in the engine's input divider (0.783 rather
  than 0.788, 0.05 dB), because the reference has them.
- The reference's op-amp outputs are their internal nodes through the swing
  limit, without the 10 Ohm open-loop output impedance (milliohms closed
  loop); as a resistor it put 5e9 /s modes in the system that stalled the
  solver with round-off, as did an absolute tolerance of 1e-13 V on states
  that sit at zero. The output node carries the DI cable's 500 pF instead of
  a stray (a 3 MHz pole with R9).
- Silence takes up to 3.5 s after the hardest strum's hardest moment, 5.4 s
  after a burst 15 dB over the clip (the gate is 5 s, 7 s for the latter);
  the spec's 1.5 s would be faster than the circuit settles.

**Is it softer?** Set 20's five pieces rendered with B and with C, Capture =
Piezo; C minus B in dB per octave band, each render RMS-normalised first:

| Piece | 63 | 125 | 250 | 500 | 1k | 2k | 4k | 8k | 16k |
|---|---|---|---|---|---|---|---|---|---|
| 1 steel pick strums | +6.2 | +3.2 | +0.8 | -0.2 | -0.7 | -1.1 | -1.9 | +5.1 | +3.7 |
| 2 steel pick accents | +7.8 | +3.8 | +0.9 | +0.3 | -0.2 | -0.6 | -1.6 | +5.6 | +4.2 |
| 3 steel travis | +5.0 | +1.9 | -0.5 | -1.4 | -1.9 | -2.4 | -3.0 | +3.9 | +2.4 |
| 4 nylon finger arpeggio | +3.7 | +0.8 | -1.3 | -2.6 | -3.1 | -3.5 | -4.6 | +2.8 | +1.2 |
| 5 steel pick ladder | +6.2 | +2.5 | +0.9 | -0.3 | -0.7 | -1.0 | -1.7 | +5.1 | +3.7 |

It is softer where B was loud: the 4 kHz octave, the honk, drops 1.6-4.6 dB,
and the saddle's resonance, now at 5.85 kHz with Q 3.3 (+10.6 dB), about as
strong as B's (+9.7 dB at 4.86 kHz, Q 3), sits higher, where it fills B's
dark top octave instead (+2.8 to +5.6 dB at 8 kHz; B was 10.4-12.2 dB under
A there, so C is 5.8-7.6 dB under). And it has more bass: +3.7 to +7.8 dB
at 63 Hz, because the real preamp's only audible low corner is C3's 31 Hz,
where A and B both had the Adamas element's 177 Hz. Against A (adding
Set 20's own B-minus-A octaves), C keeps the piezo character in the treble
at a little over half of B's excursion: +3.2 to +4.4 dB at 4 kHz where B
had +5.8 to +7.8, and -5.8 to -7.6 dB at 8 kHz where B had -10.4 to
-12.2; at 63 Hz it is +3.4 to +7.0 dB over A. Whether that is "softer" as heard is Set 22's
question; if C is still too much, the documented ranges above give the
lever (the soft end, Q 2.0 / +6.8 dB, or f0 anywhere in 5-7 kHz), not a
taste EQ.

**Headroom** (CaptureTests and CalibratePiezo): normal playing never clips.
The hottest reference strum (the Pick at velocity 127, over the six presets,
both strings and Touch 0 / 0.58 / 1: Dreadnought, nylon, Touch 1) puts
2.12 V on the element (Zollner's 1-2 V for a piezo played loudly) and
1.67 V at the jack, 1.4 dB under U1B's swing and 3.5 dB under U1A's range; a
steel Pick strum 1.41 V (5.1 dB); a Finger strum 0.67 V (11 dB); the
player's own nylon strums at velocity 127 come within 0.25 dB. Nylon with
the Pick at velocity 127 right at the saddle (Pluck Position 0) drives U1B
2.2 dB past its swing (steel there keeps 2.2 dB), the one playing that
clips, and the BLAMP keeps what it folds back at -65 / -72 dB.

**Cost.** The chain alone, C++17 -O2 -fno-builtin as the Rack Extension builds
it, per 64-frame block at 48 kHz, best of 15 on a loaded machine: 1.19-1.44
us against B's 0.68-0.83 us in normal playing (+0.5 us); driven far past
the clip, with U1A's range and the diodes in play every sample, up to 4.1 us
(B 0.9 us). The whole engine, six ringing strings, B and C built into one
binary and interleaved over 40 runs, plug-in flags and Rack Extension
flags, Capture on the microphones or on Piezo with the Piezo output: -2.9%
to +1.0% (-3.6 to +1.1 us on 96-126 us), within the machine's noise; not yet
run through the Rack Extension's native CPU matrix. No oversampling; the
same per-sample cost at every rate.

**Unchanged:** the microphones. 288 of 288 renders with Capture on the
stereo or mono microphone (the six presets, both strings, Finger and Pick,
the loudness grid's six performances) are byte-identical to 7e3f22d. ctest
(28 tests, the Python ones with NumPy and SciPy) and the plug-in's tests
pass; the engine builds warning-free as C++17 with -Wall -Wextra -Werror.
Sessions on Capture = Piezo sound different; the Rack Extension's goldens for
Piezo patches change with the submodule bump.

Not modelled, and the likely reasons a real install is softer still:
friction of the saddle in its slot (some 20 N static against a few newtons
of dynamic force) that bypasses the element; the saddle's own bending mode
near 8.4 kHz (a bone-beam estimate); the saddle's inertia under the bridge's
own motion (exact below 4 kHz but up to 7 dB off above 6 kHz, so left out;
the one-way model's form error against a fully coupled one is about 0.9 dB
third-octave below 4 kHz); the piezo's small effect back on the acoustic
tone; and tension modulation's quasi-static force (Watson's measurements
put longitudinal forces 7-10x below transverse).

## 2026-09-29 — at the user's request: the separate Mic output withdrawn, Piezo stays

Not a listening verdict: the user asked for it. After the separate Mic and
Piezo outputs below, they wrote on 2026-09-28 "remove legato control and
feature. put piezo output separately to the backside." and then "back side:
only L+R+piezo, cv inputs, icons, that is it." Later messages narrow earlier
ones, so the stereo Mic output is gone and only the Piezo output stays
alongside Main, in the Rack Extension's back panel and in the plug-in.

What this repository now does:
- `AcustraEngine::OutputBuses` is `{ float* piezo }`: `process(left, right,
  buses, numSamples)` renders Main (still Capture-selected) and, when
  `buses.piezo` is not null, the mono Piezo line in the same pass; a null
  pointer is never written and costs nothing extra: the piezo chain runs
  every sample whatever Capture selects, so a switch lands on warm state.
  `Performer::beginBlock` and `Performer::process` take the
  same struct and split it at events like Main. The two-pointer forms are
  unchanged.
- The plug-in has two output buses: "Output" (stereo, always on) and the
  optional "Piezo" (mono, disabled by default), now bus 1. Saved sessions
  load as before, since the bus layout is the host's and not part of the
  plug-in state; a session saved with Piezo enabled reloads with it off and
  the other way round and plays the same samples (PluginProcessorTests).
  The Mic bus was never released.
- The microphones still reach Main through Capture = Stereo mic or Mono mic.

Evidence: Main and Piezo are byte-identical to 688d687. A harness plays the
performance battery through the player at 44.1/48/96 kHz, blocks 64 and 127,
gathering and not, plus a sweep of both materials over every construction,
body, capture, picking, tuning, bridge, model and the knobs (246 renders),
each twice: Main alone, and Main with the Piezo output requested. All 984
hashes (Main alone, Main with Piezo, Piezo, and the unrequested Piezo buffer
left untouched) match the same harness built from 688d687, where the Piezo
output was requested as `{ nullptr, nullptr, piezo }`. Through the plug-in's
processBlock, the battery at 44.1 and 48 kHz, blocks 127 and 256, gathering
and not, plus every Capture with each string material (134 renders), each
with the Piezo bus off and on: all 402 hashes (Main off, Main on, Piezo)
match a 688d687 build of the plug-in with Mic off and Piezo on. With Capture
held on Piezo, the Piezo output equals both sides of Main on all 7,392,000
compared samples of the battery, both materials. Cost per 64-frame block of
six ringing strings at 48 kHz, best of 9 interleaved runs: 49.79 us Main
alone, 49.92 us with Piezo (+0.27%).

## 2026-09-29 — at the user's request: an analog model of the piezo (its sound awaits Set 20)

Superseded the same day by "the piezo as its real circuit" above; Set 20's
verdict on this chain is recorded there.

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"add analog component modelling for the piezo so it is more realistic". The
constants below marked chosen are this project's choices, not measurements,
and the model as a whole has not been heard blind. Its sound awaits Set 20's
blind pair: the previous piezo (the 177 Hz electrical load alone, 9937b0a)
against this chain. The verdict is recorded here when it comes.

The chain (`AcustraEngine::PiezoDesign`, `renderPiezo`), in signal order. It
feeds both Capture = Piezo on Main and the Piezo output, which read the same
sample:
1. Weighted saddle force. Each string's force on the saddle,
   F_i = inc_i - Z_i (x + u_i r), weighted -0.8, +0.4, +0.9, -0.3, +0.6 and
   -1.0 dB low E to high E, scaled to sum to six (chosen, inside the +-1-2 dB
   of a good install), plus the axial force at unit weight (zero while
   longitudinalGain ships at 0; the weight is unvalidated: the surrogate's
   scale is far from physical, a Pick strum reaching +-4.4 V at the element
   with longitudinalGain 0.05 and +-18 V at 0.2, and the string's break
   angle over the saddle would argue for 0.3-0.6, so it waits on a re-fit
   of longitudinalGain). Three sums per string alongside the
   junction's own and a second derivative; unit weights reproduce the
   reaction force bit for bit.
2. Saddle mass on the element: a resonant low-pass, unit DC gain, f0 = 5 kHz,
   Q = 3 (placed from Zollner's bridge-piece stiffness; f0 and Q chosen).
3. Charge to voltage: sensitivity S = 35.1104 V per engine force unit, set by
   `Tools/CalibratePiezo.py` so the hottest reference strum peaks at
   Zollner's 1 V: an open E major downstroke at velocity 127 with the Pick,
   at 48 kHz, over the six Guitar presets strung with each material and
   Touch 0, 0.58 and 1 (the hottest is Bellido 1978, nylon, Touch 1). A
   Finger strum at velocity 127 peaks at 0.32 V. The physical cross-check
   (tension times slope at 0.2 V/N, with the fitted 6.1 mm displacement
   unit) gives 58.56 V/unit, a ratio of 0.60, inside the factor of two the
   design allows. Then the existing 450 pF / 2 MOhm electrical load,
   unchanged. (First anchored on the Finger strum, at 108.328; see the
   review note below.)
4. Preamp buffer: exactly linear to 0.8 of its rails, then safetyLimit's C1
   curve toward them, plus a*c^2 with a = 0.01 (0.5% second harmonic at 1 V).
   Rails 1.01 V positive and 1.23 V negative (chosen asymmetry).
5. Output coupling: a 5 Hz DC blocker. No EQ.
6. Level: per-material trim on top of the material reference, steel 2.59727
   (+8.29 dB) and nylon 2.98809 (+9.51 dB): the median BS.1770 loudness of
   Capture = Piezo equals the stereo microphones' over the loudness grid
   (six constructions x both strings x Finger and Pick x six performances,
   72 pairs per material; residual median 0.00 LU). The piezo was 8.4 LU
   (steel) and 9.6 LU (nylon) below the microphones before.

Where the implementation departs from the design spec, each for a measured
reason:
- The saddle resonance is Vicanek's matched biquad, not a prewarped TPT SVF.
  Prewarped bilinear reads 9.1 dB low at 15 kHz at 44.1 kHz (7.2 dB at
  48 kHz; computed from its transfer function), so the spec's own
  44.1-vs-96 kHz consistency test would fail by 7.6 dB at 15 kHz. The
  matched design is within 0.28 dB of the analog
  response to 15 kHz at 44.1 kHz, with the same DC gain, gain Q at f0 and
  peak (9.665 dB).
- The rails are swapped from the spec's 1.23 V positive / 1.01 V negative.
  The saddle force's larger excursions are negative (the anchor strum peaks
  at -1.00 / +0.55 V), so the higher rail takes them. Which sign the
  element's wiring gives a downward force is arbitrary.
- The saddle filter's two states are flushed together: flushed one at a time
  they held each other near the 1e-30 floor indefinitely at 44.1 kHz.
- Tests changed where the spec's target was not the analytic one: the
  resonance's peak frequency is checked against the analog peak,
  f0 sqrt(1 - 1/(2Q^2)) = 0.972 f0, not f0; its roll-off against the analog
  slope (-13.8 dB/oct from 2 f0 to 4 f0, not -11 to -13); the second harmonic
  at 0.5 V (a 1 V sine reaches the lower knee at 0.808 V and reads -32 dB,
  from the knee's asymmetry, not the -46 dB of the even-order term).
- Aliasing is gated on the hardest strums, Finger and Pick on both strings
  at velocity 127 and full Touch, against an 8x-oversampled run with the
  host-rate coupling applied to both (-106 to -133 dB at 44.1 and 48 kHz).
  Run through the coupling at each rate, the coupling's own
  0.003 dB high-frequency difference read as -70 dB "aliasing". The spec's
  1.2 V sine sweep is not adopted: straight into the curve it folds back at
  -25 dB from 8 kHz up (at -18 dB through the saddle peak at 5 kHz), which
  only oversampling could meet (measured with the spec's rails), and no
  playing puts that much steady signal there.
- Rate consistency is tested on the chain (saddle and load: 0.28 dB, 44.1 vs
  96 kHz, 50 Hz-15 kHz). The whole instrument's piezo spectra differ by up to
  4.2 dB between those rates with the previous piezo too (the strings, on
  nylon strums at 12.7 kHz); the new chain changes that by at most 0.52 dB
  in any third octave (strums, single notes and an arpeggio, both strings).
- A Capture switch is gated against its own crossfade. Against the unswitched
  renders alone it rose up to 1.26x, the crossfade's level change where mic
  and piezo differ for that note; the switched render equals the crossfade of
  the two unswitched renders to 3.7e-9.
- Silence: the engine's saddle force does not reach exact zero after a note
  (still nonzero 120 s after release, with the previous piezo too): last-bit
  rounding in the saddle sums holds it near 1e-21 to 1e-15. The chain reads
  a force below a picovolt at the element (-240 dBV) as none, so after a
  released chord Main on Capture = Piezo and the Piezo output reach exact
  zero in 14.5-20.2 s (steel and nylon, 44.1-96 kHz) and stay there; the
  chain's own ring-down is exact zero 1.13-1.15 s after its hardest moment,
  at 44.1-192 kHz. The microphones' own residue is unchanged: after a steel
  chord at 48 kHz, or a nylon one at 96 kHz, Stereo mic still carries about
  1e-12 indefinitely, as it did before this change. After a steel chord's
  release the Piezo output
  now stays above the Rack Extension's 1e-6 idle threshold for 4.18 s
  (3.45 s before), the level match's 8.4 dB.
- The per-phrase level spread is reported, not gated: microphones minus
  piezo runs -3.42 to +4.80 LU on steel (46% within 2 LU of the median) and
  -3.08 to +4.56 on nylon (62%). It follows the body (the piezo hears the
  bridge force, not the radiating top: Dreadnought 10.3 LU, Bellido 5.5 LU
  before trim) and Pick against Finger (6.5 against 10.3), which one trim per
  material cannot remove.
- Not done: no open recording was measured (nothing is downloaded), and the
  outboard-DI candidate (1 nF, 10 MOhm, 16 Hz) is not built; it is the spec's
  second pair, only if the first picks this chain.

Unchanged: the microphones. Harness renders through the player (the battery
at 44.1/48/96 kHz, blocks 64/127, gathering and not, plus a sweep of both
materials): all 246 Mic-output renders and 232 of 246 Main renders are
byte-identical to 9937b0a; the 14 that differ are the ones with Capture on
Piezo. Through the SDK-native Rack Extension module, 60 of 64 renders are
byte-identical; the four that differ are the Capture = Piezo ones.

Cost per 64-frame block, six ringing strings at 44.1 kHz, 40 interleaved
runs, host build: +0.7% to +1.7% on the median (plug-in flags, and C++17 with
-fno-builtin), under the design's 2%. Through
the SDK-native module (the Rack Extension's `Tests/cpu/build_native.py` and
`run_cpu_matrix.py`, the wrapper on branch acustra-outputs over each DSP):
+0.6% to +1.9% of the mean per 64-frame batch over chord, strums, pick run,
changes, bends and tail at 44.1 and 48 kHz (3 runs each; tail at 48 kHz read
+3.1% there and +1.4% over 7 runs, chord +1.7-1.8%), about 0.4-1.2 us on
40-75 us; idle stays at 0.2 us.

Existing sessions on Capture = Piezo (and the retired Saddle piezo and
Magnetic, which load as it) sound different and play louder: about 8 dB on
steel, and about 15 dB on nylon, where the level match stacks with nylon's
own 5.47 dB rise (2026-09-28). The
Rack Extension's goldens for Piezo patches change with the submodule bump.

Revised after review, the same day: the first calibration anchored S on the
Finger strum, and a Pick strum drives the saddle about 2.5-3x harder. With
it, velocity 100 with the Pick reached the knee and velocity 127 lost 5-7 dB
of its peak (7.4 dB on nylon) with aliasing at -57 to -59 dB, failing the
spec's own knee and aliasing gates, which had been run on Finger alone. S is
now anchored on the hottest Pick strum (item 3), a third of what it was, and
the gates run on Finger and Pick on both strings: velocity-100 strums peak at
0.23-0.70 V against the 0.98 V knee at any Touch; velocity-127 strums lose at
most 0.06 dB (the hottest preset at 44.1 kHz); the player's own strums, each
string at its own drawn level, lose up to 1.0 dB (steel) and 1.4 dB (nylon)
on their hottest instant over twelve strokes, across the six presets at 44.1
and 48 kHz, with aliasing at -69 to -83 dB (the default guitar: 0.85 and
1.15 dB, as the test prints).
Only the edge of the range overdrives it: the Pick at velocity 127 at Pluck
Position 0, right at the saddle, peaks at up to 1.95 V on nylon and 1.40 V
on steel (any preset and Touch), losing up to 4.3 and 1.9 dB of one
downstroke's peak (4.9 and 3.6 dB over twelve of the player's strums) with
-61 to -69 dB folded back. It is kept as the overload a real onboard preamp
gives there: the physical estimate (58.56 V/unit) puts that attack near
3 V at the element. Anchoring S on it instead would halve S again, to 0.31
of the physical estimate, and leave the knee all but unreachable;
oversampling the curve (2x, or ADAA, which the spec rejected for its
half-sample loss) is the remedy if the fold-back is ever heard. The trims
moved by 0.07 and 0.09 LU. Median microphones minus
piezo splits by playing as before: about +2.0 LU with Finger and -1.8 LU
with the Pick on either string.

## 2026-09-28 — at the user's request: separate Mic and Piezo outputs

Superseded in part on 2026-09-29: the Mic output was withdrawn at the
user's request and only the Piezo output stays (see above).

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"add mic + piezo as separate outputs to the back side", and when asked
chose "Main + Mic + Piezo (Recommended)" for the Rack Extension's back panel
and, for the plug-in, "Yes, as an aux bus (Recommended)".

What this repository now does:
- `AcustraEngine::process(left, right, buses, numSamples)` renders Main
  (still Capture-selected) plus any of `OutputBuses { micLeft, micRight,
  piezo }` in the same pass; a null pointer is an output not wanted.
  `Performer::beginBlock` and `Performer::process` take the same buses and
  split them at events like Main. The two-pointer forms remain and render
  exactly the samples they did before.
- Mic is the stereo microphone pair with the Width law, whatever Capture
  selects; Piezo is the loaded saddle piezo (the electrical load already
  shipping), mono. Each is at the level Main has for that route and passes
  its own copy of the safety limiter; nothing is shared between outputs.
- The plug-in has optional "Mic" (stereo) and "Piezo" (mono) output buses,
  disabled by default; Main is unchanged and so are saved sessions (bus
  layout is the host's, not part of the plug-in state). AU enables every
  bus, as Audio Units have no disabled buses.

Evidence: 246 harness renders (the battery through the player at
44.1/48/96 kHz, blocks 64/127, gathering and not, plus a sweep of both
materials) are byte-identical before and after. Over the whole battery at
blocks 64 and 127, Main is bit-identical with and without the outputs
wanted; with Capture held on Stereo mic, Mic is Main bit for bit; with it held
on Piezo, Piezo equals both sides of Main on all 7,392,000 compared samples,
both materials; each output is identical whatever Capture selects. Cost per
64-frame block of six ringing strings at 44.1 kHz, best of 12 interleaved
runs: 52.09 us before, 52.12 us after with no outputs wanted, 52.49 us with
Mic and Piezo both wanted (+0.7%).

## 2026-09-28 — at the user's request: nylon as loud as steel

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"nylon is a bit quite, normalize it with the steel".

Measured with Tools/MeasureMaterialLoudness.py through the shipping renderer:
the six factory constructions (the plug-in's Guitar presets), each strung
with steel and with nylon; soft, medium and hard single notes up the neck,
alternating strums, a Travis-style arpeggio and two ringing chords; Finger
and Pick; default Output, stereo microphones. That is 72 renders per material,
measured as BS.1770-4 integrated loudness and as RMS.

| median | steel | nylon before | nylon after |
| --- | ---: | ---: | ---: |
| whole grid, LUFS | -27.03 | -32.50 | -27.03 |
| whole grid, RMS dB | -29.95 | -35.97 | -30.49 |
| presets as they ship, LUFS | -25.45 | -34.46 | -28.99 |
| presets as they ship, RMS dB | -29.53 | -37.82 | -32.35 |

The paired median of steel minus nylon on the same construction and playing
was 6.21 LU before and 0.75 after.

What changed: nylon's output reference, 1 since it kept the normal-led pluck,
is now 1.8774 (+5.47 dB). That is the whole-grid median gap, so nylon's median
loudness over the grid equals steel's.

Why the grid and not the presets alone: the reference is a factor per string
material, applied whatever the body. The nylon presets play an Auditorium
cedar body, which is itself about 2.4 dB quieter than the Dreadnought with
steel strings on it too. Closing the full 9.01 LU preset gap would leave
nylon about 3 dB louder than steel on any one body. If the user wants the
Classical preset itself level with the Dreadnought preset, that is a
further 3.5 dB, a preset-level question for the Rack Extension's factory
patches rather than this reference.

Saved sessions: when steel's reference rose (the comment above
`steelParallelPluckReference`), the aim was that a session keeps its
loudness through a model change the user did not ask for. This change is the
opposite case: the user asked for nylon to be louder. So there is no
migration, and every nylon session, saved ones included, plays 5.47 dB
louder at the same Output. A session whose Output was raised by hand to make
up for quiet nylon will now be louder by the same amount. The Rack
Extension's nylon factory patches, whose Output sits at the top of its range
to make up for the old gap, need retuning there.

What did not change: every steel sample, and every nylon sample apart from
that one gain.
- Harness renders through the player: new/old = 1.8774 to within 1.4e-7
  on every nonzero sample, all captures, both bridges, both models and all
  knobs. The only exception is the battery performance that switches
  material mid-note, where the reference glides to the new value instead.
- All 39 nylon models of the physical-fit corpus: within 1.2e-7 (one float
  rounding). All steel models and all targets are byte-identical.
- The benchmark does not see the gain. FitPhysicalModel.py mean-subtracts
  its attack, spectral and body levels; its onset, pitch and decay floors
  are relative to each note's own peak; and its dynamics term is
  mean-subtracted within each group. Nylon's scores moved by float rounding
  only (training 7.031332769 to 7.031332692, validation 6.041761395 to
  6.041761148), and steel's and the flat-top rows' did not move at all.
- The loudest nylon grid render now peaks at -4.29 dBFS, below the output
  safety limiter. (Corrected 2026-09-29: that holds for this grid only.
  Velocity-127 strums with the Pick on the larger nylon bodies reached the
  limiter: the audit measured up to +4.4 dBFS before it on the Bellido's
  Dreadnought (F3), and with Touch 1 at the saddle they reached +6.05 dBFS
  by 2026-09-29; see "every construction as loud as the default".)

## 2026-09-28 — at the user's request: legato removed everywhere

Not a listening verdict: the user asked for it. On 2026-09-28 they wrote
"remove \"legato\"", and when asked where it should go they answered
"Everywhere": off the Rack Extension's panel, automation and CC68, and out of
the instrument's shared playing logic, so neither the plug-in nor Reason has
it.

What went, in this repository:
- the engine's legato mode (`setLegato`): the hammer-on (`hammerString`), the
  fretting hand's stack of held notes per string and the pull-off to the note
  under the top one (`chooseLegatoString`, `releaseLegatoNote`);
- the finger lift that release velocity drove in legato mode (`liftFinger`,
  the engine's `noteOff` lift argument, the lifting finger's touch damping),
  and the helpers only those gestures used (action height, fretting
  clearance, the fretting-hand energy law and the three wave-state writers);
- the player's CC68 handling (`legatoDown_`): CC68 no longer turns off strums
  or chord shapes, no longer ends a gathered chord, and does nothing at all;
- the fretting-hand demo (07), its tests, and the text in the plug-in's
  Picking tooltip and the README.

What stays, because it is not CC68 legato:
- note-off damping at every release velocity, exactly as it sounded with the
  footswitch up, which was the default;
- a repeated key replucking its own string, sustain, CC2, CC1, MPE (its
  channel pressure only ever biased vibrato; a comment about pull-offs went),
  string-per-channel mode, same-sample strums and chord shapes, Gather Chords;
- the Performer's `noteOff` still takes a release velocity, so a front end's
  MIDI spelling is unchanged; nothing reads it;
- the recording-only AG-PT hammer-on audit (Tools/BenchmarkHammerOnNotes.py),
  which never ran the engine.

Every render that does not send CC68 is byte-identical to main (cd73763): 234
of 246 renders of main's performance battery and a parameter sweep through
the player at 44.1/48/96 kHz, and all eleven remaining demos. The twelve that
differ are the two battery performances that sent CC68.

## 2026-09-29 — Set 21: the midpoint preferred; a lighter body measured to stand in for it

**Verdict (by ear).** Blind Set 21 put the midpoint (`cand/body-mid`, B 1,
D 0.85, C 0.075, E 0.075) against B+D (main cd73763) on Set 19's five steel
pieces. Overall the listener chose the midpoint, with the note "not a big
difference". (The per-pair answers are not in this record.) Told that the
midpoint costs about +40% (strums) / +55% (a held chord) CPU per 64-frame
block over B+D, the listener wrote: "ad cpu usage - as you say, difference is
small, so maybe go with the cheaper cpu option, given it is so much more cpu
expensive. but try to get as close to my preference as possible."

**What ships on `cand/body-lite` is a measured stand-in for that by-ear
choice, not a choice made by ear.** Nobody has heard it against the midpoint.
It was chosen by the numbers below, as the cheapest body found that measures
close to the midpoint, and a blind check against the midpoint would be the
by-ear test of it. In `Source/DSP/SteelBodyBlend.h`:
- **B 1 and D 0.85** as in the midpoint. D is data (`MeasuredBodyData.h`,
  unchanged), so it costs nothing.
- **C is gone.** `MeasuredBodyDecayGridData.h` and its generator
  `Tools/GenerateBodyDecayGrid.py` (and the generator's ctest) are removed:
  the header was the tool's only product and nothing else reads either. Both
  stay in git history (cand/body-decay-q-grid, cand/body-mid). At 0.15 the
  grid's difference sat 24-26 dB below the music; it cost 234 modes (about
  11 us per block). Its one measurable trace, a 0.3-0.5 dB darker 12.5 and
  16 kHz third-octave at 0.075, is lost with it.
- **E at 0.075, but only its modes below 550 Hz**
  (`steelBlendJointBandHz`): 9 of the joint body's 131 radiation modes
  (83.5, 90.3, 179.2, 208.4, 227.7, 371.9, 411.1, 484.6, 516.2 Hz) and the 8
  bridge modes among them (all but 227.7 Hz, which has no bridge residue).
  Each is E's own mode at its own index in the joint array, on the whole joint
  body's Shape morph, so it rings exactly as in the midpoint. A bridge mode is
  kept only with its radiation twin.
- **Below 550 Hz** g21's radiation and B's bridge play at 0.925, as in the
  midpoint. **Above it** E is not played, so B's bridge is whole (1.0) and
  g21's radiation plays at 1 - 0.2 × 0.075 = 0.985
  (`steelBlendHighJointFraction` 0.2). At 0.925 this body's energy above
  2 kHz against 100-400 Hz measured 0.5-0.6 dB under the midpoint's (E's
  high modes put back most of what the 0.925 takes); at 1.0 it measured
  0.1-0.2 dB over. 0.2 is the measured value between them, not a heard one.
- `ACUSTRA_BODY_MODE_COUNT` and `ACUSTRA_BRIDGE_MODE_COUNT` return to main's
  141 and 56.

**How the set was found.** First each mode's share of the midpoint-minus-
(midpoint with E off) difference was measured. An analysis build played all
131 joint modes with run-time masks, on Set 21's five pieces and a 16-note
sweep of single notes, E2 to C6 in minor thirds (1.4 s each, fingered; E6 is
fret 24, past the engine's 20).
- Radiation is exactly linear: the per-mode solo renders sum to the whole
  within -80 dB of the midpoint-B+D difference. Ranked by energy of each mode's share in 60-400 Hz and over the
  whole band: 179, 372, 90, 411, 228 and 208 Hz lead below 400 Hz; 729 and
  516 Hz lead 400 Hz-2 kHz. Above 2 kHz the energy is spread over many modes
  at 3-9 kHz.
- The bridge modes are not additive. Removed one at a time they move the
  waveform more than E does as a whole (179, 90, 83 and 208 Hz most; the
  mode shifts the string's drain and so the phase of every partial after
  it), so they were ranked by render, as heard.
- Then candidate sets were rendered and scored against the midpoint on the
  diagnosis's descriptors, as heard (each render RMS-matched to B+D per
  piece). Radiation modes kept by energy alone fell short: 16 modes captured
  only 38% of the pieces' descriptor move, because tilt was 0.5 dB too dark
  without E's high modes. The whole-band share rule above fixed that.
- Sets and bands tried, with the pieces / sweep capture: 7 modes below
  450 Hz 78% / 83%; 8 below 500 Hz 78% / 83%; **9 below 550 Hz 83% / 85%**;
  10 below 600 Hz 84% / 85%; 12 below 750 Hz 85% / 85%. Dropping 227.7 Hz
  from the 10 fell to 66% / 80%, dropping 516 Hz to 67% / 65%. E's weight at 0.065 or 0.085 measured
  further from the midpoint than 0.075, and so did a lower weight on E's
  bridge alone. The weight stays 0.075.

**Closeness to the midpoint** (lite = this body; midC0 = the midpoint without
its grid, the best any C-free body could do). Waveform difference to the
midpoint, dB re the midpoint's level, full band / 60-400 Hz, and the share of
B+D's difference energy it removes:

| piece | B+D | lite | midC0 |
|---|---|---|---|
| 1 finger singles | -23.9 / -23.6 | -37.0 / -42.7 (95% / 99%) | -48.4 / -60.9 |
| 2 finger chords | -22.1 / -22.9 | -40.1 / -44.7 (98% / 99%) | -50.0 / -62.3 |
| 3 travis | -23.4 / -23.9 | -38.8 / -43.4 (97% / 99%) | -49.4 / -61.6 |
| 4 pick melody | -25.2 / -25.0 | -28.9 / -41.9 (58% / 98%) | -36.1 / -62.9 |
| 5 pick strums | -20.6 / -21.3 | -33.4 / -43.2 (95% / 99%) | -41.2 / -61.4 |
| sweep E2-C6 | -22.3 / -21.9 | -34.9 / -41.7 (95% / 99%) | -43.0 / -59.1 |

Piece 4's remaining full-band difference is above 2 kHz: E's high modes and
the grid, left out. The spectral distance to the midpoint was also measured:
the rms dB over the third-octaves in the attack (0-40 ms), early (40-300 ms)
and late windows after each onset. Below 400 Hz the lite body removes 59-76%
of B+D's per piece, and midC0 91-95%. Over the whole band it removes 17-41%,
and midC0 59-77%; the rest of midC0's gap is C's 12.5-16 kHz.

The diagnosis's descriptors, each minus B+D (dB):

| descriptor | midpoint | lite | captured |
|---|---|---|---|
| body under E4 / A4 / E5 (piece 1, 80-300 Hz, 0.3-1.4 s) | +0.46 / +0.70 / +0.79 | +0.54 / +0.77 / +0.82 | 91% |
| 63-80 Hz, late, pieces 1-5 | +0.28 +0.06 +0.09 +0.04 +0.18 | +0.25 +0.01 +0.01 +0.01 +0.12 | 62% |
| 159 Hz third-octave, 40-300 ms | -0.32 +0.22 -0.07 +1.21 +0.03 | -0.27 +0.23 -0.05 +1.23 +0.06 | 93% |
| 200 Hz, 40-300 ms | -0.07 +0.10 -0.04 +0.11 +0.01 | -0.01 +0.12 -0.00 +0.17 +0.05 | 33% |
| 317 Hz, 40-300 ms | +0.01 -0.14 +0.13 +0.07 -0.01 | -0.01 -0.18 +0.12 +0.05 -0.04 | 61% |
| tilt (>2 kHz - 100-400 Hz) | -0.07 -0.35 -0.19 -0.36 -0.28 | -0.11 -0.37 -0.21 -0.37 -0.22 | 87% |
| sweep, 80-300 Hz in each note's ring | (mean |B+D - midpoint| 0.43) | | 89% |
| sweep, 63-80 Hz in each note's ring | (0.39) | | 97% |
| sweep, tilt per note | (0.36) | | 67% |

Captured = 1 - sum |lite - midpoint| / sum |B+D - midpoint| over the entries.
Over all the pieces' entries it is 83%, per piece 86 / 83 / 66 / 93 / 55%.
Pieces 3 and 5 move least between B+D and the midpoint, so small residues
weigh more there. Over the sweep's entries it is 85%. midC0 scores 96% and
93%. The 200 and 317 Hz entries move by under 0.15 dB between B+D and the
midpoint, and the lite body's residue there is 0.03-0.04 dB on average.

**Cost.** Thread CPU per 64-frame block at 48 kHz: steel on the Original
bridge, 12 s, a six-note strum every 250 ms / one chord held
(`scratchpad/lite/cpu/probe.cpp`, the probe the midpoint's entry used). The
figures are medians over 15 interleaved rounds (each a median of 3 runs) on a
loaded machine (load average about 25), with the paired per-round ratio
against B+D:

| build | B+D (main) | midpoint | lite |
|---|---|---|---|
| plug-in library (CMake Release, -O3), strum / held us | 55.9 / 41.1 | 79.0 / 63.4 (+41.5% / +54.7%) | 58.4 / 42.8 (+3.8% / +4.4%) |
| C++17 -O2 -fno-builtin, strum / held us | 57.3 / 41.1 | 79.4 / 63.7 (+40.5% / +54.8%) | 59.2 / 42.8 (+1.9% / +3.8%) |

**Checks.**
- Passivity and stability for every Shape and every Wood (`testSteelBlend`,
  4 × 4): the string-projected bridge mobility's real part is never below 0
  from 60 Hz to 10 kHz, and every bridge section and body pole lies inside
  the unit circle (largest radius 0.99983). A full chord left to ring decays
  (second 9 over second 1 below 6e-8).
- Every bridge section's residue matrix stays positive semidefinite.
- At each of B's aligned poles the port keeps at least that mode's share of
  the conductance B alone gives it (worst ratio 1.00001).
- Nylon renders are byte-identical to main (Set 21's pieces 1-3 on Original,
  the Bellido, and Jumbo/maple picked).
- The analysis build with the same set reproduces the scores to the digit.
- `ctest` 24/24 (Acustra.GenerateBodyDecayGrid removed), `AcustraDSPCxx17`
  builds, and the plug-in tests pass.

## 2026-09-28 — listening candidate: halfway from B+D to the blend (awaiting Set 21)

Set 19's verdict chose B+D overall and asked for "something between B and C
... B sounds like a stronger body but C is too bright". This is the midpoint,
on `cand/body-mid` (cand/body-blend 3c98653 with main cd73763 merged). **The
weights are by-ear candidate values taken from that sentence, not a
verdict**; Set 21 decides. Each is halfway between B+D (B 1, D 1, C 0, E 0)
and the Set 19 blend (B 1, D 0.7, C 0.15, E 0.15):
- **B 1**, as in both parents.
- **D 0.85**, in log Q, as data: `MeasuredBodyData.h` rewritten with
  `GenerateBodyForcePair.py --reweight` from the same `--plate-q median` fit
  the blend's 0.7 header came from (that run reproduces the committed 0.7
  header byte for byte). T1 178.5 Hz Q 14.31 (blend 14.83, D 13.82),
  208.7 Hz 28.67 (30.04, 27.37), 229.0 Hz 12.79 (13.55, 12.07), 286.8 Hz
  2.47 (2.65, 2.30; the Q >= 4 floor holds it either way). The header records
  0.85 and the engine static-asserts it against `SteelBodyBlend.h`. The decay
  grid was refitted beside it with `GenerateBodyDecayGrid.py` (the same tool
  reproduces the blend's grid byte for byte from the 0.7 header): its residues
  move 0.022%, and every gate passes (heard complex error 0.133, third-octave
  error 0.77 dB rms and 1.77 dB max).
- **C 0.075** above 1 kHz and **E 0.075** in parallel.

So on steel's own bridge the bridge is 0.925 B + 0.075 E and the radiation
is 0.925 g21 (0.8556 above 1 kHz) + 0.0694 grid + 0.075 E. The Fylde bridge
choice and nylon behave as in the blend.

**What "C is too bright" and "B stronger body" measure as (numbers, not
verdicts).** Set 19's renders, each RMS-matched to A over the piece as heard,
pieces 1-5; each component's effect is the blend against a build with only
that weight moved to B+D's value (D's header at 1, C's or E's macro at 0),
and the three effects sum to the measured C-B within 0.1 dB.
- C is not brighter than B in any spectral measure. Tilt (energy above
  2 kHz against 100-400 Hz): C-B -0.09 / -0.66 / -0.32 / -0.69 / -0.51 dB
  over the piece, +0.03 to -0.80 in the first 300 ms after each onset and
  -0.21 to -0.44 in the ring after it;
  Zwicker-weighted sharpness is lower on every piece; the 12.8 and 16 kHz
  third-octaves are 1.3-3.3 dB lower. Piece 1's eight notes: C's ring is
  darker on seven (E3 +0.4 dB tilt). The partials in C's ring are not louder
  above 400 Hz either (median per-peak change -0.7 to 0.0 dB). Of the tilt,
  E carries +0.12 / -0.37 / -0.13 / -0.61 / -0.18, D's remaining 0.3
  -0.13 / -0.21 / -0.11 / -0.01 / -0.15, and C's grid -0.02 / -0.01 / -0.02
  / -0.03 / -0.08 (the grid's difference signal sits 24-26 dB below the
  music).
- The 80-300 Hz body level is the same (C-B -0.04 / +0.08 / -0.09 / +0.04 /
  +0.05 dB), but inside it the weight moves up: in the first 300 ms after
  each onset the 159 Hz third-octave is 0.5-0.9 dB lower in C on every piece
  (E: -0.4 to -0.7; D's remaining 0.3: within 0.1), while 317 Hz is up to
  0.8 dB higher (E). 200 Hz moves with the piece: on the picked melody it is
  +0.9 to +1.3 dB (up to +2.9 at the onsets in a second analysis), half from
  E and half from D's shortfall (T1 damped less); on the finger single notes
  it is -0.6 at the onsets, from E. A thinner 160 Hz under a fuller
  200-320 Hz is the most plausible "weaker body". E does most of it, and D's
  shortfall shares the 200 Hz part. If "too bright" means the balance
  against that body rather than treble, it is mostly E too. The one place a
  brighter C shows up is piece 1's onsets: tilt +0.03 to +0.20 dB, E alone
  +0.29 to +0.51. The grid darkens the 12.5 and 16 kHz third-octaves by
  0.5-0.9 dB, so it is not neutral up there, though it barely moves the tilt.
- What C plausibly won on the finger single notes and the travis picking:
  a fuller bottom (63-80 Hz +0.4 to +0.7 dB, E) and more body under the
  treble notes (piece 1's ring, 80-300 Hz under E4 / A4 / E5 +0.9 / +1.4 /
  +1.6 dB, E +0.8 / +1.1 / +1.3, D's shortfall +0.1 to +0.3). The same
  component, E, carries these wins and the thinner 160 Hz, so no variant
  that removes one component would keep C's wins without the percept the
  listener named; none was built. The midpoint keeps about half of each
  (the treble notes' body +0.5 / +0.7 / +0.8 dB, 159 Hz -0.2 to -0.5 dB).

The midpoint on Set 19's pieces (numbers, not verdicts): its waveform differs
from B+D by -20.6 to -25.2 dB and from the blend by -21.3 to -25.6 dB (the
blend from B+D -15.1 to -19.6), RMS within 0.2 dB of B+D, and every band
descriptor above sits between the two, at about half of C-B.

Cost: a weight above 0 plays all of its part's modes, so the midpoint costs
what the blend did. Thread CPU per 64-frame batch at 48 kHz, steel on the
Original bridge, a C++17 -O2 -fno-builtin host build of the engine driven
for 12 s (a six-note strum every 250 ms / one chord held), median of 5
interleaved rounds: B+D 57.5 / 41.6 us, the blend
80.8 / 64.2, the midpoint 80.2 / 64.5 (+40% / +55% over B+D). The Rack
Extension native module's figures for the blend (Set 19's entry) therefore
stand for the midpoint too. `ctest` 25/25 and `AcustraDSPCxx17` (C++17,
-Wall -Wextra -Werror) build; `testSteelBlend` holds with E at 0.075 (B's
share 0.925).

## 2026-09-28 — blind verdict: B+D over the weighted blend, and a midpoint to try

The listener asked whether the Set 18 candidates could all be combined with
weights, B and D near 70% and the others at 10-20%. That blend was built on
cand/body-blend (3c98653). Its weights live in Source/DSP/SteelBodyBlend.h:
- B at 1.0 rather than 0.7. A 30% share of the Fylde bridge, blended as a
  passive admittance, moved the drains the string sees 0.7-0.85 semitone off
  B's poles in the T1 and rocking band. In renders F#3 started 13 dB weak and
  G2 lost 13 dB. That was measured, not heard.
- D at 0.7 (log-Q).
- C's decay-Q grid at 0.15 above 1 kHz.
- E's joint body at 0.15, in parallel.

Set 19 put three letters on the same five steel pieces as Set 18:
- A: the engine before B+D (201a664, Fylde bridge).
- B: B+D (main ac1687e).
- C: the blend.

The listener chose C on the finger single notes and the travis picking, and B
on the ringing chords, the picked melody and the picked strums. Overall they
chose B, with the note "something between B and C is the best - B sounds like
a stronger body but C is too bright".

What this licenses, by ear:
- B+D stays the shipping body.
- The blend does not ship.
- A candidate halfway between B and C is built and heard against B+D before
  anything changes.

The measured differences:
- C's difference from B sat 15-20 dB below the music.
- Octave bands matched within about 1 dB: C was 0.1-1.0 dB lower from 500 Hz
  up on three pieces and 1.1 dB higher at 125 Hz on one.
- Its level-match trims were up to 0.9 dB (against A, like B's).

Which component the listener hears as brightness is not yet measured; the
midpoint's build has to find it.

## 2026-09-28 — listening candidate: Set 18's bodies blended by weight (awaiting Set 19)

After Set 18 the listener asked: "if B-E are model enhancenments, could we
somehow combine them all, but weight them - all 10-20% but B and D maybe
70%?" This is that blend, built on `cand/body-blend` (cand/body-bd with the
C++17 Performer main merged, 43b3501). **The weights are by-ear candidate
values taken from that sentence, not a verdict**; Blind Set 19 (A main, B
the B+D merge, C this blend) decides. One of them, B, is not the value asked
for: at 0.7 it measured outside both parents, so B is played whole (below).
They are the four named constants of `Source/DSP/SteelBodyBlend.h`. None is
in the calibration vector, so BY_EAR in `Tools/OptimizePhysicalModel.py` is
unchanged. Since main took cand/body-bd (ac1687e), Set 19's A and B are the
same sound; A is the pre-B+D sound only if rendered from 201a664 on its
presets' Fylde bridge.

- **B 1, not the 0.7 asked for (measured, not by ear).** It was first built
  as asked: steel's own bridge 0.7 of B's aligned bridge (g21's, on its
  radiation's poles, x0.274) in parallel with 0.3 of the Fylde bridge the
  steel presets played before B, B's poles never moved part of the way (30%
  of the 1.9-semitone anchor shift would leave about 0.6 semitone between
  each bridge mode and its radiation peak, wider than the resonance: the
  band-pass ringing B removed). That sum is passive, but it is not 70% of B
  at the string. The string drains into the port the bridge makes with the
  anchors, (Y^-1 + K/s)^-1, whose peaks sit at the summed Y's zeros, and the
  Fylde's modes, which are not on the radiation's poles, moved them. Steel,
  Dreadnought, 48 kHz: the port kept 0.37 of the conductance B's modes alone
  give it at the 189.7 Hz radiation pole (B's share was 0.595), 0.26-0.49 of
  B+D's over 100 and 178-190 Hz, and grew a drain peak at 209 Hz (2.9 x
  B+D's). On Set 18's pieces the F#3 fundamental came in 13 dB weaker than
  both parents (-37.8 dB against B+D -24.4 and main -27.4 in its first
  250 ms) and then decayed only 3 dB in a second (B+D 19, main 10); G#3 in
  the E chord sat about 10 dB below both 0.6-2.2 s in; the G2 fundamental
  was 13 dB below B+D; piece 1 was 2 dB quieter. That is outside both
  parents, not between them. Moving the Fylde's modes onto the radiation's
  anchor/Wood map instead (tried in review) mended F#3 and G2 but left G#3
  decaying about 6 dB faster than both parents, and it would change what
  "30% Fylde" means, so it is left for the listener. With B whole, F#3
  starts at -25.5 dB and falls 16.6 dB in a second (B+D 19.0: D at 0.7 damps
  less), G#3 is within 1-2 dB of B+D, and G2 is -24.0 (B+D -24.2).
  `testSteelBlend` now checks, at each of B's 47 aligned poles and every
  string, that the port keeps at least B's share of B's own conductance:
  0.904 at worst (586 Hz) against 0.85; the 0.7 build read 0.366 against
  0.595 and fails it. The macro still takes a weight below 1 (with
  `-DACUSTRA_BRIDGE_MODE_COUNT=147`).
- **D 0.7, in log Q, as data.** The modes only the 150 Hz band reaches move
  0.7 of the way: Q = Q_asfitted^0.3 x Q_D^0.7. T1 17.48 -> 14.83 (D 13.82),
  208.7 Hz 37.33 -> 30.04 (27.37), 229.0 Hz 17.76 -> 13.55 (12.07), 286.8 Hz
  3.67 -> 2.65 (2.30; the engine's Q >= 4 floor holds it either way).
  `GenerateBodyForcePair.py --plate-q-t1-weight` (default: the blend header's
  value; `--reweight DIR` rewrites an earlier fit's header in seconds) writes
  it and records it as `measuredSteelT1PlateQWeight`, which the engine
  static-asserts against the blend header. The steel bridge generator applies
  the same power to an unpaired mode in 150-300 Hz; there is none, so
  `MeasuredBridgeData.h` is unchanged.
- **C 0.15, blended as bodies.** Above 1 kHz the radiation is 0.85 of g21's
  fitted top band plus 0.15 of C's decay-Q grid (`MeasuredBodyDecayGridData.h`,
  234 poles, `Tools/GenerateBodyDecayGrid.py` now writing the grid alone,
  refitted beside this bank's modes below 1 kHz: its residues move 0.09% from
  C's; the tool reproduces C's grid byte for byte from C's bank). Both
  reproduce the same measured response, so the sum does; what 0.15 brings is
  C's longer ring above 1 kHz, about 16 dB down.
- **E 0.15, a parallel copy.** E's joint-pole body (`MeasuredJointBodyData.h`,
  as 1813a88 wrote it, its level constant renamed
  `steelJointTopMobilityRatio`) plays its radiation (131 modes, on its own
  Shape morph and bank indices) and its bridge (56 modes on those poles,
  x0.323) at 0.15; everything above carries 0.85. It is E verbatim, so D does
  not reach it: its plate-Q rule starts at 300 Hz as E was fitted, and its
  185.9 Hz mode keeps Q 50.5 (162.9 Hz Q 17.1, 206.6 Hz Q 25.3) beside g21's
  D-damped 189.7 Hz Q 30.0 and 158.6 Hz Q 14.8. At 0.15 (-16.5 dB) that
  mode outlives g21's and carries the 186 Hz tail after about 0.2-0.3 s,
  partly undoing D there; its bridge modes ring about 0.35 semitone (about
  one bandwidth) from g21's radiation. It is expected to be inaudible at
  0.15; Set 19 is also the test of whether it is heard at all.

So on steel's own bridge (steel, Original guitar, Original bridge: what the
steel presets and a new session select) the bridge is 0.85 B + 0.15 E and
the radiation is 0.85 g21 (0.7225 above 1 kHz) + 0.1275 grid + 0.15 E. The
Fylde bridge choice keeps the Fylde alone as its bridge, under the same
blended radiation: every microphone capture of it differs from B+D's Fylde
choice (the saddle piezo, magnetic and loaded-piezo captures, which do not
read the radiation, do not), so it no longer sounds like the Fylde choice
before the blend. Whether it should is the listener's call. Nylon does not
read any of it.

What the build shows (numbers, not verdicts):
- Exactness. With B=1, D=1, C=0, E=0 (the four macros, and D's header
  rewritten at 1.0) the engine renders Set 18's five steel pieces on the
  Original bridge, pieces 1 and 5 on the Fylde, and the nylon piece
  byte-identically to the merge commit; a sweep of 768 cases (3 rates x both
  materials x both guitars x both bridges x 4 Shapes x 4 Woods, each also with
  live Wood, Shape, bridge, guitar and capture changes, 37-frame blocks at
  44.1 kHz) hashes identically too. Nylon in the blend hashes identically to
  main 201a664 over its 384 cases. A zero weight plays no modes.
- Passivity and stability. Every bridge section keeps a positive
  semidefinite residue matrix (rank-one ones to float rounding, 3e-7 of
  h r); the digital bridge's conductance is non-negative for every string
  from 60 Hz to 10 kHz at 8-96 kHz under every Shape. A full chord left to
  ring 60 s sets no new one-second maximum after 3 s (worst later window
  0.042 of the running maximum) and its last second is below 4e-12 of its
  loudest (RMS); strums every 250 ms for 60 s stay within 1.0% of their
  level and die away after release, at 44.1/48/96 kHz, on both bridges and
  under all 16 Shape x Wood pairs.
- Level against B+D (Set 18's pieces 1-5): the waveform differs by -15.1 to
  -19.6 dB, the octaves 63 Hz-8 kHz within 0.7 dB after level matching, RMS
  within 0.4 dB. With the Fylde share gone the blend is close to B+D; what is
  left to hear is D at 0.7 instead of 1, C's ring above 1 kHz and E.
- CPU per 64-frame batch at 48 kHz, thread-CPU p50, in the Rack Extension's
  own SDK-native Deployment module (`build_native.py`: SDK clang with -ccdsp
  -fno-builtin -ffreestanding, the --ph-disable-globals check, the SDK libc;
  `AcustraNativeCpuBench`), median of 3 interleaved runs, machine loaded:
  held chord / strums / pick run, main on its Fylde default 42.7 / 61.6 /
  54.2 us, B+D on the Original bridge 45.3 / 65.5 / 58.3, the blend 76.1 /
  97.0 / 92.2 (+68% / +48% / +58% over B+D; +78% / +57% / +70% over main),
  its Fylde choice 65.8 / 86.9 / 80.0. The 0.7 build was 79.1 / 99.8 / 93.9.
  The SDK IR is scalar, so the vector accumulators for the added radiation
  modes do not help there. The listener was told +35-45%; it is about
  +50-70%. At 48 kHz that is about 7% of the 1333 us batch period. At
  192 kHz (333 us) the blend's p50 is about 29% of the period for one
  instance and it missed the thread-CPU deadline tens to hundreds of times
  in 6 s on a loaded machine where B+D missed a few. Host builds (-O3 C++20
  and C++17 -O2 -fno-builtin, a strum every 250 ms / a held chord) were too
  noisy on this load to add to that (the blend 95-99 / 73-75 us, B+D 68-69 /
  48-50). Of the 0.7 build's +30 us strummed: C's 234 radiation modes about
  13, E's 131 modes and 56 bridge modes about 12.5, the Fylde's 44 bridge
  modes about 4 (now gone).
- Memory. The capacities grow from 141 to 497 radiation modes and from 56 to
  103 bridge modes: `sizeof(AcustraEngine)` 1,725,696 -> 1,823,696 bytes
  (Performer 1,754,192 -> 1,852,192), the SDK's peak allocation 1,755,280 ->
  1,853,280. Nylon and the Bellido guitar carry the slots too, unused.
- The benchmark against B+D (lower is closer; totals, not paired): the bank
  on steel's own bridge, Finger, steel training 6.4407 -> 6.4715 (+0.5%),
  development validation 6.4131 -> 6.4617 (+0.8%), flat-top 7.2752 -> 7.2591
  (-0.2%); Pick, training 5.8366 -> 5.8700 (+0.6%), validation 5.6115 ->
  5.6944 (+1.5%); the frozen test split 6.2868 -> 6.3362 (Finger, +0.8%) and
  5.6034 -> 5.6519 (Pick, +0.9%). The never-fitted corpora: Eastman picked
  6.3767 -> 6.3844 (+0.1%), finger 6.8426 -> 6.7876 (-0.8%), Martin HD28
  7.0770 -> 7.1476 (+1.0%). Nylon is unchanged. (The 0.7 build: +1.0 to
  +2.9% on the bank and test splits.)
To hear one weight changed, rebuild with its macro, e.g.
`-DACUSTRA_STEEL_BLEND_DECAY_GRID=0.3f` (B `_OWN_BRIDGE`, which below 1 also
needs `-DACUSTRA_BRIDGE_MODE_COUNT=147`; E `_JOINT_BODY`); for D edit
`ACUSTRA_STEEL_BLEND_T1_PLATE_Q`, run `GenerateBodyForcePair.py --reweight
<fit dir> --output <dir>` and copy its `MeasuredBodyData.h` in (the grid is
refitted beside it with `GenerateBodyDecayGrid.py`; at D's full swing that
moves its residues 0.09%).

## 2026-09-28 — blind verdicts: the snap confirmed, and one body at the saddle

Set 17 put the engine before the snap (A, edd820f) against D, the snap chosen
by ear at 70% of the way from Set 14's C toward its B (B, now shipping), on
steel travis picking, a picked top-string melody, finger chords up the neck, a
soft-to-hard ladder under finger and under pick, and two nylon pieces. The
listener chose B on all seven pairs and overall: D, already shipped on that
direction, is confirmed by ear.

Set 18 asked which body sounds most like wood, with resonances that bloom and
fade instead of band-pass filters ringing on, against the shipping engine (A,
D) on five steel pieces (single notes ringing out E2-E5, open chords left to
ring, travis picking, a picked melody with held notes, picked strums):
- B: one body at the saddle - steel plays g21's own bridge measurement, each
  bridge mode that is the same resonance as a radiation mode on that mode's
  pole (frequency and Q, through the same anchor, Shape and Wood maps), at a
  steel-string guitar's measured mobility level (0.274 of g21's, from the
  Fylde; cand/body-one-pole-steel-body 09f7b4e).
- C: g21 above 1 kHz rebuilt on a dense decay-Q pole grid (3e1ceae).
- D: the plate-Q median rule extended down to 150 Hz, damping the 209 Hz
  rocking peak (Q 37 to 27) and T1 (731128a).
- E: one jointly fitted pole set for g21's bridge and microphones (1813a88).
The listener chose D on the single notes and the ringing chords, B on the
travis and the picked strums, E on the picked melody, and B overall, with the
note "B and D are best". What this licenses, by ear: B ships, and D with it -
the two were designed to combine and the listener named both. The combination
itself was not heard as one letter; a confirmation pair follows its build.
Why B was built: the engine moved every radiation mode about 1.9 semitones
down (the wide steel anchor) but left the bridge where it was measured, and
the steel presets drained the strings through another guitar's bridge, so a
partial on a radiation peak never met its drain and rang on. On the flat-top
recordings partials that stand out at the onset decay 4.0-5.4 dB/s faster
than their neighbours; D-on-Fylde managed 0.3-1.4, B 2.1 (picked). Its
benchmark: every never-fitted open corpus closer (Eastman picked -1.67%,
finger -1.07%, Martin -2.34%), the bank within +-1%; its E-chord late pull is
7.4 cents against the 5.0 gate.

Implemented on cand/body-bd (merges of cand/body-one-pole-steel-body 09f7b4e
and cand/body-t1-band-plate-q 731128a onto main). B and D ship combined. Each
had been written up as a listening candidate; this note replaces both entries.
- B: `Tools/GenerateMeasuredBridge.py` reads the radiation header, the
  GenerateBodyForcePair report (g21's as-fitted Q, the population, the band)
  and the Fylde header. It writes into `MeasuredBridgeData.h`: a twin per g21
  bridge mode (18 of 47: the nearest radiation mode, inside its as-fitted
  half-power band, the bridge mode narrower than the local mode spacing), a
  plate-Q octave factor per unpaired mode, and `steelTopMobilityRatio` 0.274.
  The engine gives a twinned bridge mode its twin's engine pole
  (anchor, Shape, Wood, plate-Q rule). The steel presets, new sessions and
  RenderDemos select the Original bridge. The Fylde stays selectable, with
  no map.
- D: `--plate-q-band 150 10000` is now the default. It changes four Q
  fields: T1 17.48 -> 13.82, 208.7 Hz 37.33 -> 27.37, 229.0 Hz 17.76 ->
  12.07, and 286.8 Hz, which the Q >= 4 floor holds.
- Made consistent: the bridge generator was rerun against the merged body
  header and a body report written with the 150 Hz band. The twin test reads
  only frequencies and as-fitted Qs, which D does not change, so the twins are
  the same 18. The unpaired modes take the factor inside the report's band,
  now 150 Hz up. No unpaired g21 bridge mode lies between 150 and 300 Hz
  (82.8 Hz is below the band, 178.7 and 208.7 Hz are twins, the next is
  371 Hz), so every Q ratio, and `MeasuredBridgeData.h`, is byte-identical
  to B's. D reaches the bridge through the twins instead: the 178.7 and
  208.7 Hz bridge modes now sit on T1's and the rocking mode's damped poles.
  Nylon and the Fylde bridge are unaffected by B, and D moves only steel's
  four Qs.

What the combination measures against main (D on the Fylde; lower is closer).
- The bank, Finger on steel's own bridge: steel training -1.02%, development
  validation -0.72%, flat-top +0.05%.
- The bank, Pick: steel training +0.05%, validation -1.27%.
- The frozen test split: 6.3473 -> 6.2868 (Finger, -0.95%) and 5.6644 ->
  5.6034 (Pick, -1.08%). The body term rises (12.68 -> 12.81, 11.46 ->
  11.55) and attack, harmonics, tuning and decay all fall.
- The never-fitted corpora: Eastman picked 6.4850 -> 6.3767 (-1.67%), finger
  6.8981 -> 6.8426 (-0.80%), Martin HD28 7.2750 -> 7.0770 (-2.72%).
- GuitarSet: log error 14.88 -> 14.73 dB, spectral convergence 0.873 ->
  0.824, chroma 0.223 -> 0.226.
- Nylon is bit-identical.
- Descriptors, 200-2000 Hz, 88-note sweep, Pick/Finger:
  - Early-rate residual of onset-prominent partials: -2.21/-0.76 dB/s (main
    -1.01/-1.32; recordings -4.0 to -5.4).
  - Prominent fade: -2.13/-0.49 dB.
  - Ring gain: 3.8/4.5 dB (recordings 6.9-8.5).
  - Late flatness: 0.07/0.02 (recordings 0.08-0.29).
- CPU per 64-frame block at 48 kHz (thread time, median of 3 interleaved
  medians of 3, host load 130-300): a strum every 250 ms 58.2 -> 64.2 us
  (+5% paired), a held chord 43.4 -> 46.0 us (+8%). This is the Original
  bridge's 30 rocking sections.

The chord pull is not fixed. The five-chord sweep's late worst is 8.6 cents,
G3 in the G chord (B alone 1.0), and the E chord's B3 stays at 7.4. Neither is
the string detuned by its bridge: rendered alone, G3 reads +1.9 and B3 +0.1.
Each is a coincident partial read as the note:
- G2's 2nd partial sits on G3 (+9.0 as a G2+G3 pair).
- E2's 3rd sits on B3. E2 alone reads +6.7 cents at B3, from equal
  temperament's +2 and stiffness.
The strings couple through the bridge. D's broader 190 Hz rocking pole lowers
the bridge's |Y| at 196 Hz (0.038 -> 0.032) but changes which member of the
G2/G3 doublet survives the late window. The only levers are the measured
level and the measured damping the listener chose. No correction is derived.

A confirmation pair (main against this, Set 18's five steel pieces) is
rendered.

## 2026-09-28 — blind verdicts: snap between B and C, no pluck click, the damped plate body

Set 14 put shipping (A, 1a2c7e1) against two ways of letting the strings'
upper partials die as the recordings' do: B, half the steel bending loss the
recordings' early decay measures (wound 0.05, plain 0.003) with the pluck
refitted around it (Finger contact 0.35, finger burst 3.0, velocity
brightness 1.120, pick release share 0.83 v^1.02, edge 0.114 mm), and C, the
joint refit's own optimum (steel wound loss 0, plain 0.00078, contact 0.811,
burst 0.377, velocity brightness 1.073, share 0.008 v^0.49, edge 0.122 mm);
both give nylon a wound-string loss of 0.029 and velocity brightness 0.15.
A won no pair: B on pairs 1, 3, 4 and 8, C on 2, 6 and 7 (pair 5 unanswered),
C overall, with the note "something between B and C is best - B pick is too
intense, i would dial it to 70%". The benchmark rejected B and found C level;
the listener prefers both to shipping. What this licenses, by ear: steel moves
70% of the way from C toward B in every value that differs, and nylon takes the
two sets' shared values. It is recorded as chosen by ear.

Set 15 put the previous steel body (A), the g21 plate modes damped to the
anechoic flamencas' median Q (B, shipping since 9efc25b) and the anechoic g39
(C) side by side: B on pairs 2 and 3, C on 1 and 4, B overall, "B and C is
good, B a bit better". The damped g21 stays.

Set 16 put shipping (A) against a measured contact click per pluck with the
pluck refitted around it (B, cand/transient f379b1b) and against that with
half the steel bending loss (C): A on every picked and nylon pair, B on the
finger-plucked travis pair, C on the finger ladder; A overall, "the pick is
TOO LOUD". The click does not ship; its mechanism stays in the code at zero.

Implemented on cand/d (D = C + 0.7 (B - C) in every steel value that
differs, Set 14's shared nylon values, every contact noise and click level
at zero), in `Source/DSP/FittedPhysicalData.h` and
`Tools/OptimizePhysicalModel.py` SHIPPING, all eleven values added to BY_EAR
so no stage refits them: steel.apertureScale 0.4883279315 (C 0.811093105, B
0.35), steel.transientScale 2.2130696796 (C 0.376898932, B 3.0),
steel.velocityBrightnessDepth 1.10625 (C 1.0734375, B 1.1203125),
pickReleaseVelocityShare 0.58203125 and pickReleaseVelocityExponent
0.85859375 (C 0.0078125 v^0.4921875, B 0.828125 v^1.015625),
pickEdgeRadiusMetres 0.1162109375 mm (C 0.1216796875, B 0.1138671875),
steelWoundBendingLoss 0.035 (C 0, B 0.05), steelPlainBendingLoss 0.002334375
(C 0.00078125, B 0.003); nylon.velocityBrightnessDepth 0.15,
nylonWoundBendingLoss 0.029296875, nylonPlainBendingLoss 0. The Fylde
bridge's bank benchmark, paired with shipping: steel training +4.60%
(Finger) and +5.75% (Pick), development validation +3.87% and +3.13%,
flat-top +2.10%, the frozen test split 6.1015 -> 6.3473 and 5.4031 ->
5.6644; nylon training 7.4698 -> 7.0313, validation 6.3790 -> 6.0418.
Floor-matched (`Tools/AuditRecordingFloor.py`, steel rows), Finger training,
validation and test -0.31%, -0.63%, -1.10%, Pick +1.77%, +0.10%, +1.66%.
The benchmark does not choose D; the listener did.

(Corrected 2026-09-29, audit F33: the six contact noise and click levels were
left out of BY_EAR here, so the transient-* and noise-* stages could still
refit them. They are frozen now, with the noise's velocity law and corners
counted as inert; those stages, which then had nothing of their own to
search, were removed. `Tests/OptimizerFreezeTests.py` checks it.)

## 2026-09-28 — snap then mellow: the strings' bending loss against a pluck that cannot yet supply the attack

What was measured. The bending loss of 84dcdc1 (Valette; Woodhouse, Acta
Acustica 90 (2004) 928-944: 1/Q_n = eta B n^2 / (1 + B n^2)) brings the
upper partials' 20-300 ms decay to the recordings' at steel wound 0.10,
plain 0.006, but every reference but the Eastman finger rows rejects it at
the shipping pluck, because the engine's attack lacks what the slow partials
were standing in for. Where, in the scorer's own attack array (model minus
recording, dB, mean-normalised; Pick, archtop training, loud layer): 0-12 ms
at 1-2.3, 2.3-5.2 and 5.2-12 kHz -9.4, -6.6, -14.9, and 40-100 ms -2.0,
+3.5, -2.1; with the loss the late windows fall to where the attack already
was (5.2-12 kHz -14.1, -18.5, -18.2). The attack term is 60% the multiscale
log magnitude over 900 ms and 40% these bands (latency 0.4%). Three sources
were read off the renders. (1) Between the partials: on the loud layer's mid
and high notes the recordings' 2.3-12 kHz energy between harmonics stands
10-25 dB over the engine's in the first 15 ms, then falls at 100-200 dB/s -
a pick transient and a tail - and on the Eastman E1D's picked E3 it exceeds
the partials' own; the Eastman's wound E2 starts 13-21 dB brighter than the
engine at 1-5 kHz. (2) The first period: a Finger A2's saddle force holds
-13 dB for (1 - p)T = 6.3 ms before its big pulse; without the held string's
static load (2026-09-10) the first corner arrives as a/L of the real step,
so the loud onset is a period late (the archtop's onsets 0.1-8.7 ms behind
the recordings'). (3) The recordings' hiss: the soft archtop layer's 5-12
kHz is its noise floor from the first frame (flat to 3.8 s, 6-31 dB under
the attack); at 0.6-0.9 s the half-loss candidate below sits a median 12
(soft) and 16 dB (loud) under the recordings' 5-12 kHz, down to 48, where
shipping sits 3-5 dB over. Adding each recording's own floor (its last 0.4
s, or its lead-in, above 1.5 kHz) to both engines before scoring
(`Tools/AuditRecordingFloor.py`, a diagnostic, not the benchmark) takes the
loss alone at the shipping pluck from +1.09 to +0.49 on the picked archtop
training rows (5.5639 -> 6.6560 plainly, 5.4793 -> 5.9728 floor-matched),
and the anechoic UIowa nylon rows read the nylon loss +1.3% plainly and
-1.6% floor-matched. And the finger-plucked flat-top disagrees with the
picked archtop about the attack: against the 55 Eastman finger rows the
plain strings are 13-18 dB too bright at 5-12 kHz and the wound 7-14 dB too
dark at 1-5 kHz, the opposite of the authored contact law's extra width on
the three wound strings.

What was built. The loss factors and the plectrum edge join the optimizer's
vector (37 values; 8d49671), with stages that fit the loss with the pluck
(snap-steel, snap-nylon) or the pluck at a held loss (snap-steel-pluck), a
--joint-picking finger,pick objective (the mean of the two protocols'
training scores, one steel loss for both), --bridge-model fylde, --set, and
a training-only render scope.

Calibration (Fylde bridge, training rows, compass search to its step floor).
The joint steel fit from shipping, 377 evaluations: wound loss 0, plain
0.00078, contact 0.643 -> 0.811, finger burst 0.494 -> 0.377, velocity
brightness 1.186 -> 1.073, edge 0.150 -> 0.122 mm, release share 0.008;
objective 5.9145 -> 5.9006. Started at the measured loss it took both losses
back to zero in its first polls. Held at the loss and every pluck value
refitted: at 0.05/0.003, 6.684 -> 6.188 (290 evaluations) with the contact
on its 0.35 floor, the finger burst on its 3.0 ceiling, share 0.83 at
v^1.02, edge 0.114 mm; at 0.10/0.006, 6.892 -> 6.352 (500), contact 0.35,
burst 2.74, share 1.63 at v^1.70, pick burst 0.75, edge 0.091 mm; under Pick
alone at 0.10/0.006 the steel rows go 6.656 -> 5.982 with the share on its
2.0 ceiling (shipping 5.564). Nylon, 91 evaluations: wound loss 0.029 (the
recordings' decay reads 0.03), plain 0, velocity brightness 0.113 -> 0.150;
nylon training 7.4698 -> 7.0313.

What it did, paired with shipping (the plain benchmark). The joint optimum
(C below): bank training -2.30% Finger, -2.52% Pick (steel -0.13, -0.35%;
nylon -5.87%), validation -2.34%, -2.33% (steel -0.38, -0.13%; nylon
-5.29%), flat-top -1.68%, Eastman picked -0.17%, finger -2.26%, Martin HD28
-0.96%, UIowa +1.29%, GuitarSet 12.98 -> 13.05 dB (convergence 0.8784 ->
0.8784, chroma 0.2240 -> 0.2236), the frozen test split 6.1134 -> 6.1150
(Finger) and 5.4272 -> 5.4276 (Pick). The half-loss snap (B): steel training
+3.78% Finger, +5.56% Pick, validation +2.50%, +1.90%, flat-top +4.62%,
Eastman picked +3.42%, finger -5.19%, Martin +1.02%, GuitarSet 14.95 dB,
test 6.2842 (+2.79%) and 5.6489 (+4.08%); its 0-12 ms loud-layer residual at
5.2-12 kHz goes -14.9 -> -3.7 dB and the late-minus-early excess above 2.26
kHz +10.5 -> +4.9, while the flat-top's attack goes brighter still (+5.7 ->
+14.4). Floor-matched, the same pair: Finger training -1.3%, validation
-2.3%, test -1.8%, Pick training +1.7%, validation -2.3%, test +0.6%,
Eastman finger -7.4%, picked +0.4%. The measured loss with its refitted
pluck is worse than the half on every reference but the Eastman finger rows
(training +6.8, +7.7%; Eastman picked +12.1%; GuitarSet 15.54 dB). CPU: B
costs 4% more per steel block (median 86.5 -> 90.0 us per 64 frames at 48
kHz), nylon 1.5%.

What was decided. Nothing ships: the snap candidates lose on the plain
benchmark and the joint optimum is level on the frozen test split and split
on nylon (validation against UIowa). The loss factors stay at zero and the
pluck as it was. Set `2026-09-28-snap` puts A (shipping) against B (the
half-loss snap with its pluck and nylon's loss) and C (the joint optimum),
with its verdicts in the entry above; B and C are the same nylon. What would
settle it by measurement: a noise-free (or floor-documented) finger-plucked
steel corpus, and an attack model that supplies the recordings' transient - the static-load step
and the pick's own - rather than a contact law pushed to its bounds.

## 2026-09-27 — blind verdicts: steel keeps g21, and the plectrum slip is heard as right

Set 11 put the shipping steel body of 599a34c, g21 (a flamenca measured in a
music room), as A against the anechoic g39 with its own bridge and string
height as B (candidate/anechoic-body, 922c5b7), on steel travis picking, a bass
run into a chord, chords up the neck and a high melody, level-matched on
whole-excerpt RMS with B trimmed by -3.09, -2.86, +0.32 and -0.40 dB. The
listener chose A on pairs 1, 2 and 4 and B on pair 3, with no overall verdict
given; three pairs of four is A. g39 does not ship and the branch is
dropped; steel keeps g21, since damped to the anechoic flamencas' plate-mode Q
(the entry below), which Set 15 puts against g39 again.

Set 13 put the plectrum of 91f566f, which let go of the string at an instant,
as A against the adopted slip release as B (the entry "a plectrum lets go as
the string slides round its edge"), on a soft-to-hard ladder and three picked
steel performances. The listener chose B on all four pairs and overall. The
slip was adopted on the measurement; the ear agrees.

## 2026-09-27 — g21's plate modes damped to the anechoic flamencas'

What was measured. Fitted by the same generator and gates, each at its own
converged window, the five anechoic flamenca blancas that pass (g37, g38,
g39, g42, g43; g41 fails) have lower plate-mode Q than g21 in every band
above T1: median 30 against 37.8 at 300-600 Hz, 38.9 against 47.8 at
600-1200, about 39 against 44.9 at 1.2-2.4 kHz, 49 against 55.1 at
2.4-5 kHz, 54 against 60.0 at 5-10 kHz. The room does not explain the mid
band (2026-09-27), so the excess is g21's own trait, not what a steel
guitar's body is known to have.

What was built. `Tools/GenerateBodyForcePair.py --plate-q median` scales
each g21 mode from 300 Hz to 10 kHz by the population's median Q over g21's
own over the octave round it, never raising one; frequencies and residues
are kept, so a mode rings for less time from the same start. The air mode,
T1 and the 287 Hz broad mode are not touched, so the by-ear air-mode x4 and
the shape anchors read the same modes. 655 Hz Q 60.6 -> 46.6, 765 Hz 69.3
-> 53.1; the rocking path's strongest peak 9.6 -> 8.5 dB over its third
octave (the population's 8.3-8.7). Without the option the committed header
is reproduced byte for byte.

What the corpus says. Fylde training 6.4324 -> 6.4032, development
validation 5.9962 -> 6.0192, flat-top 7.1814 -> 7.1217; Pick steel 5.5639
-> 5.5164 and 5.4839 -> 5.5110; the frozen test split 6.1134 -> 6.1015
(Finger) and 5.4272 -> 5.4031 (Pick). Eastman picked 6.5254 -> 6.4535,
finger 7.4777 -> 7.3917; Martin HD28 7.3638 -> 7.3222; GuitarSet log error
12.9824 -> 12.9364. Nylon is bit-identical. Restricted to 300-1500 Hz the
same rule moves every reference by under 0.8% (Pick -0.2%, Finger
validation +0.5%); a ceiling at the population's upper quartile moves them
by under 0.2%. The late strongest partial over its neighbours on six
Eastman notes, Pick/Finger: recordings 18.6/19.6, shipping 18.7/23.9, this
17.6/23.5, g39 12.8/17.1; Finger's excess is H2 of single notes at 465,
660 and 988 Hz, set by residue levels, not by the modes' Q.

What was decided. It ships on the measurement: every reference no fit has
touched moves closer or holds, including the frozen test split under both
tools, and development validation, 0.5-0.6% further, is the one that does
not. A blind set (Set 15 in the listening room) puts the previous shipping
engine (A) against this one (B) and g39 (C) on four steel performances,
key unread, so the listener can overrule it by ear.

## 2026-09-27 — blind verdicts: Stereo Width stays at 0.62, and live chords get a switch

Set 12 put the shipping Stereo Width, 0.62 (each channel carries 19% of the
other microphone), as A against 1.0 as B, where each channel is its own
measured microphone alone. The pieces were steel travis picking, steel chords
up the neck, a nylon bass arpeggio and a high nylon melody, level-matched on
whole-excerpt RMS with B trimmed by -0.33 to -1.32 dB. The listener chose A
overall, with the note "it is close": pair 1 A, pair 2 no difference, pair 3 B,
pair 4 unanswered. The default stays at 0.62, chosen by ear. Width stays a control.

The same session answered the product question left open by the live-chord
known gap. Of three options (leave as is, always gather, or an opt-in switch),
the listener chose the switch, off by default. The listener also asked for
the allocator to think like a hand: "imagine a player's hand on the frets that
are currently playing or were playing previously - try to fit a fret that a
finger would reach. then, prefer empty strings, then prefer lower frets." The
switch and that allocation rule are built together. The rule is a direction
set by the listener, not a measurement.

Implementation note (the hand, 2026-09-27). Each string remembers the last
fretted note it sounded; held notes (key or pedal) weigh 1, released ones
exp(-age / 1 s) until 2 s, then nothing. The hand is an index finger at fret
p covering p..p+3; a held fret one outside that is a stretch at half a fret's
cost, a remembered finger outside it costs its weight per fret the hand moves,
and held frets more than four apart are an impossible shape. The four- and
five-fret spans are Heijink and Meulenbroek's small and large finger spans
(J. Motor Behavior 34(4), 339-351, 2002: the large rated harder; their six
professionals moved the hand in 2 of 31 self-chosen fingerings, by one fret),
which is also why stretching is cheaper than moving; the half, the 1 s and
the 2 s are ordering and convention (2 s is the plug-in's strum-restart rest),
not fits. A note takes, in order: the string still ringing it; no string whose
key is down if another serves; the lowest cost; an open string; the lower
fret; a silent string over a ringing one. With no remembered finger at all the
allocator is the handless one bit for bit, so every single-note benchmark
render is unchanged (fylde and pick, all 79 model renders byte-identical to
realism-2). Chords on one sample are placed as one shape by an exhaustive
search (at most 6! assignments), and the plug-in calls it for every group it
flushes, gathered or not, so a gathered roll is the same chord as the
one-sample one by construction. Without the switch a chord still forming
(onsets within 30 ms, Goebl's window) is refretted when its next note would
steal or not fit, moving as few notes as possible; a moved note is plucked
again. String-per-channel and MPE member notes keep their strings and the
handless allocator. Measured cost: 0.06 us for a single note-on's choice with
five strings held, 1-3 us for a six-note plan, about 45 us for the rolled
triad's refret, almost all of it the two replucks; no allocation.

## 2026-09-27 — a plectrum lets go as the string slides round its edge

What was measured. On the picked archtop's same-root pairs, the recordings'
loud-over-soft partial levels (relative to H1, 5-80 ms) rise 5 dB below
500 Hz, 15 dB at 0.5-1 kHz and 16-19 dB from 1 to 12 kHz between MIDI 16
and 112; the shipping Pick's rise 0-2 dB everywhere. A rise that climbs
from a few hundred hertz and then levels off is what a first-order low-pass
whose corner moves in proportion to the stroke would leave, and a fixed
contact width cannot: at the Pick's width its Gaussian touches nothing below
about the 50th harmonic.

What was built. The string leaves a plectrum by sliding round the tip's
rounded edge, and while it does the held force falls to nothing. The pluck
point answers a force change dF with a velocity dF/(2Z); linearising the
edge's hold as F0 (1 - y/r), the string's own motion carries it off and
the force unloads as e^(t/tau), tau = 2 Z r / F0 = r / u, with
u = (c/2) y0 (1/a + 1/(L - a)) the speed an instantly released pluck point
starts with. Each partial is the instant release's times 1/(1 - j omega
tau): a first-order low-pass in absolute frequency, no zeros, corner rising
with the force the tip held (engine: plectrumSlipPole, applied to the
written loop as a periodic anticausal one-pole, Pick only). The bridge
sample is re-zeroed after it: smoothing the corner across the loop's seam
and leaving it raised met the loop's empty filter states as a broadband
click, which first read as H10/H11 rising 15 dB on a soft high note. The
release-velocity hump is added after the slip and its share is of the
slipped displacement's energy.

How it differs from what was rejected. The 2026-09-04 declared plectrum
spread a boxcar over c r / v_pick with v_pick the strum map; its zeros
inverted partials once c t exceeded the sounding length, and it darkened
both layers alike. Here the speed is the string's own, from the force law
the engine already releases at, so the slip shortens as the stroke hardens,
and the kernel has no zero. Adding the strum map's 0.51-2.46 m/s to u read
worse on both splits (training 5.975 -> 6.001, validation 5.580 -> 5.618 at
the best radius of each), so r is fitted without it and absorbs it.

Calibration. The edge radius was swept on the picked archtop training rows
under Pick with the pick-release stage refitted at each of 0.10, 0.15 and
0.20 mm (42 evaluations each to the step floor). Every refit sends the
release-velocity share and the pick burst to their zero bounds; the stage's
steel objective reads 5.3985, 5.3664 and 5.3842, so 0.15 mm. A radius is
below the 0.2-0.75 mm edge a 0.4-1.5 mm pick has, as it absorbs the pick's
own unmeasured speed and is read against a displacement scale known to
within a factor.

What it did (paired, Pick, picked archtop steel rows): training 5.9391 ->
5.5639 (-6.3%), development validation 5.5588 -> 5.4839 (-1.3%), the frozen
188-row test split 5.6678 -> 5.4272 (-4.2%), every term of the test split
better or level; the pick refit alone at zero radius reads training 5.9164,
validation 5.4930, test 5.6161, so the slip carries most of the training and
test gain and a little of validation's. The Eastman E1D's 49 picked rows,
never fitted, 6.6596 -> 6.5254 (-2.0%; harmonics +3.5%, body -8.4%). Finger
and Thumb are bit-identical: the Fylde and Original Finger benchmarks, the
frozen split under Finger, Eastman finger, the Martin HD28, the UIowa nylon
rows and GuitarSet do not move. Soft-to-loud H5-H12 over H1-H4 balance rise
(v16 -> v112): recordings +8.43 dB, shipping +0.65, this +4.07; 0-12 ms
centroid rise +1944 / +183 / +554 cents; validation (v48 -> v80) balance
+4.47 / +0.33 / +0.87 dB. Signed early-window residuals, model minus
recording, H1: v16 -2.7 -> +1.7, v48 +6.0 -> +8.1, v80 +10.1 -> +11.1,
v112 +8.4 -> +9.2; H11/H12 at v16 +5.6/+6.1 -> +1.7/+2.9. The soft layer is
corrected and every louder layer, already too dark, gets slightly darker:
what is left at the loud end is not the release's (the string's own
nonlinearity, 2026-09-04, and the high-frequency loss).

What was decided. Built on the benchmark; it changes every picked note's
colour, so it goes to a blind pair (listening/2026-09-27-dyntimbre, A the
shipping Pick, B this) and ships or not on that verdict.

## 2026-09-27 — the narrow ringing is g21's body, not its room

What was measured. Mores' guitar list puts g14-g19 and g21-g26 in the same
Freiburg music room, so the room can be measured apart from g21.
`Tools/RemoveRoomTail.py` takes, per third-octave band, the room's decay
from the eleven other guitars' 200-500 ms energy (T60 0.74-1.18 s from
400 Hz to 8 kHz) and its coupling to the direct sound as their late energy
less that of the nine anechoic guitars (g34-g43), in a Sabine energy
balance delayed by the 6 m first-reflection loop. The room's excess is
significant (one-sided Mann-Whitney, 5%) at 63-79 Hz and from 157 Hz to
8 kHz, not at 100 or 125 Hz, where the air mode's own ringing fills the
late window in both. Held out, g21's own coupling agrees with it within
2.5 dB from 315 Hz to 8 kHz; at 198 and 250 Hz g21 carries 10 and 5 dB more
late energy than the room explains, its own modes. With the room subtracted
and each band gated where the room carries half its remaining energy,
g21's 1.6-4 kHz levels at 100 ms go from 17-29 dB over the anechoic
flamencas' median to within 5 dB of it, and by 200 ms every band from
315 Hz up is at or under it. From 400 to 800 Hz, at 100 ms, g21 stays 2-6 dB
over them and the removal moves it by under 1 dB: that excess is the body.
Room-free, g21 still converges at 250 ms (worst Q change 4.3% to 500 ms),
and its 655 Hz mode reads Q 59 already at 125 ms, where the room is more
than 10 dB under the body; the Q under 40 at 62.5 ms was that window's own
bandwidth. The regenerated bank (126 modes, was 132) moves the air mode's
Q 19.3 -> 16.6, the 655 Hz mode's 61 -> 58 and the 1.2-2.4 kHz median 44.9
-> 37.1. The rocking path's strongest peaks stand 9.4 dB (655 Hz, was 9.6)
and 7.8 dB (209 Hz, unchanged) over their third octave; the strongest of
four anechoic flamencas' stand 8.3-8.7 dB. g21's 600-1200 Hz median Q is
47.8, against 31.6-43.9 for g37, g39, g42 and g43.

What the corpus says. Fylde training 6.432400 -> 6.535177, development
validation 5.996174 -> 6.017741, flat-top 7.181437 -> 7.216254; Pick
6.219866 -> 6.329458 and 5.633686 -> 5.626541; the frozen test split
6.113401 -> 6.214427. Eastman picked 6.6596 -> 6.7219, finger 7.4777 ->
7.5292, Martin HD28 7.3638 -> 7.4864. GuitarSet log error 12.9824 ->
12.9511, convergence 0.8784 -> 0.8771, chroma 0.2240 -> 0.2235. The rows
were themselves recorded in rooms, and the engine adds none.

What is open. Not shipped: the room-free bank reads worse on every split
but development validation under Pick, and it does not remove the
listener's narrow resonance, which is g21's own. Set 12,
`2026-09-27-roomfree`, puts it against the shipping body on four steel
performances, key unread. The generator's `--room-free` option reproduces
it; without it the committed header is reproduced byte for byte.

## 2026-09-25 — the narrow ringing is the room in g21's 250 ms window

What was heard. Of the Set 9 renders the listener said "both are quite harsh
in resonance". Asked what that meant: "too narrow band resonating, sounding
unpleasant, like a highly resonant BP filter".

What was measured. The complaint came with the first sets rendered on g21
refitted from 250 ms (592f126), and g21 is the one guitar here measured in a
room: a school music room, first reflection after 17.6 ms. The generator's own
docstring warns that a longer window fits the room. The 250 ms convergence
rule adopted that day is the anechoic records' rule. Against six flamenca
blancas of the same archive measured in the anechoic laboratory, g21's band
decays after 100 ms sit 6-15 dB higher from 150 Hz to 2.2 kHz. So does g18,
the same DeVoe model in the same room. In the fitted bank the rocking path,
which carries about 70% of a steel pluck, peaks at 190 and 587 Hz, 7.8 and
9.6 dB over the surrounding third-octave. Its 150-300 Hz band is only
14.9 dB down after 100 ms. The 587 Hz peak is the measured 655 Hz mode,
whose Q went from under 40 to 61 with the long window.

What is open. The five anechoic flamencas that pass the generator's gates at
their converged windows were benchmarked as steel's body. Only g39, a 1971
German Perez Barranco, holds the flat-top rows (7.181437 -> 7.181589). The
other four read 7.77-8.83, and g41 fails the gates. On the archtop rows g39
splits: steel training 6.2651 -> 6.1268, steel development validation
6.1799 -> 6.3660. Its peaks stand 6.7-7.7 dB over their surroundings, and
the rocking path's 150-300 Hz band is 27.4 dB down after 100 ms. The same
air-mode rule gives the same x4 (a picked E2 0.1 dB from the recording).
Set 11, `2026-09-25-anechoic-body`, puts it against the shipping body on four
steel performances, key unread.

## 2026-09-25 — three blind verdicts: the upper-bout pair, a finger at the soundhole's edge, the air mode at the bridge microphone

What was heard. Sets 8, 9 and 10 (`2026-09-24-mic-pair`,
`2026-09-24-steel-pluck-position`, `2026-09-24-air-mode`) were answered B on
every pair, ten of ten. The listener's notes: the upper-bout pair "is
brighter and has more clarity, could have even more"; of the two pluck
distances, "both are quite harsh in resonance".

What was decided, by ear. Stereo mic pairs the treble-bridge microphone
(left) with the upper-bout one (right); the bass-bridge microphone is not
heard, and Mono mic keeps the upper-bout one alone. steel.pluckDistanceScale
is 1.8: a Finger meets a steel string 149 mm from the bridge at the default
Pluck Position (the Set 9 key said 133 mm, an arithmetic slip; the renders
were at 1.8), at the same fitted displacement. Pick keeps its authored 0.40
of the Finger's distance, 60 mm, and Thumb its 1.95. lowBodyModeGain is 4,
and now applies to steel's g21 bank only.

What was measured to apply them together. Set 10 was heard through the
bridge pair, whose air mode is the one under-heard (82 Hz 15 dB under 330 Hz
at the bridge microphones, 2 dB over at the upper-bout one). Applied to
both channels of the new pair, x4 overshoots the Eastman picked take's E2
balance by 10 dB. Applied to the bridge microphone alone, x4 puts a picked
E2 within 1.1 dB of it and equally in both channels, left +4.5 and right
+4.1 dB of 2nd-3rd harmonic over fundamental. So the gain reaches the
treble-bridge microphone only. Each channel is then what was heard: the
right is Set 8's upper-bout microphone as measured, the left Set 10's bridge
microphone with its air mode raised. A#2's fundamental, between A0 and T1,
stays 6-7 dB short. Keeping the onset pitch cue by rescaling the
displacement with the pluck distance reads worse on every split (Fylde
training 6.428853 -> 6.447171).

What the corpus says, and what was refitted. Fylde training 5.877624 ->
6.432400, development validation 5.806595 -> 5.996174, flat-top 7.328740 ->
7.181437; Original 5.928457 -> 6.329200, 5.989914 -> 5.994260, 7.492669 ->
7.425652. By material, the picked archtop rows under Finger read 0.5-12.6%
further, the classical rows +4.3% on training and -0.6% on validation. The
plectrum's three values are read by Pick alone and were fitted at a place it
has left, so the pick-release stage was rerun from the shipping vector with
everything else held (67 evaluations): share 0.0625 v^0.47 -> 0.0117 v^0.45,
transient 0 -> 0.031, Pick training 6.133475 -> 6.103277, development
validation 5.742850 -> 5.702917. Against the build before the verdicts,
Pick reads 6.231943 -> 6.103277 and 5.892132 -> 5.702917.

A bug the new pair exposed. With the upper-bout microphone in the stereo
pair, nylon's sustain at 384 kHz read 1.39 times its 48 kHz level. The body
and the string force were the same at both rates, but the heave's
fundamental had turned 93 degrees against the rocking moment. The bridge's
modal sections are direct-form biquads whose float coefficients hold the
lowest modes' pole angles to about 5% at 384 kHz, and the error was already
1-2 dB at 96 and 192 kHz. They now run in double precision, and every rate
agrees to 0.1 degree and 0.5%.

Tests re-pinned, each because the verdicts moved the physics under it:
- The Kirchhoff-Carrier onset cue is 4.1 cents, not 7.8. At a fixed
  displacement the mean-square slope goes as 1/(a (L - a)).
- The bridge-switch click gate reads the band above 200 Hz. It grows 1.83
  times there, where the broadband peak now carries the low modes' swell.
- The stepped bend's frame rise may reach 1.16 times the slide's. It is 1.15
  at 44.1 kHz through the upper-bout microphone and 0.85 on the piezo, so
  the port does not step.
- The bend's moment is read from 10 ms frames. The slide's envelope has two
  crests 50 ms apart equal to 0.0001.
- Finger and Thumb are held to half the attack-difference margin where both
  pass the 0.46 limit of a 12th-fret string.
- The longitudinal and plectrum-dynamics mechanism tests are read at the
  74 mm they were built on.
- The arrival probe advances to the voice's own direct arrival.

Open. The listener heard both pluck distances as harsh in their resonance
and asked for more clarity still. Neither has a measured candidate yet.

Not shipped. The nylon-string stage was rerun from the shipping vector
around the new pair (104 evaluations, the by-ear T60 held). Nylon training
went 7.4698 -> 7.4550, but development validation went 5.994260 -> 6.022333:
a transient at 0.094, a pluck 2% nearer the bridge and no velocity
brightening. The rows do not agree on that, so nylon keeps its fitted
values.

## 2026-09-25 — the Rau-measured models leave the published repository

What was decided, and by whom. Before the first push of this work to the
public repository, the owner chose to publish it without the coefficients
fitted from Mark Rau's guitar measurements, whose raw ZIP carries no
explicit redistribution license. That is a licensing decision, not a
listening or measurement one. The unpushed commits were rewritten so that
`Source/DSP/RauQualifiedGuitarData.h` in them is a stub with no modes and
`Docs/rau-guitar-candidate-report.json` never appears; the Washburn 1897,
Santa Cruz OM 2022 and Martin D18V 2007 are retired from the engine, the
plugin and the offline tools. Retired values sanitise to Original, and a
saved state that chose one reloads as Original instead of clamping onto the
nylon Bellido. The generator stays for local comparison, with its output
ignored by git. Commits before this one select those three models with an
empty bank and are not meant to be played.

(Added 2026-09-29, audit F25.) Guitar Model kept its ID and version
(`guitarModel`, 7) when its choices went from five to two. The
setStateInformation migration covers saved XML state, but not host automation
or a host's normalised snapshot: a five-choice build's Bellido (0.25) would
read as Original and its Santa Cruz and Martin (0.75, 1.0) as Bellido. That is
accepted rather than migrated, because no pushed or CI-packaged build ever
had the five-choice layout, only local builds from 2026-09-08 to 2026-09-25,
while every packaged build stores Bellido as normalised 1.0. Going back to
five choices or bumping the ID would break those. The choice list stays
exactly {Original, Bellido 1978}, and `PluginProcessorTests` pins it and the
normalised 0 and 1.

## 2026-09-24 — steel's missing low end is the air mode at the bridge microphones

What was measured. On the eight Eastman E1D flat-top rows the model's H1
still stands 10.7 dB (80-250 ms) and 8.6 dB (400-900 ms) under the
recordings against its own upper partials, and the body bands under 180 Hz
11-46 dB under. Those rows are the source's finger-plucked take, whose
spectral centroid on the six notes up to B4 is 2.0-4.6 times lower than
the picked take of the same guitar through the same coincident pair (113
against 517 Hz at E2, 891 against 1818 at B4), so part of their darkness
is the player's flesh. The picked take separates the body from the finger:
against it the model's Pick has no consistent tilt above 300 Hz (octave
bands differ by up to 12 dB either way), but its E2 and A#2 fundamentals
stand 12.7 and 11.2 dB weaker against their 2nd and 3rd harmonics. That
is g21 at the bridge microphone
pair: the measured bank radiates 82 Hz 15-16 dB under 330 Hz there, while
its upper-bout microphone hears it 2 dB over. The upper-bout microphone
alone does not close the gap on the benchmark (flat-top 7.328740 ->
8.372812, H1 still 11 dB under), because it is brighter everywhere above
2 kHz.

What is open. Raising the air-mode radiation (lowBodyModeGain, the modes
between 85 and 145 Hz) improves the flat-top rows monotonically (x2
7.196557, x4 7.033710, x8 6.841363) and costs training and development
validation about 1% at x4 (5.877624 -> 5.947365, 5.806595 -> 5.860527),
nylon included, so the benchmark does not settle it. Set 10,
`2026-09-24-air-mode`, puts x4 (+12 dB, the picked take's balance) against
the shipping engine on three steel performances, key unread. A B verdict
would be applied to steel only.

## 2026-09-24 — nylon is plucked at the soundhole's edge

What was measured. Following the listener's "lacks substance", the model's
partial balance was read against the recordings note by note: at
fundamentals of 110-310 Hz the classical rows' H1 stands 5-17 dB over H2
where the model's stood 2-15 dB under it, from the first 10 ms on, and the
recordings' open G and B carry almost no third harmonic (41-47 dB down), the
comb of a pluck about a third of the way along the string. The nylon pluck
distance scale was bounded at 1.3 of its reference, about 107 mm from the
bridge, so no fit could reach it. A grid past the bound (scale 1.6, 2.0,
2.5) improved nylon development validation at every step (6.911 -> 6.700,
6.630, 6.366) and training at 2.0 (7.554 -> 7.315).

What was decided. The bound is 3.0 for both materials' pluck distance
(engine, renderer, calibration files, optimizer), and the nylon-string stage
was refitted from 2.0 (from the shipped 1.127 it stalls in the near basin,
111 evaluations to 7.488): pluck distance 2.14375 (178 mm at the default
Pluck Position), aperture 2.391, frequency loss 1.652, velocity-brightness
depth 0.1125; the T60 scale is by ear and was held. Nylon training 7.5542 ->
7.1644, development validation 6.9108 -> 6.4177; the H1 balance moves from
3.5-4.2 dB under the recordings to 1.6-2.6 over. Shipped on the measurement;
steel is untouched. Steel's own pluck distance is a listening question: the
finger-played flat-top rows prefer 149 mm to the 74 mm the picked archtop
set, by 3.0%, and the archtop rows prefer 74 by 6-7%.

## 2026-09-24 — steel's body resolved over 250 ms: the low-mode question closed by a measurement

What was heard. Comparing the reference recordings with the engine's
renderings of the same notes (the listening room's labelled rows), the user
said the engine "lacks substance - body, the massive wooden resonance,
low-mids, resonating with the string".

What was measured. The 2026-09-01 entry found that g21's bank, fitted from
the first 3000 samples (62.5 ms) of its impact responses, had its low modes'
Q set by the window's own 16 Hz bandwidth, and left the choice to a
listening set that was never answered; the body was since replaced by the
force/moment pair bank, which kept the same 3000-sample window for g21 (g34
already used 12000). The archive (Zenodo 4604577, MD5 733cb10b...) was
fetched, Tools/GenerateBodyForcePair.py reproduced the shipped header byte for
byte, and g21 was regenerated at the 12000 samples that are the shortest
window at which every mode below 700 Hz is within 10% of its 1 s Q. The bank
passes the generator's gates at 132 modes (127 before): air mode 90.8 Hz Q 19
(95.5 Hz Q 6.1, plus a 119 Hz Q 9 window artefact, before), 178.5 Hz Q 17.5
(10.5), 208.7 Hz Q 37 (14.5), 229 Hz Q 18 (13), 410 Hz Q 38 (27). A steel
note's share of energy below 120 Hz rises 9 dB in the sustain demo.

What was decided. Shipped on the measurement: every split improves (Fylde
training 6.182335 -> 6.000217, validation 6.097915 -> 5.991366, flat-top
7.556267 -> 7.328740; Original 6.131424 -> 6.051050, 6.217292 -> 6.174686,
7.622994 -> 7.492669; Pick 6.372432 -> 6.354535, 6.135961 -> 6.076904), with
the body, attack and training decay terms better, and nylon, already at 250
ms, byte-identical. The generator's default window for g21 becomes 12000
samples. The wide Dreadnought transform chosen by ear now lands the anchor's
A0/T1 at 84.7/158.6 Hz, lower than the 89/163 it was heard at, because the
resolved measurement's own air mode is 90.8 Hz rather than the window's 95.5;
the transform itself is unchanged. The regressions that encode the bank were
re-evaluated independently (anchor and shape frequencies), and the bend test
compares loudest moments only where the slide's crossing is a peak at all.

## 2026-09-24 — blind verdict: a pluck is released at the force the hand holds

What was being decided. Whether the velocity law sets a pluck's displacement
(A, 3c86ed1) or the force it is released at (B). A point force F at distance
a from the bridge deflects a string of tension T and speaking length L by
F a (L - a) / (T L), so under B the same stroke displaces a stopped string by
(L - a)/L against the open string's (L0 - a)/L0 at the same hand position -
up to 2.7 dB less at the 17th fret - and its Kirchhoff-Carrier glide shrinks
with it; the contact noise stays on the force. Under A a fretted note grew
louder up the neck (nylon +9.2 dB at the 17th fret against the open G) and
glided further than the recordings' (the soft steel C6 rows 4-6 cents). Three
pairs through AcustraPerformanceRenderer, whole-excerpt RMS-matched (trims
+0.89 to +1.43 dB): a steel scale up the G string to the 17th fret and back,
steel triads moving up the neck, the nylon scale. Chosen: B, B, B.

What it licensed. The force-limited release ships, by ear and on physics
the benchmark cannot see, since it normalises each note's level: training
+0.07%, development validation -0.07%, flat-top -0.24%, with the
pitch-trajectory term better on every split (Fylde training 0.688 -> 0.516,
flat-top 0.969 -> 0.680). The hammer-on convention follows the same law, so
the implied top finger speeds fall to 15.4 m/s on steel and 34.1 on nylon.

## 2026-09-24 — blind verdicts: high notes keep their pitch, nylon rings longer, steel's Dreadnought is the wide one

What was being decided. Three more blind A/B sets, each a question the
measurements split on, B level-matched to A (whole-excerpt RMS for sets 4 and
6, the first half second for set 5, so that only the ring differed). A was
8730d8a in each.

- Set 4, the polarisation end correction. A Woodhouse's 0.8 mm on the
  parallel loop at every fret; B zero. Rendered through
  AcustraPerformanceRenderer with a calibration file: a steel melody on the
  top string at frets 12-20, steel chords held at frets 12 and 17, a nylon
  melody at frets 12-19. In A the high partials drift from about +7 cents
  early to -4 late as the parallel member takes over; in B they stay within
  3. Chosen: B, B, B.
- Set 5, nylon's sustain. A the fitted fundamental T60 scale 1.038; B 1.4.
  Open E2, A2 and D3 left to ring: no preference. Arpeggios over a held open
  bass: B.
- Set 6, steel's Dreadnought anchor, the question the merge left to the ear.
  A the fitted transform (air 101 Hz, modes x0.972, bass x1.08, volume x0.97,
  asymmetry 0.009); B the local line's wider box (98 Hz, x0.900, x1.28,
  x0.93, 0.018), steel only. Steel held notes, the string-age phrase, Drop D
  and DADGAD chords, strummed chords. Chosen: B, B, B, B.

What each choice licensed. Set 4 sets polarisationEndCorrectionMetres to zero;
it moves from the measured values to the by-ear ones in
Tools/OptimizePhysicalModel.py, and the mechanism stays calibratable. Set 5
sets nylon.fundamentalT60Scale to 1.4, by ear: one pair preferred it and the
other heard no difference, a narrow verdict, and it agrees with the classical
bank's open strings, which ring about twice as long as the model's did.
Set 6 makes the wide box steel's Dreadnought anchor; nylon keeps the fitted
transform, which its rows prefer outright. The benchmark after all three
(Fylde bridge, then Original): training 6.112127 -> 6.180182 and 6.087514 ->
6.145552, development validation 5.928819 -> 6.103707 and 5.938380 ->
6.216121, the never-fitted flat-top rows 7.948071 -> 7.572502 and
8.120314 -> 7.618706. By material: nylon training +2.4% and validation -0.9%
(the longer T60); steel training +0.4%, validation +6.0%, flat-top -4.7%
(the anchor and the end correction together). The ear again chose the
direction of the only finger-plucked flat-top evidence over the fitted
archtop corpus.

## 2026-09-24 — blind verdicts: both planes radiate, steel plucks along the top, nylon does not

What was being decided. Three blind A/B sets, rendered by AcustraRenderDemos
through the plug-in's signal path, each B level-matched to its A on
whole-excerpt RMS (trims -0.66 to +1.69 dB), presented as lettered pairs with
the key hidden until every pair in the set had an answer.

- Set 1, whether the parallel polarisation radiates. A the merged engine
  (91cded7), whose parallel plane was a silent loop; B e020523, the plane
  radiating through the measured rocking. Steel held notes, nylon
  fingerstyle, strummed steel chords, Lagrima. Chosen: B, B, B, B.
- Set 2, the pluck's normal-plane share. A e020523 (0.91 - 0.08 Touch); B
  4252fff (0.30 - 0.08 Touch), Finger material only. Steel held notes B,
  nylon fingerstyle A, strummed steel chords B, Recuerdos (nylon) A, Lagrima
  A.
- Set 3, the branch whole. A the merge; B 340dbb8 (radiating plane, the
  horizontal pluck on both materials, the plectrum refit and the two-plane
  retained tail). Steel held notes A, nylon fingerstyle A, strummed steel
  chords B, Recuerdos A, Lagrima A, the picking-techniques demo (steel then
  nylon) A.

What each choice licensed. Set 1 keeps the radiating parallel polarisation,
which the benchmark also supported on every split. Set 2 splits by material:
the horizontal pluck stays on steel, where the listener and every steel split
agree, and nylon returns to the normal-led share it had, where the classical
rows had split (training +0.54%, development validation -2.4%) and the
listener chose A on all three pairs; Set 3 agrees on every nylon pair. That
nylon share is chosen by ear. The steel held-note answers are intransitive
across the sets (B over the merge in Set 1, B over that in Set 2, the merge
over the same B in Set 3, the excerpts being identical within their six
seconds), so on steel they are read as a difference near the listener's
threshold and the steel choice rests on Set 2 and the benchmark. Set 3's
preference for the merge is carried by its nylon pairs; the plectrum refit
was heard only inside the mixed picking-techniques pair and is not changed by
it. After the change the benchmark reads 6.112127, 5.928819 and 7.948071
(Fylde bridge) and 6.087514, 5.938380 and 8.120314 (Original); nylon's
output reference returns to what it was, steel's keeps the +5.41 dB.

## 2026-09-24 — a pluck releases most of its energy parallel to the top

What was measured. Once the parallel plane radiated, the share of a pluck
put into the plane normal to the top stopped being a level and became a
colour, so it was swept on the benchmark from the 0.86 (0.91 - 0.08 Touch at
the default Touch) that had kept the one radiating plane audible. Every Finger
split improves down to about 0.25; a tenth lower (base 0.20) the development
and flat-top rows turn (+0.09%, +0.62%) while training gains 0.07% more, and
at base 0.13 all three are worse. At 0.25 the Fylde
bridge's training, development validation and flat-top rows move -0.39%,
-2.38% and -3.46%, the Original bridge's -1.10%, -2.78% and -5.13%; only the
nylon training rows move the other way (+0.54%). The partials' beating comes
within reach of the recordings' (flat-top H1-H6 median RMS residual 0.33-1.74
dB against 0.58-2.97; steel archtop 0.17-1.75 against 0.26-1.69; nylon
0.71-3.04 against 1.73-7.06), and the flat-top decay term falls 5.232 ->
2.840. What worsens is the early pitch at high frets (the pitch-trajectory
term, Fylde training 0.633 -> 1.199): see Known gaps in the README.

What was built. The normal-plane share is 0.30 - 0.08 Touch, bounded to
0.17-0.35, each pluck drawing its own +-0.025 about it; a finger's free
stroke and a pick both cross the strings moving along the top, which is the
direction of this choice, but its size is selected on the corpus, not
measured. The fretting hand strikes and lifts normal to the fretboard, so its
energy convention now matches what a pluck at the same velocity puts in that
plane (its implied top speeds fall from 62 and 43 m/s to 21.8 and 16.3). The
output reference rises by the 5.41 dB median the demos lost at unchanged
controls. The plectrum's three values were refitted for the new release by
the pick-release stage: 0.0625 v^0.47 with the transient gain on its zero
bound (the Finger burst), archtop training under Pick 6.334019 -> 6.284861,
development validation 5.941904 -> 5.904206.

What was decided. Shipped on the benchmark: the one value is selected, not
measured, and it is recorded as such. It changes every note's colour and
beating, so it went to a blind listening pair, whose verdict (the entry
above) kept it on steel and returned nylon to the normal-led share.

## 2026-09-24 — the parallel polarisation radiates through the measured rocking

What was measured. Every partial of a real guitar beats slowly: over 0.3-2.3 s
the median RMS residual of the H1-H6 envelopes after a quadratic trend is
0.58-2.97 dB on the eight flat-top rows, 0.26-1.69 on the steel archtop rows
and 1.73-7.06 on the classical rows. The engine's partials were single smooth
exponentials (0.11-0.59, 0.02-0.81 and 0.01-0.34 dB): its parallel
polarisation loop was reflected rigidly and never reached the output.

What was built. The sideways force of the parallel plane acts at the saddle
crown's height over the top, a moment on the rocking coordinate the archive
measures, so the plane's port is (h/a)^2 times the measured rocking mobility
(plus (h/a)^2 of each anchor stub) and its load reaches the microphones
through the measured moment paths. h is the published string height over the
top at the bridge (Mores 2021: 8.1 mm g21, 10.2 mm g34, 8.6 mm g35); a is the
23.2 mm impact half-spacing the lever arms already use. The two planes share
one bare string length, so the doublet width is the bridge's own pull on the
normal member. Where the saddle rocks the pair is one coupled system; it is
tuned by its sustained, energy-weighted centre, found from the eigenvalues of
the loops' round trip times the saddle's 2x2 reflection (the flamenca's open B
otherwise sustains 6.6 cents sharp, its bridge-led member shedding 0.24 dB a
period against the parallel-led member's 0.011). Nothing is fitted.

What it did. Beating: flat-top H1-H6 0.23-1.14 dB, steel archtop 0.05-1.59,
nylon 0.49-1.36 - toward the recordings on every row group, still short on
nylon and on the fundamentals. Benchmark, every split: Fylde bridge training
6.268767 -> 6.148927, development validation 6.172187 -> 6.008802, flat-top
8.591335 -> 8.232583; Original bridge 6.392396 -> 6.167890, 6.378758 ->
6.042989, 9.256751 -> 8.559757; Pick 6.546029 -> 6.308471, 6.256259 ->
5.950761. The decay term carries most of it; the pitch-trajectory term rises
on the rocking bridges (Original training 0.455 -> 0.855) because a strongly
coupled pair's attack can sit a few cents from its sustain.

What was decided. Shipped on the measurement: it is the first change here that
improves every split and every material, it adds no constant, and it is what
the 2026-08-30 commitment asked for before a second axis radiated - a
measured passive path - within the part of the 2x2 matrix the archive does
measure. It is audible and changes every note, so it went to a listening
pair (A the engine without the parallel plane, B this): the listener chose B
on all four pairs (the entry above).

## 2026-09-24 — the two lines merged, and which Dreadnought the default keeps

What was merged. Two lines grew from the same snapshot: a local one (the
measured Bellido, Washburn, Santa Cruz and Martin models, the three-choice
capture, the continuous Gaussian contact, the steel contact transport, the
release fixes, stronger picking styles and a Shape that also moves the
bridge) and the one merged on GitHub (Shape as a coupled top/cavity box, the
plectrum's release velocity, the Fylde bridge on the steel presets). Both
Shape models are kept in one: the coupled model places every shape around
its anchor in the radiation and, with the same factors, in the bridge bank
(A0 group, modes up to T1, plate modes above; residues and Q untouched), and
each named guitar is its own identity anchor at its own family's box.

What had to be chosen. The local line had widened the authored shape table,
which also moved the default Dreadnought (air 98 Hz, mode scale 0.900, bass
1.28, volume 0.93, Q x1.10, where the fitted transform is 101 / 0.972 / 1.08 /
0.97). With everything else merged and the Fylde bridge, the benchmark reads,
steel anchor wide against fitted: training 5.9073 against 6.0373 on the steel
rows (-2.2%), development validation 6.2498 against 6.0478 (+3.3%), flat-top
8.1874 against 8.5913 (-4.7%). Nylon's anchor was clearer: the fitted
transform beats the wide Dreadnought (training 7.4285 against 7.5978) and the
near-bare Auditorium (7.4285 against 7.7550; validation 7.0566 against
7.3642). The default keeps the fitted transform for both materials - the one
both calibrations were fitted on, the one the development rows prefer, and
the one whose A0/T1 already sits below published dreadnought values that the
wide one would push lower still. Because the steel figures disagree across
splits and both anchors are defensible, this is the listening question it
was on the local line: the wide Dreadnought is the letter to audition against
the shipping one.

The plectrum's three values were refitted on the merged engine, whose Pick
contact is narrower and more bridgeward than the one they were fitted with:
share 1.0 v^2.93 and transient 0.078 became 0.3125 v^0.93 and 0.125 (archtop
training under Pick 6.623494 -> 6.546029, development validation 6.271127 ->
6.256259). The narrower contact makes a soft plectrum stroke too bright
against the archtop (H5-H12 balance +7.6 dB at MIDI 16), which the release
velocity cannot correct; the README's Known gaps carries it.

## 2026-09-10 — the steel excitation refitted under the plectrum: training says yes, everything held out says no

What was measured. The four steel values that shape the pluck's contact, level
law and brightness (steel.apertureScale, steel.transientScale,
steel.pluckDistanceScale, steel.velocityBrightnessDepth) were fitted with
Finger on recordings that were picked, so a `pick-excitation` stage was added
to Tools/OptimizePhysicalModel.py and run from the shipping vector on the
picked archtop training rows rendered with Pick, jointly with the plectrum's
three values (204 evaluations to the step floor; the plectrum's values did not
move). It broadened the contact to 1.185 of its reference (from 0.643),
removed the steel burst outright (transientScale 0.494 → 0, where nylon's
already sits), moved the pluck distance to 1.038 (from 0.888) and the
velocity-brightness depth to 1.05 (from 1.186). Steel training rows under
Pick 6.189238 → 6.102399 (−1.4%), the whole training set 6.404088 → 6.355272;
nylon rows byte-identical.

What was decided. Not adopted; the shipping vector is unchanged. Every split
the fit did not see moves the other way: steel development validation under
Pick 6.273555 → 6.736450 (+7.4%), the frozen 188-row test split 6.204019 →
6.373567 (+2.7%), and under the benchmark's Finger protocol steel training
6.252120 → 6.357788 and validation 6.381751 → 6.726452 (+5.4%); the
finger-played flat-top rows read 9.260870 → 9.204102 (−0.6%), within their
resolution. The engine suite built with the fitted values also fails five of
its own regressions before finishing: the fitted steel displacement misses the
attack-pitch onset cue by 6.5 cents, the steel attack glide raises the top band
14-34x in one frame at every rate (with no burst the band has nothing under
it, so the glide's own step reads as a click), and a whole-tone bend arriving
in one message exceeds its slide's frame bound. Four values on 54 rows of one
guitar can trade the held-out rows for the fitted ones, and this fit did. What
the search itself learned is kept: an interrupted stage now leaves its best
vector on disk (fit-best.json) and resumes from it, since this run died with
the container once before it converged.

## 2026-09-10 — the held string's static force, released at the pluck: exact, parameter-free, and the recordings say no

What was measured. A held string pushes the saddle with the static force of its
own slope there, T·y/a, and the wave a pluck writes carries the oscillation that
follows but not that the force existed before it: the top never springs back
from the load. In the engine's own terms that force is the level of the line's
steep flank, 2Z times the flank's rise per sample, and its removal is a positive
step. The pluck is written in the fitted frame, the rest state advanced by half
the apex phase, so a step at the first sample is exactly the rest pluck's
dynamic force at the arrival of its first corner (until then the force is the
static level, which the body has relaxed to). It was built as an integrated
external force on the two-way junction: the impulse response of a double pole,
(n+1)·dⁿ from a kick of 2Z·h/(p·D) with h the vertical line height, p the
pluck fraction and D the loop delay, the pole at 10 ms so it is a step
high-passed at 16 Hz (0.97 of a true step at 90 Hz) that carries no net impulse
and keeps the integrated force at the wave's own scale - at 100 ms the
junction's float derivatives lost their precision and the cross-rate H8 decay
regression spread 104-126%. Sized from the line the pluck wrote; no constant is
chosen.

What it did to the descriptors, model minus recording. Steel archtop training
and development rows (68): the onset latency from +0.66 ms median (1.19 ms
mean absolute) to +0.02 (0.07); the first 12 ms' 80/105/139 Hz bands from
−8.0/−10.8/−2.2 dB to −2.2/−9.5/+0.4 (the soft layer's 80/105 Hz from −13/−19
to −8/−13, the loud layer's from −3.5/−4.1 to −0.7/−6.6); nylon classical
rows (39): 80/105/139 Hz from −10.1/−9.9/−8.5 to −2.6/−3.8/−6.4. That is the
deficit the mechanism was built for, and it closes. But the bands are
mean-normalised, so the same energy pushes every other band down, 184-321 Hz,
already +5.5 to +9.8 dB hot on steel, goes to +9 to +11, and after the step the
model's low body modes ring where the recordings' do not: the 80 Hz band at
12-40 ms from +7 to +21 dB on steel, the 80/105 Hz bands at 40-100 ms from
+14/+12 to +28/+25 on steel and from +2/+2 to +16/+16 on nylon.

Scores, the mechanism against the shipping engine on identical recordings and
calibration. The benchmark protocol: training 6.440350 → 6.764678 (+5.0%;
nylon 7.528331 → 8.067540, steel 6.252120 → 6.490676), development validation
6.521658 → 6.818282 (+4.6%), and the eight never-fitted flat-top rows 9.260870
→ 8.546800 (−7.7%, attack 9.444 → 8.229 and body 18.171 → 15.520). The Pick
protocol: archtop training 6.189238 → 6.379470 (+3.1%), development validation
6.273555 → 6.560904 (+4.6%), the frozen 188-row test split 6.204019 → 6.466809
(+4.2%, attack 7.112 → 8.236). The attack term carries the loss everywhere
(7.058 → 8.157 on training) and the body term follows it (12.086 → 12.790);
decay, harmonics, tuning and dynamics move under 0.03. Whether the corpus
objects only to the ring: under the corpus-fitted body damping the 2026-09-05
audition pinned back (bodyQScale 0.0534, a 19x cut), the same pair reads
7.311125 → 7.881060 on training (+7.8%), 7.615099 → 8.074994 on validation
(+6.0%) and 7.904805 → 7.603916 on the flat top (−3.8%) - worse still, so the
low modes' Q is not what the archtop and classical rows are objecting to.

What was decided. Not shipped; the engine is unchanged. The one split whose
instrument is the modelled body's kind, the flat top, wants it by 8%, and every
fitted and frozen archtop and classical split rejects it at both body dampings
tried. The mechanism is exact for an ideal string, so what disagrees is the
modelled body's response to a saddle step against those two instruments' - or
the recordings' early 80-140 Hz energy is not the preload's at all (a
fingertip's contact thud lives there too), which no descriptor here separates.
A level-matched blind A/B of three demos (steel single notes, nylon
fingerstyle, steel strums; RMS-matched, the release side read 0.75, 0.41 and
−0.04 dB under the shipping side before matching) was rendered and sent with
the key unread. The key: steel single notes A, nylon fingerstyle A and steel
strums B are the release. Whatever the listener says is recorded as chosen by
ear. What would license it by measurement: a flat-top recording set of the
benchmark's size, or an isolation of the recordings' early 80-140 Hz energy
into the body's spring-back and the finger's own contact.

What the listener said. B in all three pairs, before reading the key: on the
steel single notes and the nylon fingerstyle that is the shipping engine
without the release, on the steel strums it is the release. Recorded as chosen
by ear. The ear and the corpus agree on single notes of both materials, which
is where the mechanism was aimed, so it stays out; the strum preference is
noted and not acted on, since nothing here separates the release from the
strum's other differences, and the benchmark holds no strums.

## 2026-09-10 — the plectrum releases the string with velocity, fitted on the archtop

What was decided. The 2026-09-01 plectrum entry ended: "What would license it
is a measurement that separates the two releases on one instrument, or a
finger/plectrum switch the player sends." The switch has existed since
2026-09-05 (Picking), and the archtop rows are picked recordings, so the
plectrum's brightness now lives under Pick alone and is fitted on those rows
rendered with Pick; the finger-plucked flat-top and classical rows render with
Finger and are bit-identical whatever the plectrum does. The mechanism is not
the 2026-09-01 dent (a point driven through the string, which gave 2.8 dB of
the 9 dB rise) nor the 2026-09-04 release-time smoothing (which darkened): it
is the velocity the string leaves the tip with, a hump over the contact width
in quadrature with the displacement, whose partials fall 6 dB/octave slower
and whose energy share grows with velocity. Three fitted values: share 1.0 at
full velocity, exponent 2.93, and a pick-speed contact transient the fit ran
down to 0.078 of the Finger burst — the recordings do not want a louder white
click. Archtop training 6.296551 → 6.189238 (−1.7%), development validation
6.376421 → 6.273555 (−1.6%), the frozen 188-row test split 6.264245 →
6.204019 (−1.0%); the loud layer's H1/H2/H3 excess falls from 5.2/9.0/7.4 to
2.1/7.4/5.1 dB and its H9/H10/H12 deficit from 5.8/6.1/3.3 to 3.3/5.7/0.0
while the soft layer moves under a decibel. The search itself read 6.168049
on training: two corrections landed after it, the hump's energy summed on the
grid it is written on rather than an unshifted one, and the exact solve of
its amplitude with the cross term the apex kink leaves, and neither was
refitted for.

Two findings on the way decided the form. First, the phase frame is not free:
a rest-frame pluck with partial magnitudes identical to the legacy pluck's
(to 0.001 dB) moved the archtop harmonics term from 8.61 to 12.77, because
the idle strings, bridge and body at coinciding partials interfere with the
string according to the phase it starts with, and the calibration was fitted
on the legacy phases. The legacy pluck is exactly the rest state advanced by
half the apex phase and negated (phases differ by −πpn), so both components
are written in that frame and the hump's quadrature survives. Second, the
energy is added, not redistributed: keeping the line's total energy at the
fitted level law read worse on both splits at every setting, because the
hump's energy sits in partials that decay fast and the sustained level then
rose too little with velocity for the dynamics term.

What it does not settle. The attack term carries the whole gain and the
tuning, pitch-trajectory and dynamics terms pay part of it back; the pick's
constants are one guitar's and one player's; the loud layer's missing 4–10 kHz
attack is halved rather than closed and is not a white impact; and the
figures have a resolution of about a percent, because flipping the hump's
sign — which the string does not hear — moved validation from −0.3% to −1.6%
through the coupled modes' interference. The remaining half of the tilt is
the string's own nonlinearity (the 2026-09-04 reading), which no excitation
can supply.

## 2026-09-10 — nylon's attack-pitch cue read against the classical recordings

What was measured. Nylon's early pitch glide is an authored cue, 3 cents times
velocity squared times a Touch factor with a 75 ms decay, kept when the steel
Kirchhoff-Carrier surrogate failed nylon's training gate. Read on the 39
classical rows with the scorer's own pitch-trajectory descriptor (common H1-H8
movement over 20-100, 80-200 and 180-400 ms relative to the settled partials),
the recordings' median movement is 0.69, 0.29 and 0.14 cents and the model's
0.68, 0.23 and 0.04: the cue's magnitude sits on the recordings' median to
0.02 cents in the window it was authored for, and the later windows fall 0.06
and 0.09 cents short against a note-to-note spread of about one cent (target
values run from -1.7 to +5.3 cents in the first window).

What was decided. Nothing changes. A fitted magnitude would land where the
authored one already is, and the later-window shortfall is a tenth of the
scatter; the term is the benchmark's smallest on nylon (0.087 on training).
Recorded so the cue is no longer only authored: it is authored and measured to
agree with the one dynamic the classical recordings hold.

## 2026-09-10 — the steel presets play the measured steel-string bridge

What was decided. The three steel construction presets, a new session and the
demos select the Fylde bridge (Carcagno et al.'s measured steel-string
mobility) instead of the flamenca's bridge the string calibration was fitted
on. The Original bridge stays as its own preset, as the benchmark's reference,
and as what any session saved before the bridge parameter existed keeps.

What decided it. A paired comparison on the current engine, identical
recordings and calibration, only the bridge bank exchanged: training 6.440350
→ 6.321691 (−1.8%), development validation 6.521658 → 6.301160 (−3.4%), the
never-fitted flat-top rows 9.260870 → 8.603331 (−7.1%); the steel rows alone
−2.9% and −5.9%. Six of seven terms improve on validation and the decay term
carries most of it (the flamenca's fast-decaying bridge was already the
suspected cause of the too-fast low fundamentals in Known gaps); only the
pitch-trajectory term worsens, on every split. The earlier paired readings on
the 2026-09-05 engine ran the same way on the dry notes, the technique-note
audit and two of the three performance descriptors. No listening verdict is
involved; this is a measured bridge for the string set the presets claim,
chosen on recordings, and the string calibration has not been refitted to it.

## 2026-09-09 — Shape is a box, and the anchors stay where the fit put them

What was decided. The four Shapes were authored factors around one measured
body: an air-mode frequency (112/107/101/96 Hz), a mode scale (1.045 to
0.948), a bass shelf and a volume, chosen without a model. They are replaced by
Christensen and Vistisen's two-oscillator top/cavity model (JASA 68(3), 1980):
the measured A0 and T1 plus the box's own rigid-walled Helmholtz frequency
identify the top's two frequencies, and a published box - Martin Size 0, Martin
000, D-28, Gibson SJ-200, all with a 4 in soundhole - re-couples that top into
a new pair, with the plate modes above T1 on the equal-thickness law f ∝ 1/A
and radiation scaled by top area. Steel's shapes land at A0/T1 118/206,
103/190, 91/176 and 82/162 Hz.

The anchor was the open question, and the recordings answered it. Both
material calibrations were fitted with the public default shape's transform in
place, and the nylon rows show the fit absorbed it: rendered on the bare
measured classical body they score 7.910 on training against 7.528 with the
transform. So the transform is kept exactly as each material's anchor - steel
in the Dreadnought slot, nylon in the Auditorium slot the Classical preset
uses - and the renderer now renders nylon at that slot, which makes all 79
benchmark renders byte-identical to before. Nylon's Classical preset gains the
transform its calibration was fitted on (it had been reachable only as
nylon-plus-Dreadnought); nylon-plus-Dreadnought becomes a dreadnought-sized
classical.

What was read and not acted on. The eight never-fitted Eastman E1D rows are a
real dreadnought, and rendered through each shape they score Parlor 8.612,
Auditorium 8.812, Jumbo 8.825, Dreadnought 9.261: the anchored Dreadnought is
the worst of the four on the only dreadnought recordings the bank holds, and
its A0/T1 (91/176 Hz) sit below the roughly 100/190 Hz published for the type.
The archtop training rows run the other way (Jumbo 6.096, Dreadnought 6.252,
Parlor 6.372, Auditorium 6.388), the same disagreement the corpus and the
flat-top have shown five times before. The anchor is the fitted and auditioned
default, so moving it is the listener's call, not this measurement's; a
listening set on the Auditorium morph against the anchored Dreadnought would
decide it, and is recorded here as outstanding. The classical rows prefer
their own box on training (Parlor 7.658, Dreadnought 7.837, Jumbo 8.075
against 7.528) and the Parlor on validation (7.330 against 7.469).

## 2026-09-05 — B preferred for its stereo presentation

On the 16-second body-radiation A/B, the user said: **“i like B since it is
more stereo”**. This verdict was recorded before opening the separate key.
A is the shipping single-input body with its fitted calibration; B is the
measured, phase-preserving normal-force/normalized-moment body with four body
calibration fields neutralised (frequency and Q scales 1, residue tilt 0 dB
per octave, low-mode gain 1). The remaining construction morphs, string and
bridge calibration, MIDI, seed and controls are shared. Each file contains
four seconds each of steel pick, steel thumb, nylon pick and nylon thumb.
Whole-file stereo RMS was matched: A 0 dB, B −0.484944 dB.

The choice licenses B's stereo presentation as the direction to preserve
while qualifying the model for integration. It does not establish a general
realism preference, validate individual constants, or waive engine and plugin
regressions. The six already-opened GuitarSet clips remain a mixed result:
log-spectral error improves, while spectral convergence and chroma distance
worsen. No shipping sound changes merely from recording this verdict.

Subsequent integration promotes that measured force/moment response and the
same four neutral body factors, without applying the audition's RMS trim at
runtime. The fretting-coordinate correction is separate. Engine, capture and
bridge qualification passes; the former first-millisecond/prior-sustain peak
ratio is retained as a diagnostic, with direct injected-energy and unchanged
body-history checks replacing its unsupported continuity claim. The AG-PT
hammer-on comparison on corrected geometry worsens microphone level-ratio
error under all 18 declared timing/velocity assumptions, while every piezo
stream remains identical. B ships for the selected spatial presentation and
its measured response, with that conditional benchmark regression recorded;
this is not a finding of superior overall realism.

The frozen files are `/tmp/acustra-body-pair-direction-neutral/audition/A.wav`
and `B.wav`, SHA256 `74e7bd6bbb0e46fde54b968b2677523d34379cc7b619c287e1636ab9d6669a54`
and `4681ab8b51124d2d2d336ddbf94be36eb5f580f45becf3959e136a5fe4368490`.

## 2026-09-04 — the refit chosen by ear, with two values pinned back

An A/B was rendered for the calibration a converged bounded pattern search
produced on the 115-note benchmark: A the shipping calibration, B the refit,
same phrase, same seed, same rate and block size, level-matched on whole-file
RMS (steel B trimmed −2.46 dB, nylon B +0.52 dB), letters only, key unread
until the verdict. **The user chose B by ear**, on one low E let ring and a
six-note chord, steel and nylon.

That verdict licensed the direction, not the vector. B as the search produced
it drove two values onto bounds that contradict what this repository has
measured, and both are restored in what ships:

- `bridgeTailLengthMetres` ran to 59.1 mm against a 60 mm ceiling, four times
  longer than any length the chord-pull sweep ever covered. Measured on the
  five-chord sweep, nylon's late pull reaches 8.7 cents there against the
  7-cent bound the tuning work was promoted on; at DAFx-26's published 3.25 mm
  stub it is 0.8. Held-out validation is also *better* pinned (5.731) than
  free (5.894), so the long tail was fitting the training rows.
- `bridgeMobilityScale` ran to its 0.25 floor, a quarter of the archive's own
  measured mobility. At that floor a nylon hammer-on gets quieter as it is
  played harder — −0.35 dB per velocity step at 44.1, 48 and 96 kHz — which is
  a monotonicity the instrument does not have. Restored to 0.754677154 the
  engine suite is green with every bound at its former value but two.

Isolating that second one took the whole ladder: restoring nylon's transient,
its velocity-brightness depth, its aperture, and finally its entire block each
left the inversion in place, which is what showed the cause was shared rather
than nylon's.

What ships is therefore the refit with those two pinned: training 6.319236 →
6.111540, development validation 6.327235 → 6.072344, and the eight
never-fitted flat-top rows 7.948337 → 8.073304 — better on both fitted splits,
1.6% worse on the split that is only ever reported. The frozen test split, 188 archtop regions no fit or refit has ever rendered, was re-scored at the shipping calibration afterwards and settles what that regression means: 6.324463 → 5.728151, 9.4% better, with all seven terms improving. The refit generalises to notes it never saw; the flat top is eight rows of one guitar.

Two bounds moved with it,
each for a value that genuinely changed: the steel attack-pitch cue from 4.0 to
7.8 cents, because the fit raised the displacement scale 25% and the recordings'
own early-minus-late fundamental says the loudest steel layer moves 1.81 times
the previously fitted excursion; and the whole-tone bend's predicted H12 stretch
movement from −0.5 to −0.3 cents, because steel's stiffness scale halved and a
less inharmonic string stretches its twelfth partial less to begin with.

The full-refit vector is kept at `scratchpad/1.6/refit.cal` with its
919-evaluation log. Its numbers are better on every split; what it costs is a
measured mobility, a published bridge dimension and a physical monotonicity,
and that is why the numbers did not decide it.

## 2026-08-30 — initial identity failure

In an informal, unblinded listen to the first implementation, the user reported
that it did not sound bad but did not sound like a guitar; the closest identities
were piano, harpsichord or lyre. This observation licensed correcting the attack
and body identity failure. It did not select fitted constants or establish
measurement accuracy, market rank or acceptance of the replacement.
The corrected bridge-force, dispersive-string and individual-guitar body build
was then heard by the user as piano, harpsichord or lyre rather than guitar. That
is an explicit rejection of the synthesized source core, not a request for a
different EQ curve.

## 2026-08-30 — recorded sustain selected for the next audition

A controlled attack/sustain splice showed that a real attack followed by the
existing synthesized sustain still inherited the keyboard-like identity, while
the complementary splice retained guitar identity. Separate CC0 source oracles
then moved both steel and nylon isolated-note/strum classifiers away from piano
and toward acoustic guitar. The next user-audition build therefore uses the real
recording for the complete audible note and does not mix the rejected waveguide
into its output.

This is an engineering selection, not a user acceptance verdict or a
top-of-market claim. The replacement remains pending the user's blinded listen.

## 2026-08-30 — integrated correction ready for blind listening

The final integrated render uses the same MIDI, controls, seed, sample rate and
block partition as the rejected baseline. Whole-file RMS differs by only
0.000206 dB for the steel pair and 0.000253 dB for the nylon pair after 16-bit
encoding. The letter mapping is kept in a separate key.

As a weak regression check, PANNs moved the steel acoustic-guitar-versus-largest-
keyboard/harp-confuser margin from -0.02197 to +0.08651, and the nylon margin
from +0.10355 to +0.53503. These final scores use the delivered, level-matched
WAVs and include AudioSet's general keyboard label in the confuser set. This
classifier result is not a listening verdict.
The corrected build still requires the user's blind comparison before its
guitar identity can be considered accepted.

## 2026-08-30 — multi-dynamic steel candidate after continued identity feedback

The user again described the current sound as piano, harpsichord or lyre rather
than guitar. The next candidate therefore changes one mechanism only: the
hard-touch steel sustain bank is replaced by 272 CC0 Shinyguitar microphone
recordings (17 roots, four captured velocity layers and four round robins).
The previous render remains frozen as A; the new render is B. MIDI, controls,
seed, sample rate, block size and duration are fixed, and delivered whole-file
stereo RMS differs by 0.000257 dB for the range and 0.000243 dB for the chord.

The weak PANNs alarm is mixed: on the chord, the general Guitar-versus-confuser
margin moves from 0.358 to 0.501, but the isolated-note Acoustic-guitar margin
moves from 0.089 to 0.071. Neither result substitutes for the pending blind
listen. The source is a miked archtop rather than a matched flat-top guitar, so
even acceptance would not establish a top-of-market claim.

## 2026-08-30 — forensic correction and upper-register blind candidate

An exact source/runtime audit found no leakage from the rejected physical
model, no broad pitch/decay/splice/alias failure, and no clipping. It did find
four objective playback defects, now corrected before further listening:

- the former 0.75 ms immediate fade removed up to 7.24 dB of first-millisecond
  energy; an exhaustive source-derived eight-frame ramp now loses at most
  0.864 dB and has worst attack-derivative ratio 0.946;
- the former zero-centred output knee altered ordinary notes; output is now
  exact-linear through −1 dBFS and only then enters a bounded safety limiter,
  while demos render at the public default gain;
- Touch formerly hard-switched between unmatched Eastman and Shiny sessions;
  steel now stays on one recording family and Touch changes tone continuously;
- velocity/RR calibration now uses deterministic one-second per-zone trims and
  a continuous MIDI curve. Exhaustive tests find no decreasing layer boundary
  and a worst round-robin spread of 0.605 dB.

The dominant remaining confuser is corpus topology. All sixteen captured C6
takes put 93.8–97.9% of early energy in H1, and the A5→B5 key step became both
5.47 dB louder and 867 cents darker in attack centroid. A new one-mechanism
blind pair therefore compares the corrected baseline with a tactical mapping
that extends the brighter A5 source through B5/C6. The cost is a two-to-three-
semitone stretch, so it remains an audition candidate, not an accepted fix or
a replacement for chromatic per-string flat-top recordings.

The pair is stored at `/tmp/acustra-user-listening-v7/upper-range`; its letter
key remains separate. Whole-file stereo RMS differs by only
0.000000045 dB after PCM16 encoding. SHA-256: A
`fa76dc06603ef0be6e07c104a377ff78f4c24c407b2032c91b433a9390fd3c4d`, B
`3a05763be0e54018734b7a6edcf586bc0bde98a5d369435b8b4b87b29d7ac503`.
An independent read-only audit confirms identical 9.500 s stereo PCM16 formats,
no clipped samples, and the exact RMS delta above. Without revealing letters,
the remap moves the last B5 0–60 ms power centroid from 1089.8 to 1777.5 Hz
and reduces its 0–250 ms H1 share from 97.20% to 81.27%.
Native tests pass 3/3 and the JUCE VST3/AU/Standalone build passes 4/4. The
ASan/UBSan also pass 3/3 with Apple-unsupported leak detection disabled. The
listener verdict is pending; committed demos and release packages remain
unchanged.

## 2026-08-30 — upper-register remap rejected

The user found the pair hard to distinguish but preferred B by roughly 5%.
The hidden key identified A as the A5-to-B5/C6 remap and B as the unchanged C6
baseline, so the remap is rejected and the original mapping remains shipping.
The small preference does not validate the C6 recording; it says only that
pitch-stretching A5 is not the fix. A matched chromatic corpus remains required.
The five public demos were regenerated from the retained engine after this
verdict; the rejected remap was not promoted.

This pair accidentally reversed the repository convention that A must be the
shipping engine. The audio comparison itself remained controlled and blind,
but future pairs must keep A as the unchanged build.

## 2026-08-30 — softer steel layer establishes the useful direction

The next controlled pair restored the convention: A was the unchanged engine,
whose loud demo velocities selected Shinyguitar's fourth captured layer; B
changed only steel source selection by capping the lookup velocity at MIDI 64,
while the original velocity still controlled output gain. The user described A
as harsher and more aggressive, B as somewhat dull, and asked for a result
between them. The layer-2 cap is therefore not promoted, but the comparison
establishes that a softer captured performance improves the relevant direction.

The next bounded candidate uses the corpus's actual third captured layer at
high velocities rather than averaging waveforms or inventing an EQ midpoint.
That preserves a real pick transient and changes the same single mechanism.

## 2026-08-30 — middle steel layer also rejected

The controlled middle-layer pair compared the unchanged fourth-layer baseline
with the corpus's genuine third captured layer at the same MIDI velocities.
The user heard little difference. This is a tie, so the layer-3 cap is not
promoted and the shipping engine remains unchanged.

Together, the layer-2 result (audibly dull) and layer-3 tie show that selecting
among this archtop corpus's existing dynamics cannot deliver the missing
flat-top identity. Further layer caps, blends or EQ midpoint auditions are
closed. The next identity experiment must use a matched flat-top capture, not
another transformation of the current source family.

## 2026-08-30 — physical-only runtime and measurement-informed fit

The user explicitly replaced the recorded-note architecture with a physically
modelled instrument. `AcustraEngine` is now the complete audible source: six
stiff-string waveguides feed a 26-mode passive measured bridge,
idle strings react one-way into sympathetic radiation, and a 96-mode measured
stereo body radiates the result. The 321 recorded regions moved behind the
separate `AcustraReferenceBank` target. Only offline fit/reference tools link
that archive; the plug-in links the small physical `AcustraDSP` target and
contains no recorded-note playback path.

The retained realtime topology follows the useful parts of the DAFx-26
measurement-informed nonlinear guitar model and differentiable Karplus--Strong
sound-matching work without claiming their unimplemented parts. Acustra does
not yet solve a geometrically exact nonlinear string or fret/finger collisions.
Its recordings are immutable calibration targets, never runtime oscillators or
convolution responses.

A deterministic fitter compared the shipping physical render with 64 training
and 24 disjoint held-out recording examples. Its robust objective covers onset
and multi-scale attack spectra, H1--H12 envelopes, tuning/inharmonicity,
partial/band T60, body spectrum and velocity dynamics. Two short staged bounded
least-squares passes reduced the training score from 9.599960 to 8.218244
(14.39%) and the held-out score from 8.954658 to 7.808713 (12.80%). Every held-
out term family improved. The complete compact result is recorded in
`Docs/research/physical-fit-report.json`.

An ablation froze the other 18 fitted values and tested the optimizer's proposed
bridge-local direct gain. It improved training by only 0.000533 and made held-
out score 0.000773 worse, so that flat direction is fixed off. Runtime sound is
therefore the measured body-radiation path, not a raw periodic string cue.

Promotion also exposed a masked host-rate defect. The 48 kHz body residues had
used a real `48000/Fs` approximation; exact complex zero-order-hold state
conversion now preserves both residue gain and phase, and the redundant
empirical derivative multiplier was removed. With the direct path forced off,
MIDI 83 body RMS is 0.011871/0.011826/0.011894/0.011872 at
48/96/192/384 kHz. The fitted descriptor result is objective evidence of a
better match, not a listener-acceptance verdict or a top-of-market claim.

## 2026-08-30 — sympathetic-string strength retained

A controlled engine ablation now gates only the idle-string reaction-force sum,
without changing the active string, bridge state or body source. For E3, whose
second harmonic aligns with the idle low E, the 0.30--4.00 s on/off difference
is 0.766456 of the full tail RMS and raises tail RMS by 7.432 dB. The adjacent
F3 case changes by 0.171538, giving 4.468 times resonant selectivity. The
existing unity coupling is therefore already prominent and musically selective;
no arbitrary sympathy gain or default-timbre change was added.

## 2026-08-30 — continuation fit and direct path

Re-scoring the current renderer exposed that the first compact report no longer
exactly described the promoted DSP: its starting scores were 8.230925 training
and 7.811690 held out. One unchanged continuation pass from the shipping vector
reduced them to 7.774348 and 7.591144. The 64/24 split, targets and manifests
were unchanged; direct gain remained fixed at zero.

After the later dispersion and aperture changes, the direct-path sweep was
repeated. Training selected the maximum tested gain, 0.12, but its improvement
was only 0.001377 and held-out score worsened from 7.480240 to 7.480433. The
direct branch therefore remains off.

## 2026-08-30 — arbitrary 2-D bridge rotation rejected

An audit found that the orthogonal string loop has no audible path through the
shipping scalar bridge. A passive rank-one 2-D diagnostic rotated both string
axes into that measured bridge eigenchannel. It was reciprocal, exactly matched
the original topology at zero degrees and made the second axis causal at
nonzero angles.

The training-only early/late H1--H6 decay sweep selected 30 degrees, improving
its equal-material error from 1.03951 to 1.01630. Held out, however, error
worsened from 0.87005 to 0.88792: steel early decay regressed from 0.57527 to
0.68937 while only its late tail improved. The approximation was rejected and
all angle plumbing removed. Acustra will not claim a radiating second axis
until it has a measured passive 2-D bridge-admittance matrix.

## 2026-08-30 — dispersion collocation error reduced

The higher fitted steel stiffness moved one 44.1 kHz/MIDI-84 partial 0.003742
cents beyond the existing 1.5-cent regression gate. This was the interior
ripple of the one-biquad phase approximation, not a stiffness or numerical
failure. Moving the upper collocation point half a partial inward, from
H1/H7/H12 to H1/H7/H11.5, reduced the full tested matrix maximum to 1.208851
cents without changing the physical stiffness or loosening the test.

## 2026-08-30 — register-dependent pluck aperture promoted

Residuals showed the same missing register slope in training and held-out
recordings: low notes needed a broader effective contact and high notes a
narrower one. A single shared exponent now changes the existing finite pluck
aperture around a MIDI-61 pivot before the bridge; it adds no filter, body EQ or
audio-rate work. Exponent one is the exact previous formula.

A training-only sweep selected exponent zero with nylon/steel aperture scales
1.67/0.65. Against the exact exponent-one baseline, training improved from
7.821766 to 7.676669 and held out from 7.629464 to 7.480240. Five of six held-
out term families improved; decay changed from 4.749707 to 4.779525. Relative
to the current unity calibration, the final physical fit improves training by
20.07% and held out by 16.69%, with all six term families better than unity.

## 2026-08-30 — residual-driven register and low-body continuation promoted

A signed residual audit found the same remaining register error in both
materials and both splits: low notes were too bright and high notes too dark.
The existing aperture exponent was already at its lower bound. A training-only
grid extended that physical law through zero and selected -0.5; a joint bounded
continuation fit settled at -0.412889466.

The largest static family error was the measured body's low-order modal
balance. Training-only sweeps broadened the shared body Q and raised only the
two existing measured modes from 85 to 145 Hz. Joint refitting settled at a Q
scale of 0.123662963 and low-mode gain of 26.0381959. Post-fit ablations of the
old Q and unity low-mode gain each worsened training and held-out scores, so
both changes remain. This is a correction to measured modal residues, not a
note-dependent output EQ or recorded layer.

Under the then-current six-term objective, the complete fit scored 7.383556 on
training and 7.198275 on held out, 23.12% and 19.83% below the unity
calibration. A fresh direct-path sweep chose zero on training. At that point
the calibration had 21 stored values, 20 active; direct gain remained fixed
off. These historical scores are superseded by the seven-term evaluation
recorded below.

The report's former target digest could not be reproduced from its 88 exported
files under any documented raw-content convention. Every target was bytewise
identical to the previous fit directory, and both manifest hashes remained
exact. The report now names and records a reproducible scheme: SHA-256 over
each sorted basename, a NUL byte and its raw target bytes.

## 2026-08-30 — alternate steel tunings preserve string construction

The previous steel path inferred linear mass from each selected tuning while
retaining published standard-tuning tension. That made Drop D behave like a
heavier replacement string. Steel linear mass is now derived once from the
published standard pitch and tension; alternate tunings change tension,
characteristic impedance and inharmonicity together. Standard tuning retains
the original published-tension path. A regression test checks the exact Drop-D
frequency, tension and impedance ratios.

## 2026-08-30 — controller reset completed; measured 2-D bridge still required

MIDI CC121 now releases sustain and recentres pitch bend without stopping held
notes. CC120 remains the hard panic and CC123 remains sustain-aware.

Current competitor and primary-research review confirms that coupled horizontal
and vertical string motion is an important guitar decay cue. Acustra's second
loop remains inaudible with the scalar bridge and zero direct gain. The earlier
authored rotation failed held-out decay, so it stays rejected: the next valid
step is a measured passive reciprocal 2-D bridge-admittance matrix for both a
classical nylon and a flat-top steel reference, not another arbitrary mixing
angle.

## 2026-08-30 — early pitch trajectory added to the promotion gate

The physical score now has a seventh term for the common H1--H8 pitch shift in
20--100, 80--200 and 180--400 ms windows relative to settled partials. Robust
partial rejection, a fixed missing-data residual layout and a synthetic glide
self-test prevent this term from rewarding dropouts or changing objective
dimension. Its weight is 0.03, separated from the settled tuning term rather
than diluting it. The frozen corpus exposes 264/264 finite target/model
trajectory values.

The neutral baseline used from this stage onward is explicitly reproducible:
old unity scales,
direct branch off, velocity-depth zero, aperture exponent one, low-body gain
one, steel nonlinear displacement off and the legacy +0.018 steel fret-decay
slope. It scores 9.472211282 on training and 8.841060861 on development
validation. At this pre-upper-loss stage, the 23-value calibration, of which
22 values were active,
scores 7.193228995 and 6.990990829: improvements of 24.0597% and 20.9259%.
Those stage scores are superseded below. This remains corpus evidence, not a
listening verdict or market-rank claim.

## 2026-08-30 — steel energy pitch surrogate promoted; nylon candidate rejected

A bounded Kirchhoff--Carrier surrogate derives steel attack sharpening from
the waveguide's displacement-slope energy and the string's axial rigidity. A
training-only material sweep selected a 0.0061 m displacement scale. In the
pre-upper-loss model, against the prior authored-pitch-plus-fitted-decay
selection baseline, it improved the
aggregate training total/pitch terms from 7.197568718/0.735603376 to
7.193228995/0.698436326 and development validation from
6.995742795/0.204759878 to 6.990990829/0.179839002. Turning the steel mechanism
off worsened those totals to 7.202906609 and 7.001707393 and the pitch terms to
0.937995916 and 0.243899790.

The analogous nylon surrogate was rejected: every tested displacement lost on
the training total, including the zero-displacement topology at 8.717053915
against the exact authored nylon cue at 8.707613984. Nylon therefore keeps the
3-cent velocity-squared, Touch-scaled cue and its 75 ms decay. The runtime is a
deliberate hybrid selected by the same train-then-validation gate, not a claim
that either cue is a geometrically exact nonlinear-string solve.

## 2026-08-30 — one steel fret-decay scalar promoted

A train-only bounded sweep selected `steelFretT60Slope = -0.030`; nylon and
open-steel behavior remain unchanged. Against the legacy +0.018 steel law, the
pre-upper-loss seven-term total improves from 7.239749591 to 7.193228995 on
training and
from 7.055491938 to 6.990990829 on development validation. The corresponding
decay term improves from 5.588436814 to 5.429767095 and from 4.547022228 to
4.322596239. Six per-string parameters and a steel bass-group split were
rejected as unnecessary.

## 2026-08-30 — shared upper-partial loss cutoff promoted

A residual audit found a material- and split-consistent sustain error: the
model remained too line-spectral above the attack and its upper partials died
too quickly. The underlying loss topology follows the measured, frequency-
dependent string-loss direction in the 2026
[measurement-informed model](https://dafx26.mit.edu/assets/papers/DAFx26_paper_40.pdf),
so the smallest identifiable correction was a shared multiplier on the
existing material- and age-dependent loss cutoff, not a note EQ or recorded
layer.

A strictly training-only grid selected `highLossCutoffScale = 1.30`:
1.00/1.20/1.25/1.30/1.35/1.40/1.50 scored
7.193229/7.082983/7.062489/7.058992/7.060754/7.060199/7.078266. Only after
selection, development validation improved from 6.990991 to 6.792615. Relative
to the frozen neutral calibration, the promoted model now scores 7.058992024
on training and 6.792615104 on development validation, improvements of
25.4768% and 23.1697%. It has 24 stored values and 23 active values; the direct
branch remains fixed off. Tests spanning cutoff scales 0.5 to 4.0 show more
8 kHz round-trip retention in both materials while holding fundamental decay
within 0.001 dB and compensated pitch within 0.01 cent.

Against the immediately preceding fit, decay, harmonic-envelope and body terms
improve enough to lower both totals. Training attack, tuning and dynamics move
slightly the other way; development-validation attack and dynamics do too,
while its tuning term improves. All seven terms remain better than the neutral
baseline on both splits. The held-out set is still development validation, not
an untouched final test or a listening verdict.

The new cutoff was followed by a train-only interaction audit. The existing
steel displacement scale 0.0061 remained the total-score minimum among
0/0.003/0.0061/0.009/0.012, and the -0.030 fret slope remained the minimum
among -0.050/-0.030/-0.010/+0.018. Turning the steel pitch mechanism off lowers
the development-validation aggregate from 6.792615 to 6.771149 but worsens its
pitch-trajectory term from 0.176762 to 0.240165; it remains enabled because the
training total selected it and both splits retain the mechanism-specific pitch
benefit. The -0.030 fret law beats the legacy law on both total and decay in
both splits.

For each of three larger candidates, validation was never opened. Extending the
measured body from 96 to 144 modes worsened training from 7.193229 to
7.348625 (7.334914 after a body-only recalibration). A 256-tap measured-H1
residual FIR worsened every tested training gain, and a bridge/body pole-
coherence depth likewise worsened training monotonically. These failures keep
the shipping runtime small and preserve the measured passive topology; the
remaining diffuse-field deficit still requires new body/bridge measurements
rather than speculative filters.

A post-fit diagnostic marks that boundary explicitly. The cutoff improves
upper-decay ratios in both materials and both splits, but every one of the 88
examples remains less spectrally flat than its target in both 1--4 and
4--12 kHz sustain bands; the latter becomes still more line-spectral. The next
physically identifiable step is a force-referenced two-axis saddle-admittance
measurement paired with stereo pressure responses, followed by a passive
reciprocal dense 2x2 bridge/body state-space fit. Another noise layer, cutoff
or short residual FIR is not justified by this evidence.

## 2026-08-30 — conventional MIDI default and lower-zone MPE completed

Without a zone message, all MIDI channels remain independent and channel 1 has
no global role. RPN 6 on channel 1 alone creates, resizes or removes a lower MPE
zone; its contiguous members receive channel-scoped bend and sustain while
channel 1 provides manager bend and sustain. RPN 0 supports exact
0--96-semitone ranges,
with 2/48-semitone MPE manager/member defaults. Released tails freeze their
member bend so later member-channel reuse cannot retune them, but manager bend
continues to apply. Zone changes reset only their affected channel union, and
same-sample CC120/CC123 handling is insertion-order independent (since
2026-09-29 they act before their sample's notes instead of cancelling its
Note Ons; see the audit entry of that date).

Acustra advertises MPE support for that tested subset only. Upper zones,
per-note pressure and CC74 timbre are not implemented.

## 2026-08-30 — full-band passive bridge fit promoted

The scalar g21 driving-point mobility was re-extracted through 10 kHz without
changing the bridge topology or any fitted calibration. Sixty-five measured
peak candidates is the smallest prominence pool whose nonnegative
least-squares projection retains 50 modes, matching the lower end of the
50--200-mode bridge fits reported for the same DeVoe guitar in the 2026
[measurement-informed model](https://dafx26.mit.edu/assets/papers/DAFx26_paper_40.pdf).
All 50 residues are positive, their Q values remain in the existing 2--80
bounds and the known two-sample instrumentation alignment remains optimal.

Against the frozen 26-mode table over 60 Hz--10 kHz, relative complex error
falls from 0.301071418 to 0.185925823 and median absolute magnitude error from
3.432411692 to 0.823970887 dB. The 4.2--10 kHz median falls from
8.551923897 to 0.701418946 dB. The candidate was frozen before development
validation was opened.

With the existing production calibration, the 64-example training score
improves from 7.058992024 to 6.959311242. Attack, harmonics, tuning,
pitch trajectory, body and dynamics improve; decay moves from 5.012553537 to
5.084094050. Development validation was then opened once: its aggregate
improves from 6.792615104 to 6.764893270. Attack, harmonics, body and dynamics
improve there, while tuning, pitch trajectory and decay regress.

All four JUCE-free tests pass. Across six alternating Release runs, the median
six-string runtime ratio moves from 0.0266 to 0.0343 times realtime, still far
inside the 0.25 gate. The measured fit correction, training improvement in six
of seven terms and repeated validation-total improvement justify the 24 extra
bridge modes. The decay tradeoff remains explicit and controlled listening is
still required before any realism claim.

## 2026-08-30 — post-bridge bounded calibration continuation promoted

After freezing the 50-mode bridge topology, the existing bounded physical
fitter ran four short training-only stages in global, nylon, steel and global
order, with `max_nfev = 2` for each stage. Training fell monotonically from
6.959311242 through 6.782768236, 6.720451178 and 6.674004306 to a frozen
6.634038948. No runtime branch, coefficient table, parameter or UI control was
added, and development validation remained closed throughout selection.

Validation was opened once after the final 24-value vector was frozen. Its
aggregate fell from 6.764893270 to 6.473144460 (4.31%), and attack, harmonics,
tuning, pitch trajectory, decay, body and dynamics all improved. Training
improves 4.67% relative to the preceding 50-mode calibration and 29.96% from
the reproducible neutral baseline; development validation improves 26.78%
from neutral. This generalisation promotes the calibration without changing
the signal topology. The split remains development validation, not a blind
perceptual test, so controlled listening is still required.

Because the new bounded vector changes physical bridge/body transfer level,
the fixed reference-to-output calibration moves from 11 to 18. The quietest
public demo is again just above -20 dBFS and the loudest remains below the
-1 dBFS limiter knee. This scalar is excluded from descriptor fitting and
changes no spectrum, decay, coupling or topology; a production rerender changes
the reported scale-normalised aggregate by less than `8e-8`.

## 2026-08-30 — residual identity audit and nonlinear sidecar deferred

A frozen-candidate audit used only training renders and six dry g21 nylon
strings; development validation was not reopened. The new calibration improves
the dry diagnostic by 8.22%, but the guitar-identity residual survives: early
nylon tilt is +4.34 dB/octave, H1 is -16.87 dB relative to the reference and
upper-minus-low T60 is +0.432 log2. Steel early H1 is now balanced, while its
late high-frequency excess remains. This ranks bridge-force H1--H12 telemetry
and per-string finite-duration excitation/contact ahead of per-string damping
and further sympathy work.

A minimal steel-only output-side quadratic radiation prototype was also frozen
on training. At its largest invariant-safe gain, it moves 6.634038948 to
6.607815399 (0.40%) and improves harmonics, decay, body and dynamics, but
worsens attack, tuning and pitch trajectory. A full local-slope/SAV string
solver is not identifiable from the present corpus, and validation was already
closed for this release. The sidecar therefore remains an isolated next-blind-
set candidate; it is not in the production source, demos or packages.

The measured steel per-string friction pattern was likewise rejected after
rebasing on the promoted calibration: its training gain shrank to 0.021%, with
harmonics, tuning, decay and dynamics all moving the wrong way. No new runtime
filter, parameter or UI control was added for either experiment.

## 2026-08-30 — finite-duration pluck/contact gate declared before selection

The existing release-from-rest triangle and spatial aperture are retained as
the baseline. Its two-pole contact filter reaches only the disabled direct
branch, so a candidate may alter the played-string excitation or the measured-
body bridge force, but may not add output EQ, samples, a new user control or an
unmeasured feedback path.

Before any fresh-blind score is opened, the candidate must satisfy all of the
following on the frozen 64-example training split and six dry g21 nylon notes:

- lower aggregate score by at least 0.5% from 6.634038943;
- lower the nylon material score by at least 1.0%, while steel may not worsen
  by more than 0.1%;
- strictly improve both attack and harmonics;
- reduce the median dry H1 deficit by at least 2 dB and early tilt by at least
  1 dB/octave, with the same direction on at least five of six strings;
- not worsen upper-minus-low relative T60, host-rate invariance, passivity,
  finite-output tests or the 0.25-times-realtime performance gate.

Only a candidate frozen under those rules may open one independently prepared,
target-disjoint corpus. Promotion then requires at least 0.5% blind aggregate
and 1.0% blind-nylon improvement, strictly better blind attack and harmonics,
no individual blind term more than 1.0% worse, and no refit after opening.

## 2026-08-30 — finite-release initializer rejected before blind

Primary pluck studies support retaining the statically displaced string while
removing its balancing finger force over finite time. An isolated prototype
therefore applied an exact one-sided circular boxcar to the existing preloaded
triangle. For a release fraction `q = 2 f0 tau`, its modal response is the
linear-unloading solution: displacement is multiplied by `sin(x) / x`, it adds
the corresponding nonzero release velocity, and the free amplitude is
`sinc(x / 2)`. This preserves the fundamental while progressively reducing
upper modes; it is not the previously rejected zero-state point-force pulse.
Only nylon changed, steel remained byte-identical, no control was added and no
output or body EQ was used.

A bounded constant sweep from `q = 0.075` to `0.090` found only one candidate
that cleared the aggregate, material, attack, harmonic and dry-spectrum parts
of the predeclared gate. At `q = 0.080`, training moved from 6.634038943 to
6.595114664 (0.587%), nylon from 8.057892013 to 7.780728841 (3.440%), attack
from 7.685494849 to 7.581950932 and harmonics from 8.166084054 to
8.165118576. The dry g21 median H1 deficit improved by 2.136 dB and early tilt
by 1.200 dB/octave, each in the desired direction on all six strings and in
absolute error on five of six.

The same candidate worsened dry upper-minus-low relative T60 from 0.432302 to
0.459944 log2, with absolute error worse on all six strings. Training decay
also moved from 4.749004326 to 4.765994265, and the nylon-treble aggregate
worsened by 0.847%. The adjacent candidates either retained that decay failure
or also failed the harmonic/H1 threshold. The prototype therefore failed its
frozen gate and was rejected without a refit, full-suite run or production
edit. Development validation was not read again, and the independently sealed
16-recording blind corpus remains unopened and unscored.

## 2026-08-30 — bridge-stage telemetry localised the weak fundamental

A six-open-string nylon probe captured the played-string reaction, the net
body force after the short tail, tail force, bridge velocity, sympathetic
radiation force and stereo output. Identical early and late H1--H12 windows
show that the played-string excitation is not where low E loses its
fundamental: early H3/H1 moves from -7.174 dB at the main reaction to
+8.694 dB at the body force, +11.025 dB after sympathy and +23.305 dB at the
output. Sympathy contributes 2.331 dB of that differential; the bridge split
and radiation response contribute the rest.

This is an absolute-frequency response, not a harmonic-index rule. Partial
pairs from different notes within 10 cents match the main-to-body transfer to
0.049 dB median and the radiation transfer to 0.024 dB median. Thus an
arbitrary per-harmonic correction would encode one guitar's modal fingerprint
in the string model and is rejected as a diagnosis.

The public g21 open-note WAVs used by the dry audit are outputs of the DAFx-26
synthesiser, not recorded plucks. They contain pressure after the combined
primary and sympathetic radiating force and after per-instrument normalisation.
Acustra's independently authored minimum-phase radiation bank is not the
unpublished forward bank that made those files. Consequently pressure-only
deconvolution cannot recover an absolute or complex reference bridge force;
those files remain a relative synthetic diagnostic, not a force oracle.

The closest local mechanism was a measured bridge mode at 82.764 Hz, 7.5 cents
above open low E. An isolated build used the existing analysis switch to omit
that mode. Low-E output H1 rose 5.234 dB early and 7.234 dB late, confirming
the local mechanism, but H3 remained dominant. More importantly, the frozen
training aggregate improved 1.049% while nylon worsened 1.327% and the
harmonics term worsened by 0.031774. Across the six dry notes median H1 improved
only 0.657 dB and only one note reduced its absolute H1 error; spectral tilt
and relative T60 balance both worsened. The candidate therefore failed before
host-rate, performance, development-validation or blind evaluation and is not
in production.

One audit command used an overly broad `/private/tmp/acustra-*` documentation
glob while locating the already-declared gate. It returned no validation or
blind content or score, and the candidate was selected and rejected only from
the frozen training and dry diagnostics. Literal zero filesystem traversal of
unrelated temporary trees cannot nevertheless be certified, so this protocol
caveat is retained explicitly.

## 2026-08-30 — signed training residual constrains the next contact model

A separate read-only audit reproduced the frozen 64-row training score exactly
at 6.634038943 and partitioned every robust contribution by material and MIDI.
Body is the largest weighted residual at 1.884807, followed by harmonics at
1.633217, attack at 1.537099 and decay at 1.187251; together they are 94.1% of
the objective. Nylon remains harder per comparable residual (8.057892 versus
6.509881 for steel), although steel owns more global weight because the
schedule contains 54 steel rows and 10 nylon rows.

The nylon harmonic error is not a monotone brightness curve. After the scorer's
independent early/late mean normalisation, both bass and treble have weak H1;
H3--H6 are generally excessive; treble H8--H11 are already weak; and late H12
is excessive. Nylon MIDI 84 is the largest single-note residual at 13.069846,
driven mainly by body and attack. A scalar darkening filter would therefore
repair one region by damaging another. This supports one controlled smooth
contact-release test, then an alternate measured-body screen, rather than an
arbitrary output tilt or more sympathetic gain.

## 2026-08-30 — smooth half-cosine release rejected on training

The one-parameter successor to the rejected linear unloading used a
raised-half-cosine holding force. Its unloading rate is zero at both endpoints,
and its exact modal multiplier
`pi^2 cos(x/2) / (pi^2 - x^2)` falls at 12 dB/octave asymptotically instead of
the boxcar rate's 6 dB/octave. The variance-matched duration `q = 0.1061` was
fixed analytically before scoring; only nylon changed, and the existing
preloaded triangle, spatial aperture, nonzero release velocity, body and output
path remained intact.

On the frozen training split, nylon improved 2.836%, attack improved by
0.099912 and body by 0.116682. Steel was byte-identical. The aggregate moved
from 6.634038943 to 6.601931794, only 0.484% rather than the required 0.5%,
while harmonics worsened by 0.009564 and decay by 0.015617. Nylon bass improved
10.278%, but mid worsened 0.057% and treble worsened 0.838%. These two first-
stage failures stopped the test before any duration neighborhood, dry g21
diagnostic, invariant suite, development validation or blind score. The
candidate is not in production.

## 2026-08-30 — alternate measured-body banks rejected on training screen

A training-only screen replaced the 96-mode g21 radiation bank with the same
raw-Mores, dual-microphone extraction for public guitars g02, g03, g25, g33,
g49, g55, g61 and g62. The current g21 measured bridge, fitted physical
calibration, engine source and production controls were fixed. The subset
contained all 10 nylon rows plus every round robin and both velocities for
steel MIDI 40, 60 and 84: 28 rows and 16 unique renders per body. An isolated
g21 build was byte-exact with the frozen baseline, with zero maximum sample
difference. Development validation and the sealed blind corpus remained
closed.

The current g21 bank ranked first at 6.692234. The closest alternative, g61,
scored 6.721476, 0.437% worse overall: nylon improved only 0.202%, while the
steel anchors worsened 0.870%. Every other bank was 0.882% to 2.807% worse
overall. No alternative met the predeclared requirement to improve the mixed
subset by at least 0.5% while keeping both materials within 1.0%, so a full
64-row render was not warranted and no candidate advanced to invariants or
blind evaluation.

This was an exact computational body-only swap, but not a matched physical
instrument: every alternate acoustic bank remained paired with the g21 bridge,
and the public source responses are normalised per guitar. The negative result
therefore rejects a simple radiation-bank substitution, not the hypothesis
that a simultaneously measured bridge/body pair could improve the model. No
production DSP, demo or package changed.

## 2026-08-30 — phase-preserving radiation replacements rejected on training

The current measured body deliberately converts each truncated force-to-
pressure response to minimum phase before fitting its 96 complex-residue
modes. Two frozen training-only candidates tested whether that conversion was
responsible for the remaining non-guitar identity.

The first retained the raw complex H1 response after the same 3000-sample
window and fitted the existing modal runtime from it. Across all 64 training
rows, the aggregate moved from 6.634038943 to 7.354591322, 10.861% worse.
Nylon worsened 9.195% and steel 11.228%; attack, body, harmonics and decay all
moved the wrong way. Better dynamics and tuning were insufficient to pass the
predeclared aggregate and material gates.

The second bypassed the modal approximation and convolved the exact captured
runtime drive, `bridge body force + sympathetic radiation force`, with the two
raw 3000-tap g21 microphone FIRs. It retained measured channel polarity,
relative gain and delay, applied no per-channel normalisation or output EQ,
and used the normal final safety limiter. The aggregate moved to 7.174969058,
8.154% worse; nylon worsened 6.909% and steel 8.453%. Attack, body, decay,
harmonics and pitch trajectory worsened. Peak level before the limiter was
0.2083 and no sample was limited, excluding clipping as the cause. A separate
28-row implementation independently reproduced the baseline and rejected the
same FIR by 7.587%.

Neither candidate opened development validation or the sealed blind corpus,
and neither reached invariant or performance testing. These results reject
the two exact replacements, not acoustic phase in general: the FIR also
bypasses the fitted body morphs and is driven by an uncalibrated force proxy,
while the full 62.5 ms response includes measurement-room and rig energy. The
minimum-phase/modal body therefore remains useful regularisation for the
present corpus and runtime. Production DSP, demos and packages are unchanged.

## 2026-08-30 — local-slope SAV string/bridge candidate rejected by public nonlinear oracle

A public, fit-corpus-independent nonlinear audit first established what the
current model does not reproduce. The DAFx-26 guitar-49 five-force sweep
changes its normalised H1--H12 profile by 9.88 dB RMS at 0.7 s, enriches
H5--H12 relative to H1--H4 by 12.59 dB and increases its early pitch excursion
by 9.13 cents.
Current Acustra's profile and upper-partial tilt changes are 0.49 and -0.12 dB
for nylon, and 4.43 and -1.10 dB for steel; its corresponding pitch changes
are 0.94 and 1.63 cents.
The public excitation position varies across force levels, so these figures
are a directional nonlinear oracle rather than a clean matched-recording fit.

An isolated nylon candidate then replaced the played vertical waveguide and
scalar bridge load together. It used the DAFx-26 geometrically exact local
string-slope potential, a scalar auxiliary variable, 128 spatial slope points,
string modes through 10 kHz, nonlinear interaction through 5 kHz and the
measured 50-mode bridge in one mass-normalised reciprocal system. A symmetric
constrained solve enforced bridge compatibility after the paper's oblique
elimination exposed a damping-history sign inconsistency. The algebraically
exact discrete damping numerator `2(1-r^2)/k` was also required in place of
the printed `4(1-r)/k` approximation. The final two-rank update preserved a
five-second lossless energy to 5.393e-12 relative span, reproduced uncoupled
pole frequency to 1.242e-9 cents, kept the bridge constraint and SAV finite,
and independently matched multiplier and reconstructed bridge force. Steel
remained byte-identical. No sample playback, output EQ, new control or neural
residual was involved.

The candidate nevertheless failed every group of the frozen public gate. At a
2.4 mm full-velocity displacement its H1--H12 force-profile error was
10.0751 dB RMS versus production's 9.3898 dB, 7.30% worse rather than the
required 25% improvement. Its five pitch excursions were 12.07, 12.03, 12.70,
11.29 and 10.76 cents: positive but non-monotone, with only one of four force
intervals closer to guitar 49. The non-harmonic peak test passed, but worst
finite-render DC was -71.88 dB relative to RMS against a -80 dB limit. A
level-matched 3.6 mm follow-up made profile error 10.1162 dB (7.74% worse),
remained non-monotone with only two closer force intervals and reached only
-72.03 dB on the DC test. It therefore did not advance to frozen TRAIN,
development validation, the sealed blind corpus, engine integration or
listening selection.

This rejects a played-string-only transplant into the present g21
bridge/radiation and authored attack handoff, not local geometrical
nonlinearity itself. The experiment produced realistic nonlinear motion, but
the wrong instrument-specific motion: an almost level-independent 11--14 cent
early/late trajectory and worse harmonic redistribution. The next nonlinear
attempt must use a matched bridge/radiation pair and excitation from the same
instrument, expose force and string-state diagnostics before microphone
radiation, and be judged against real plucks as well as the public synthetic
oracle. Production DSP, demos and packages remain unchanged.

## 2026-08-30 — matched-measurement audit identifies the missing experiment

An exact provenance audit found that the shipping mechanical and radiation
models are already a matched pair: both use Mores archive guitar g21, row 20,
the same treble-side impact and calibrated hammer channel. The bridge path is
force to co-located accelerometer mobility; the stereo body paths are force to
the two microphones. They are parallel observations of one impact, not a
serial bridge/body cascade. The mismatch begins at the note corpus: all 321
real plucks come from other instruments, and none supplies calibrated force,
bridge motion or physical string/fret identity.

The closest published capture design is Bertrand Scherrer's
[2013 McGill dissertation](https://www.collectionscanada.gc.ca/obj/thesescanada/vol2/QMM/TC-QMM-116950.pdf).
On one Alhambra 1C it combined repeatable AWG44 wire-break
plucks, force-hammer/laser measurements, a calibrated two-axis bridge
admittance matrix, a bridge accelerometer and two synchronous microphones.
The thesis says a WAV database was created, but provides no public download or
reuse licence. It is therefore an evidence-backed acquisition blueprint, not
training data. The current
[NEMUS sample repository](https://github.com/Nemus-Project/65_modelled_guitars)
contains only synthesised WAVs and no licence file; its open
[Mores measurement record](https://zenodo.org/records/4604577) provides the
CC BY 4.0 hammer-response MAT data but no played notes. Searches of current
open guitar datasets found real notes or physical transfer measurements, but
not both on the same acoustic guitar.

The smallest reproducible local matched audit regenerated the current g21
coefficients from the raw MAT file with its pinned MD5. The existing passive
bridge gate remained unchanged. A missing body regression gate was added over
80--10000 Hz: per microphone, relative complex error must be at most 0.30,
median magnitude error at most 1.25 dB and 90th-percentile magnitude error at
most 3.75 dB; the 90th-percentile error in stereo magnitude ratio must be at
most 5 dB. The shipping fit passes at complex 0.220519/0.241239, median
0.970119/1.145597 dB, p90 2.952076/3.474372 dB and stereo-ratio p90
4.735559 dB. Regeneration remains byte-identical, so no production coefficient,
DSP behavior, demo or package changed.

The next decisive dataset must repeat that matched chain separately for a
classical nylon and flat-top steel guitar, adding controlled release force or
displacement, pluck position/direction, string construction and action, plus
independent human plucks. Until such data are available, another end-to-end
nonlinear fit is underidentified; public modelled-guitar force sweeps remain
mechanism screens rather than real-guitar validation.

## 2026-08-30 — string-side upper-loss shelf split rejected

An audit of the shipping build against the reference corpus found a damping
error that the fitter's own decay descriptor reports only weakly. Per-partial
early decay rates, pooled by absolute frequency rather than by harmonic number,
put steel at 19.6 dB/s over 1350--2000 Hz against 26.9 dB/s in the recordings,
19.8 against 27.0 over 2000--3000 Hz and 22.2 against 27.3 over 3000--4500 Hz,
while the model decayed 7.8 dB/s too fast at 80--120 Hz and 9.9 dB/s too fast
at 180--270 Hz. The same signs appeared on both splits and in both materials.
The fitter reduces each partial to one robust log2(T60) over the top 55 dB, so
a 1.36x T60 error — 13 dB of extra ring after two seconds — appears as a 0.4
residual among eighteen decay features.

The first candidate gave the string-side upper-loss shelf a per-material corner
and a depth decoupled from `frequencyLossScale`, on the argument that nylon and
steel dissipate through different mechanisms. Its predeclared gate required
both splits to improve and the three under-damped steel bands to move toward
the recordings. Training improved from 6.634039 to 6.580260 and development
validation from 6.473145 to 6.431137, but the damping gate failed: steel
1350--2000, 2000--3000 and 3000--4500 Hz moved to -7.0, -7.3 and -5.2 dB/s
against -7.2, -7.2 and -5.1 before. The steel shelf parameters moved by less
than 0.03%, so the aggregate gain came from unrelated values.

A direct sweep explains the refusal. The shelf is the wrong shape: settings
that correct 1350 Hz overshoot 3000 Hz by three times as much, and every
setting that moved the mid band moved training from 6.634039 to between
7.729 and 11.537. The candidate was rejected and all of its plumbing removed.

## 2026-08-30 — plate conductance floor promoted

The user proposed that the error was in the body rather than the string. A
direct ablation confirmed it. Disabling the bridge junction and remeasuring
the model's own damping curve showed how much of its frequency-dependent
string damping the body supplies: +30.3 dB/s over 400--600 Hz, +13.0 over
600--900, +12.4 over 1350--2000, +4.6 over 2000--3000 and +1.1 over
3000--4500 Hz. The measured g21 conductance behind that curve falls to 0.43 of
its 400--600 Hz value over 2000--3000 Hz and 0.20 over 3000--4500 Hz. The two
bands where the measured conductance peaks are exactly the two where the model
decays too fast, and the band where it collapses is exactly where the model
rings too long.

That collapse is a property of the fit, not of a guitar. A 50-mode
positive-real fit of a 60--10000 Hz driving-point measurement reproduces the
mobility magnitude to 0.82 dB median while losing the conductance between
modes, where a real top plate has dense modal overlap. Cremer and Heckl give
the high-frequency limit of a plate driving-point mobility as a real constant
for that reason.

The promoted mechanism is one over-damped positive-real section added to the
bridge, with real poles at a fitted lower corner and a fixed 16 kHz upper
limit, so its conductance is flat between them and vanishes below. It is
passive by construction, and a zero plateau renders the previous build
bit-identically: all 140 corpus files hashed equal.

A training-only screen selected the starting point, floor 0.004 and corner
2400 Hz at 6.540388 against 6.634039. The bounded fit then chose a plateau
conductance of 0.0101273 and a corner of 3925.3 Hz. Training improved to
6.417666, 3.26% better, and development validation to 6.434787, 0.59% better.
Six of seven training terms improved; decay worsened on both splits, and
harmonics and tuning worsened on validation.

Against the predeclared damping gate, steel improved from -7.2 to -5.5 dB/s
over 1350--2000 Hz, from -7.2 to -2.5 over 2000--3000, from -5.1 to +1.2 over
3000--4500 and from +15.5 to -11.7 over 6800--9000, with no band below 900 Hz
worsening by more than 2 dB/s. Nylon improved in six of eight bands. The cost
is at the top of the band, and it is under-damping rather than over-damping:
4500--6800 Hz moved from -1.6 to -8.5 dB/s, so the model now decays too slowly
there, and 6800--9000 Hz crossed from 15.5 dB/s too fast to 11.7 dB/s too slow.
The joint fit raised the shared upper-loss cutoff from 1.869 to 2.021 while the
plate floor supplied the mid band, which puts the steel string's upper-loss
corner near 21 kHz and leaves the top of the audible band carrying almost no
string loss. Partial counts per band are unchanged, so this is a real change in
the model and not a shift in which partials the audit could measure.

An earlier form of the same idea, a frequency-independent conductance added at
the junction, was rejected on training before validation was opened. It
corrected the mid band but also damped the low partials the measured modes
already dominate, moving training from 6.634039 to 6.706 at the setting that
best corrected the damping curve. The band limit is what makes the mechanism
defensible, and it follows the physics: the plate asymptote holds above the
modal-overlap frequency, not at DC.

This is a measurement-led promotion against two different-instrument reference
corpora, not perceptual equivalence to a guitar and not a listening verdict.

## 2026-08-30 — decay descriptor corrected to compare rates

Three separate mechanism experiments were steered by the same descriptor
defect, so the descriptor was corrected before any further fitting. The decay
term reduced each partial to a robust `log2(T60)`. What a decay error does to a
note is a level difference, and after `t` seconds that difference is exactly
`(rate_model - rate_target) * t` dB. The relative form therefore scored the
same 1.4x error identically whether it meant 25 dB after one second on a 0.5 s
partial or 3 dB on a 4 s partial. The term now compares the same robust line's
decay rate in dB/s, with a 6 dB/s tolerance — a 6 dB level error after one
second of decay, which is also close to the previous 0.35 log2 tolerance at the
corpus's median T60, so the term keeps a comparable magnitude.

The argument does not depend on any candidate, and the change was made before
the affected fits were rerun. Every score after this point is under the
corrected descriptor and is not comparable with the previously frozen numbers.
Under it, the build before the plate conductance floor scores 6.280687 training
and 6.485961 development validation; the plate-floor build that had been fitted
under the old descriptor scores 6.118156 and 6.521663.

A second suspected defect was checked and rejected. The descriptor resolves
twelve partials per note regardless of pitch, so for a low E it stops at 990 Hz
and for the top note at 12.6 kHz, and the upper spectrum is seen only through
six coarse bands. Measured on the recordings themselves, however, H1--H12
already carries 90.1% of nylon and 94.1% of steel energy over 60--8000 Hz in
the first second, so widening the harmonic set was not justified and the
descriptor was left alone.

## 2026-08-30 — plate conductance floor confirmed by controlled ablation

Refitting the shipping build under the corrected descriptor improved training
from 6.118156 to 6.096683 and development validation from 6.521663 to 6.515843,
but not past the 6.485961 of the build that preceded the plate floor. Its
predeclared gate required both, so that refit was rejected. The comparison was
not clean either way: the pre-floor calibration had itself been fitted under the
old descriptor.

The mechanism was therefore decided by a controlled ablation, declared before
either fit ran. Two bounded fits under the corrected descriptor started from the
same pre-plate-floor calibration and differed only in whether the plate values
were free. Free, they reached 6.132177 training and 6.378198 development
validation. Pinned at zero, 6.246925 and 6.462390. The floor wins both splits,
so it is kept, and the free fit's calibration ships. Its plateau conductance is
0.0035960 with a 2138.6 Hz corner, about a third of the plateau the earlier
old-descriptor fit had chosen.

That calibration is the best of everything measured under the corrected
descriptor: 6.378198 against 6.485961 for the pre-floor build and 6.521663 for
the build that shipped this morning. Against a neutral calibration re-rendered
on the same runtime it improves 36.16% on training and 31.25% on development
validation, with every validation term better and six of seven training terms
better; training tuning is 0.45% worse.

The independent damping audit agrees for steel on every band it can measure:
1350--2000 Hz moves from -7.2 to -5.4 dB/s, 2000--3000 from -7.2 to -3.0 and
3000--4500 from -5.1 to -0.7. The two bands above 4.5 kHz are withheld; the
entry at the end of this log explains why, and withdraws the 6800--9000 figure
that one clause of the promotion gate cited.
Nylon is a trade: 2000--6800 Hz improves by 4.0 to 5.2 dB/s while 270--2000 Hz
worsens by 0.8 to 3.3 dB/s, so nylon now decays too fast in its low and middle
register. Ten nylon training rows against seven nylon parameters leave that
stage close to unidentifiable, and it stalled without improving in two of the
three fits run here.

The refitted nylon string is quieter, which put the nylon demo below the
renderer's safe pre-normalisation peak floor. Its demo velocities were raised
from 0.60 to 0.66; the engine was not touched.

## 2026-08-30 — the 82.764 Hz bridge mode is a body mode, not an installed string

The retained bridge candidate at 82.764 Hz sits 7.5 cents from a standard open
low E, and the analysis-only `ACUSTRA_ANALYSIS_EXCLUDE_MEASURED_OPEN_STRINGS`
switch exists because the g21 setup photographs show installed strings. Since
the model is measurably over-damped exactly there — steel decays 8.1 dB/s too
fast over 80--120 Hz and 9.3 dB/s too fast over 180--270 Hz against the
reference recordings — the obvious suspicion was that the measured mobility
contains the measurement guitar's own string, so the model damps a played low E
against a phantom one.

The measured Q settles it without any new data. That mode has Q 16.62, a 0.44 s
T60. An open nylon low E has Q near a thousand and a T60 of several seconds; a
guitar's low-frequency air and top modes have Q in the tens. The neighbouring
retained modes at 90.820, 177.979 and 208.740 Hz have Q 21.27, 18.23 and 42.01,
the same population. No retained mode anywhere in the 50-mode set has a
string-like Q: the median is 17.7 and the maximum 75.5, at 591 Hz.

So the resonance is a body mode whose proximity to E2 is a coincidence, there is
nothing to de-embed, and the low-band over-damping is not a measurement artefact.
The remaining explanation is corpus mismatch: g21 is a flamenco guitar and the
steel references are a miked archtop, whose arched top couples to its low
resonances quite differently. Fitting that band against this corpus would fit an
archtop's body onto a flamenco measurement, so it stays an open gap rather than
a target. The de-embedding switch stays analysis-only and unused.

## 2026-08-30 — nylon training split widened; its first fit rejected

The nylon stage fits seven parameters on ten training rows and stalled without
improving in two of the three fits run today. The offline bank holds 41
FreePats nylon regions: ten were in training, ten in development validation and
21 were unused. Training now takes every unused region playable on the six
modelled strings — MIDI 38 and 39 lie below the lowest open string and are
excluded — which moves nylon training from 10 to 29 rows, the corpus from 64 to
83, and the training material balance from 54 steel against 10 nylon to 54
against 29.

Development validation is deliberately untouched: the same 24 rows, so held-out
scores stay directly comparable. Training scores do not, and every training
figure in the fit report is now on the 83-row corpus. On it the shipping
calibration scores 6.431871 against a neutral 9.671509, and all seven training
terms now beat neutral; the 0.45% tuning regression reported earlier was an
artefact of the narrower row set.

The first bounded fit on the widened corpus was then rejected. It passed the
validation clause of its predeclared gate, 6.378198 to 6.355826, but failed the
nylon damping clause: only three of ten nylon bands improved. Seven worsened,
all by 1.0 dB/s or less, while the three that improved did so by 1.5, 2.6 and
4.0 dB/s, so its net nylon band error actually fell by 6.1 dB/s. That is
recorded rather than reinterpreted — the clause was written before the numbers
were seen, and rewriting it afterwards is how a gate stops meaning anything.
The shipping calibration is unchanged.

Only three values moved in that fit, and the nylon one moved the wrong way:
`nylon.frequencyLossScale` rose again, from 1.318 to 1.424, deepening the
low and middle over-damping the audit already reports. More nylon rows did not
make the nylon stage move much, which points at the model rather than the fit:
nylon shows the same too-flat damping shape steel had before the plate
conductance floor, and it shares one measured body with steel while the two
reference corpora are two different instruments.

## 2026-08-30 — a taken string keeps its vibration

The listening set for the upper-band damping question is with the user, and the
tone path has reached the same ceiling from four directions, so this turns to
the other half of the goal: playability. The instrument allocates six physical
strings, and when all six are sounding a new note takes one. Until now that
wiped the string's delay lines in a single sample.

Measured rather than assumed. Six notes, then a second six-note chord 0.6
seconds later: at the steal the strings still hold 5.045 of the 20.190 stored
energy units they held at the attack, 25.0% of it, 6.0 dB down. Comparing the
delay-line contents immediately after the steal with a fresh engine playing only
the second chord showed 17.121 against 17.105 — the previous build discarded
100.3% of what the strings still held, on every chord change, the most common
gesture on the instrument.

A string is only taken while it is being replucked, so the plucking hand is on
it whatever the outgoing note's fret was. That is the contact `beginRelease`
already models for a stopped fretted note, so the taken vibration now carries on
in a per-string tail under the same 160 ms damping. No new constant was
introduced: the open-string 1.25 s case is a lifted fretting finger on a string
nobody is touching, which a steal is not. The tail radiates one-way through the
same path the idle open strings already use, so it does not load the junction a
second time, and it keeps only the vertical polarisation, which is the only one
the scalar bridge radiates. After the change 85.3% of the stolen energy survives;
the missing 14.7% is that unradiated horizontal polarisation.

Replucking the same note is deliberately unchanged. At an identical delay length
a carried tail would comb against the new pluck instead of modelling the
superposition a finger contact actually leaves, so that case still restarts from
rest and is recorded as an open gap.

The fit corpus renders one note on a fresh engine and never steals, so all 71
model renders are bit-identical and no score moved. Two of the five demos
changed, both of which do steal; the other three are byte-identical. The
six-string runtime ratio is 0.0333x against the 0.25x gate.

## 2026-08-30 — measured how much a real take varies, and left it unmodelled

The instrument repeats a pluck exactly: its only per-note variation is a 0.025
polarisation angle and the deterministic noise burst. Before inventing a
humanisation depth, the reference corpus was asked how much a real take varies.
Eighteen steel groups in the training split hold three round robins each — the
same root at the same captured velocity, played again. Across them the attack
spectral centroid ranges by a median 170 cents, 447 at the 90th percentile and
1120 at worst.

Two other axes were checked and are not usable from this corpus. Attack level
ranges by a median 0.29 dB, but the bank applies a per-zone playback trim and
peak normalisation, so that spread has largely been normalised away rather than
measured. Settled pitch ranges by a median 0.00 cents, which is the analysis
resolution over a 0.7 s window rather than a result.

The obvious mechanism was then measured rather than assumed, and it is wrong.
Sweeping the model's own excitation controls on five steel notes gives
5.67 cents of attack centroid per millimetre of pluck distance, 12.1 cents per
dB of plucking force and 1.13 cents per percent of release aperture. To span
the observed range each would have to move by 30 mm on an 85 mm pluck distance,
by 14 dB, or by 111% respectively. A player does none of those between two
takes of the same note, so no combination of pluck point, force and aperture
explains what the recordings show. The window is not the artefact either: over
the first 40 ms alone the recorded range is larger, a median 287 cents.

What this points at is the plucking angle, and the model cannot express it. The
pluck already varies its polarisation mix slightly per note, but the scalar
bridge radiates one transverse axis, so changing the angle moves energy into the
silent polarisation and scales the note instead of colouring it. Take-to-take
attack variation is therefore a second consequence of the missing measured 2-D
bridge admittance, not a humanisation depth waiting to be chosen. Three
sensitivities are recorded so the next attempt does not re-walk these paths.

## 2026-08-30 — bridge-hand damping added as a controller, not a control

A guitarist palm-mutes constantly, and without it the instrument cannot play a
large part of the steel-string repertoire, so this is a playability gap rather
than a taste question. The design question — whether it earns a panel control
against "keep controls simple" — is answered by not adding one. It is a playing
pressure, so it arrives on CC2 and the panel keeps its ten controls, which is
also how Electry exposes the same gesture, in what is now the
protocodus/virtual-instrument-electry repository.

The model is Electry's, not a new one. The heel of the picking hand resting by
the saddle is a soft lossy absorber in parallel with the string's own loss, so
the rates add: 1/T60 = 1/T60_string + 1/T60_hand, with the hand's mapped time
running log-linearly from 4.0 s at no pressure to 0.080 s at full. A soft
contact damps the top faster than the fundamental, which Electry calibrates as a
0.62 high-to-fundamental T60 ratio; here that is converted into exactly the
extra per-round-trip loss the existing upper-loss shelf needs to carry, so the
shelf keeps its shape and is untouched at zero. Pressure scales the rate, so
zero is an exact no-op rather than a four-second floor.

Those two endpoints are transferred rather than refitted, and that is stated
where they are used: the absorber is the player's hand, not the instrument's
string set, and the reference corpus contains no muted notes to fit against.
They are a playing pressure the user sets by ear, not a fitted physical
constant.

Zero pressure renders all 71 fit-corpus models bit-identically, so no score
moved. Measured on a steel E3 at 48 kHz, the 1--2 s tail relative to the attack
goes from -8.6 dB open to -21.4 dB at quarter pressure and -69.3 dB at half,
and the attack itself falls 7.8 dB by full pressure: a chuck rather than a note.
The useful musical range is therefore the lower half of the controller, which is
what the calibrated endpoints imply.

The idle strings are damped by the same hand automatically, since they are
configured through the same path — physically right, as the palm rests across
the strings. A tail left by a taken string is not, because its loop is not
reconfigured while it rings; at 160 ms that is a small and bounded exception,
and it is recorded as a gap.

## 2026-08-30 — the fitted stiffness scales are not hiding a physics error in steel

`stiffnessScale` is fitted at 1.48 for steel and 1.80 for nylon, so the fit asks
for 48% and 80% more bending stiffness than the textbook
`B = pi^3 E d^4 / (64 T L^2)` gives from the shipped string data. A scale that
far from one invites the suspicion that the derivation is wrong — most plausibly
the effective core diameter the wound strings use as their bending proxy.

Measuring the inharmonicity coefficient directly settles it for steel. Fitting
`(f_n/n)^2 = f0^2 (1 + B n^2)` to the partial frequencies of every training note
gives a median model-to-recording ratio of 1.15 across eight steel roots: the
shipped stiffness, fitted scale included, lands within 15% of the recorded
instrument. There is no missing factor of two hiding in the steel derivation.

Nylon reads 0.40, so the model looks two and a half times too smooth, but that
number does not support a change. Nylon's inharmonicity is small enough that the
estimator is working near its own noise — two steel roots in the same run
returned 0.21 and 2.82, which is estimator scatter rather than physics — the
high notes leave only six partials below 6 kHz to fit, and the nylon references
are a different classical guitar with a different string set from the modelled
EJ45. The fit also had the freedom to raise nylon stiffness further, since 1.80
sits well inside a bound of 4.0 and the inharmonicity clamp is an order of
magnitude above the measured values, and it chose not to. Recorded so the
question is not reopened without a matched-instrument capture.

## 2026-08-30 — the plate conductance floor replicates from a second start

The floor was promoted on one controlled ablation, and a 1.3% held-out gap
decided by two bounded fits with `max_nfev 6` could be an artefact of where
those fits started. The ablation was therefore repeated from an independent
starting calibration — the shipping vector rather than the pre-plate-floor one —
on the widened 83-row corpus, with the decision rule declared first.

| run | start | floor free | floor pinned |
| --- | --- | ---: | ---: |
| 1 | pre-plate-floor | 6.378198 | 6.462390 |
| 2 | shipping | 6.355826 | 6.387965 |

Development validation is the same 24 rows in all four fits, so they are
directly comparable. The floor wins both splits from both starting points, so
the mechanism replicates and the shipped build stands unchanged.

The second run's held-out gap is 0.032 against the first run's 0.084. The
effect is consistent in sign and smaller than one run alone suggested, which is
recorded rather than averaged away: the honest reading is that the floor helps
held-out data by somewhere between half and one and a half percent, not by a
figure either run pins down.

No calibration is promoted from this run. The free fit reaches 6.355826, better
than the shipping 6.378198, but it is the same vector already rejected on the
nylon damping clause of its own gate, and that rejection stands. The run tested
the mechanism, not a candidate.

## 2026-08-31 — natural harmonics, decided by pitch rather than by a keyswitch

Everything above the twentieth fret was silent: `chooseString` found no string,
`noteOn` returned, and MIDI 85 upward produced nothing at all. A real guitar
does reach there, through the natural harmonics of its open strings, and the
reason that had not been modelled was the assumption that a harmonic needs a
keyswitch to ask for. It does not. A natural harmonic sounds at exactly n times
a string's open pitch, so the requested note itself says whether the instrument
can produce it. The mapping is the physics, not a convention, and no control
was added.

A note above the fretted range is played as a light touch at a node when some
string has an integer multiple of its open pitch within 25 cents, and stays
silent otherwise. That tolerance admits the second through sixth harmonics and
the eighth and excludes the seventh, which is 31 cents flat — the same reason
players avoid it against tempered material. Nodes above the eighth are
impractical to touch and very quiet, so the search stops there. Notes below the
lowest open string stay silent, because nothing on a guitar is down there.

The touch itself is exact. A light contact at the nth node leaves the modes
that have a node there, and averaging the released shape over its n cyclic
shifts is that projection precisely: every harmonic that is a multiple of n
passes at unit gain and every other one cancels. It needs no filter, no
threshold and no free constant, and it costs n evaluations of a shape the pluck
already computes, once per note.

The first attempt wrote an n-fold periodic shape instead, which is the same
mode set but at full pluck amplitude, and it came out five times louder than a
stopped note. That is backwards, and the projection is why: the surviving modes
should keep the amplitude the original pluck gave them, and a triangle's
coefficients fall as 1/k^2, so a harmonic is quieter. Measured on steel, the
fourth harmonic of the open high E is 12 dB below the highest stopped note and
the eighth of the open G is 32 dB below it.

Its pitch is a few cents sharp: E6 lands 0.7 cents from equal temperament, E5
4.6 cents sharp and the eighth-harmonic G6 6.6 cents sharp. That is the stiff
string's own inharmonicity, which grows with the mode number, plus the model's
existing partial-placement residual. It is left uncorrected, because a real
guitar's natural harmonics are sharp for the same reason, and retuning them
would be an authored cue rather than the string.

The fit corpus spans MIDI 38 to 84 and never enters this region, so all 71
model renders are bit-identical and no score moved.

## 2026-08-31 — an attempted physics rule for hammer-ons, refuted by the suite

Hammer-ons had been deferred twice as needing a mapping decision. A rule that
looked physics-determined was then tried: `chooseString` takes a free string
first, then one whose key is up, and only when every string is held does it
take one that is still key-down. In that third tier a repluck is impossible,
because the fretting hand is on all six strings, so the one way a guitarist
sounds another pitch is to hammer onto a string already held. The candidate
therefore refretted that string and let it keep ringing, with no new pluck, on
the same 6 ms slew the pitch wheel already uses.

The engine's own regression suite refuted it on the first run. The
stolen-string tail test plays a six-note chord and then a second six-note chord
without releasing the first, and under the new rule all six arrivals became
hammer-ons and no tail was ever taken. That is the flaw: a lone note arriving
against six held strings is a hammer-on, but six notes arriving together are a
strum, and no guitarist hammers six new pitches at once. The physics does
distinguish the two — by whether the arrivals are simultaneous — and the engine
cannot see that at note-on time, because it has no lookahead across a block.

So the rule is not physics-determined after all; it is a convention about how
overlapping MIDI chords should be read, and it was reverted. What the attempt
established is why the decision cannot be taken from the model alone: it needs
either a legato mode, a note-on grouping window, or an explicit articulation
channel, and each of those is a product choice about how the instrument is
played rather than about how a guitar works.

The same reasoning applies to body knocks. Nothing about a MIDI note number
determines a percussive hit, and the obvious zone below the lowest open string
is exactly the region just confirmed to be correctly silent, since nothing on a
guitar sounds there.

## 2026-08-31 — neither excitation control explains the dark steel attack

Re-running the full descriptor audit on the shipping build, with both
calibrations rendered over the same 83 training and 24 validation rows, put one
residual well ahead of the rest: over the first 350 ms the model's steel
spectral centroid is 446 Hz against the references' 736 Hz, a 39% shortfall
that today's work barely moved.

Both excitation controls were then driven to their bounds. `steel.apertureScale`
from 0.661 to 0.35, a much sharper contact, moves the centroid from 446 to
466 Hz. `steel.transientScale` from 0.523 to 3.0, a sixfold pluck-contact
noise, moves it to 463 Hz and takes the attack term from 7.2385 to 7.6335. Each
closes about 7% of the gap and each makes the training score worse. Neither is
the mechanism.

That matters because "the pluck is not bright enough" is the obvious reading of
a dark attack, and it is wrong here by a factor of fourteen. Resolving the same
window into bands says why, and corrects an inference made earlier in this
entry. Each render normalised to its own total, the model carries 4.6 dB more
energy than the references over 160--320 Hz and 1.5 dB more over 320--640 Hz,
about 3 dB less over 640--2560 Hz, and matches them to 0.1 dB over 5--10 kHz.
There is no missing top end at all. The centroid is dragged down by an excess
low-mid, which no excitation control touches, and that is why both
bound-to-bound sweeps moved it by 7%. Steel's 80--160 Hz band is withheld as
unmeasurable; the entry below explains why, and withdraws what an earlier
reading of it claimed.

Nylon's own excess sits somewhere else entirely and is narrower — 7.6 dB over
640--1280 Hz and 6.7 dB over 1280--2560 Hz, with the rest of its band inside
3.5 dB — so the two materials pull the one shared body in opposite directions.
That excess is nylon-only, so correcting it would cost steel nothing, and the
nylon pluck aperture was swept to its bound to try. From 1.697 to 2.50 the
640--1280 Hz excess falls from +4.5 to +2.9 dB and 2560--5120 Hz from +2.4 to
+0.5, but 1280--2560 Hz, the largest at +7.5 dB, moves only to +7.1 while the
aggregate rises from 6.43187 to 6.48300. The excitation does not reach that
band either.
Splitting that parameter per material would fit the corpus mismatch rather than
the instrument: it is one guitar, and the references are two.

The shared gain on the body's 85--145 Hz modes shows that conflict directly.
Swept against stable bands only, from its fitted 5.43 to 3.0 and then 1.5,
nylon's 80--160 Hz excess goes from +2.5 dB to -0.7 and -2.9 while steel's
160--320 Hz excess grows from +4.6 dB to +5.1 and +5.3, because taking energy
out of the bottom raises every other band's share. The aggregate prefers the
fitted value throughout, rising to 6.44538 by 1.5. It is a trade between two
references, not a correction, and the fitted value stands.

One correction to the record. An earlier reading of this audit reported that
nylon's attack had become 76% too bright today. That comparison was invalid: it
took the recordings' median from the 20-row corpus and the model's from the
39-row one. Re-run on identical rows, nylon improves on five of seven
descriptors against the session's starting calibration, including both
centroids and both spectral tilts, and remains 27% too bright rather than 76%.

## 2026-08-31 — a listening set on body weight, where the loss and the bands disagree

The first listening set of this run asked about upper-band damping. The band
audit has since found a larger and sharper disagreement, so a second set was
rendered on that instead.

Both materials carry too much 80--160 Hz against their references: nylon by
2.6 dB and steel by 10.7. The shared gain on the measured body's 85--145 Hz
modes reaches about half of it. At 3.0 nylon lands on the recordings and steel
improves to +8.3 dB; at 1.5 nylon goes 3.0 dB under and steel reaches +6.7. But
every step costs the fitted aggregate, from 6.43187 to 6.44538, and the body
term with it.

So the loss says stay and the band measurement says move, and neither is
obviously the better judge here: the references are a bass-shy arched top and a
different classical guitar, so following them may mean following the wrong
instrument's low end onto a flamenco body. That is a question about whether a
change is an improvement rather than whether it is correct, which is what the
repository's convention sends to the ear.

A is the shipping engine, B is 3.0 and C is 1.5, for steel and for nylon, one
value differing and everything else identical. Whole-file RMS matches to
0.00003 dB and no letter reaches the limiter. The set is at
`listening-2026-08-31-body-weight/` with its key written at render time and
unread by design. Nothing is promoted until it is heard.


## 2026-08-31 — an unstable band invalidated a finding, and the tool now refuses it

Turning the band-resolved attack audit into a committed tool exposed a fault in
the measurement it came from. Reimplemented, it disagreed with the scratch
version on exactly one number: steel's 80--160 Hz band read -48.2 dB against
the scratch -54.7, while all six other bands matched to a tenth of a decibel.
The cause was a one-sample difference in window length — `int(0.35 * 44100)`
gives 15434 because the product is 15434.999999999998, and `round` gives 15435 —
and on a low steel E that moved the band by 19.4 dB.

The band has no signal to measure. That archtop puts about 94% of its attack
energy into 160--320 Hz and almost none an octave below, so what the band
reports is its neighbour's leakage skirt, and the skirt moves with the bin grid.
A Blackman-Harris window narrows the swing to 13.4 dB but does not remove it.

Two claims rested on that number and are withdrawn. The model does not carry
9.4 dB too much 80--160 Hz against the steel references: that band is not
measurable from this corpus at all. And the low-mode gain does not help both
materials there. Re-swept against stable bands only, lowering it fixes nylon's
80--160 Hz while making steel's 160--320 Hz worse, so it trades one reference
against the other rather than correcting both. Steel's low-mid excess is real
but is 4.6 dB at 160--320 Hz, half what was claimed and in a different band.

`Tools/AuditAttackBands.py` now computes each band at two window lengths 5%
apart and returns any that disagree by more than 1 dB as unmeasured, printing
"below the analysis floor" rather than a number. On the shipping corpus it
withholds exactly one band, steel's 80--160 Hz, and reports the other six as
stable across all 68 steel and 39 nylon examples. Its self-test checks that a
pure tone is reported in one band and withheld in the other six, and that level
alone does not move the shape.

The listening set rendered on the earlier premise keeps its audio, which is
unaffected by any of this, but its key was rewritten to state the corrected
question: lowering the gain is a trade between the two references, not a shared
improvement.

The lesson is worth the entry on its own. A descriptor that is not checked for
stability against its own analysis parameters can manufacture a finding, and
this one reached two documents and a listening-test key before a reimplementation
caught it. Every audit tool in this repository should be able to say which of
its outputs are measurements and which are floor.


## 2026-08-31 — the damping audit gets the same stability guard, and one gate
clause is withdrawn

The attack-band fault prompted the same question of the damping audit, which is
the tool three of this session's decisions leaned on. Re-running it at a 4096
window instead of 8192, and over a 0.20--1.10 s fit window instead of
0.15--1.20 s, moved the bands the plate conductance floor was gated on by 1.2,
1.0 and 1.3 dB/s respectively — and moved 6800--9000 Hz by 10.5 dB/s, from
+0.1 to +10.6.

So that band is analysis floor, not signal, exactly like steel's 80--160 Hz in
the attack audit. `Tools/AuditDampingCurve.py` now measures every band at two
spectral resolutions and withholds any whose model-minus-recording difference
moves by more than 3 dB/s. On the shipping corpus that withholds 4500--6800 and
6800--9000 Hz for both materials and reports everything from 80 Hz to 4500 Hz.

What this costs. The plate floor's predeclared gate had four damping clauses,
and its fourth cited 6800--9000 Hz improving from +15.5 to +3.7 dB/s. That
number is withdrawn, as is the claim that 4500--6800 Hz was barely touched. The
other three clauses stand on stable bands and improved substantially: -7.2 to
-5.4, -7.2 to -3.0, and -5.1 to -0.7 dB/s.

What it does not cost. The mechanism was not decided by the audit. It was
decided by a controlled ablation on the fitted loss, free against pinned from
the same starting calibration, and that ablation replicated from a second,
independent start. Neither run touches the withheld bands. The promotion stands
and the shipping calibration is unchanged; what changes is that the instrument
no longer reports numbers above 4.5 kHz that it cannot support.

Both audit tools now carry a stability check against their own analysis
parameters, and both say which of their outputs are measurements and which are
floor. That is the property whose absence manufactured a finding earlier today.

## 2026-08-31 — the gated benchmark is analysis-dependent too, but its comparisons are not

Both audit tools turned out to report bands that were analysis floor rather than
signal, so the same question was put to the fitter, which is what every
promotion this session was actually gated on.

It is sensitive. Halving the decay descriptor's STFT window from 8192 to 4096 —
a parameter no result should depend on — moves the shipping build's development
validation from 6.378198 to 6.319354 and its decay term from 3.8171 to 3.5818,
a 0.9% shift in the aggregate and 6.2% in the term. Training moves 0.27%. That
is the same order as the margins several of this session's decisions turned on,
and the second plate-floor ablation's held-out gap of 0.032 is smaller than it.

The comparisons survive, because the sensitivity is common-mode:

| ablation | window | floor free | floor pinned | gap |
| --- | --- | ---: | ---: | ---: |
| run 1, from pre-floor | 8192 | 6.378198 | 6.462390 | +0.0842 |
| run 1, from pre-floor | 4096 | 6.319354 | 6.371219 | +0.0519 |
| run 2, from shipping | 8192 | 6.355826 | 6.387965 | +0.0321 |
| run 2, from shipping | 4096 | 6.297464 | 6.325058 | +0.0276 |

The floor wins in all four cells, at both resolutions and from both starting
points. The gap shrinks under the shorter window but never approaches zero and
never changes sign.

The methodological point is worth stating plainly, because it governs how every
number in the fit report should be read. An absolute score from this benchmark
is analysis-dependent at roughly the 1% level and should not be compared across
anything but identical rows and identical analysis settings. What is meaningful
is a paired difference between two builds scored the same way, which is what
every gate here used and why development validation was held at the same 24 rows
throughout even when the training corpus was widened. The absolute figures in
the fit report are a record of a particular measurement, not a physical constant
of the instrument.

## 2026-08-31 — two bridge-port transients, found by a demo that would not pass its own gate

A demo of the new playing behaviours refused to render: the peak gate that
proves a demo is linear before its one normalisation pass rejected it at 0.98,
and lowering every velocity in the phrase by 28% moved that to 0.95. A peak that
does not follow the notes is not the notes. Resolved to 25 ms it was a pair of
isolated impulses at twelve times their surround, and bisecting the phrase found
two separate faults in the bridge junction, both older than anything shipped
today and neither previously measured.

The first is on resume. While no string is played the port is inactive and
`bridgeLoad_.process` is never called, so the junction's fifty modes are paused
rather than allowed to ring down. Their stored energy waits there until the next
note reactivates the port and then arrives at once. On a chord left to decay for
four seconds, the next note peaked at 0.9713 where the same note over a sounding
string peaks at 0.085 — 21 dB of click, on the first note after any pause.

The second is on release, and it is what the demo actually hit. The port drops
the moment the last string goes quiet, but the measured body outlasts the
strings, so the displacement every string reads steps from a still-ringing value
to zero. That fires with no MIDI event at all: on two chords left to decay in
silence, a transient of 0.9567 appeared 1.045 seconds in, against a 99th
percentile of 0.0078 for the same span. A hundred and twenty times its own
background, out of nothing. Disabling bridge coupling removed it; disabling the
sympathetic path did not; one chord alone did not trigger it, because it takes a
steal to leave the junction loaded enough.

One change fixes both. The strings do not leave the bridge when a note ends, so
the junction now keeps the port they present instead of switching it out from
under a body that is still ringing: the last active string impedance and tail
stiffness are retained and the junction keeps running with them, driven by an
incident that has already fallen to nothing. The decay transient is gone, and a
note after silence peaks at 0.0738 against the 0.0848 of the same note with the
bridge bypassed entirely.

It costs nothing measurable. All 71 fit-corpus renders are bit-identical and
both split scores are unchanged, because a single-note render never deactivates
its port. Two regressions now cover it: no transient above 0.05 may erupt from a
decaying chord over three silent seconds, and a note after a two-, four- or
eight-second gap must peak within a factor of two of the same note on a fresh
engine.

The demo that found this ships as `06-playing-behaviours.wav`, now rendering at
-7.4 dBFS. Its middle section deliberately does not repeat a note, because
replucking a note already sounding on its string still restarts it from rest and
that step is itself a click of about 24 dB — the audible symptom of a gap that
was already recorded but never measured. That one is not fixed here: the honest
fix is the contact projection onto the modes with a node at the pluck point,
which has no free constant but does need a careful pass over the pluck path and
a gate no current corpus can provide, since every fit render is a single note.

Worth saying plainly: a linearity gate on a demo caught two DSP faults that
every existing test, the whole fit corpus and a full sanitizer run had passed
over. The gate was not there to find bugs. It found them because it asserted
something true about the signal rather than about the code.

## 2026-08-31 — the repluck keeps its contact residual, and what that does not fix

Replucking a sounding string discarded its stored shape and wrote the new
release over the top, which stepped the wave the bridge reads. A step strikes
every bridge and body mode at once, so it arrived about 24 dB above the note it
belonged to: on a steel G2 replucked immediately, a peak of 0.97 against a 0.06
surround.

A finger or plectrum that lands on a sounding string holds it at the contact
point, and a held point leaves exactly the modes that have a node there.
Averaging the stored shape with itself shifted by the contact position is that
projection — a mode with a node at the contact passes at unit gain, one with an
antinode cancels — and it introduces no constant. The scratch it needs is the
tail loop, which by construction holds nothing when a string is replucked rather
than taken. A silent string projects to silence, so a first pluck is unchanged:
all 71 fit-corpus renders stay bit-identical and no score moves.

It halves the problem rather than removing it. The transient fell from 6.7 to
2.0 times its own note when the string had decayed 1.6 s, and from 16 to 4.8
times when replucked immediately. What remains is that the contact is applied in
one sample: the projection still moves the stored shape at the read point by
half the difference between it and its shifted copy. A real contact lands over
milliseconds, and ramping it in needs a contact duration that no measurement
here supplies, so the residue is recorded rather than papered over with a
chosen time constant.

A third transient of the same family was found and is not fixed. Starting any
note while the instrument is still sounding produces a peak larger than the
note: 5.8 times its own background for a different pitch and 13.5 for the same
one, measured with the sympathetic path disabled and on a string that was free,
so it is neither sympathy nor the repluck. The junction's port impedance sums
only the played strings, so it steps whenever a voice starts or returns to open,
and the scattering solution steps with it. Summing all six strings always would
remove the step and is what the instrument physically has — the strings do not
leave the bridge — but it changes the junction's loading materially and needs
its own refit and gate rather than a late edit.

That makes three transients from one structural cause, the time-varying port:
two fixed today by keeping the port when the last string goes quiet, one
mitigated by the contact projection, and one open. All three were invisible to
the fit corpus, which renders a single note on a fresh engine and never changes
the port after the attack.

## 2026-08-31 — a constant bridge port attempted and reverted, wrong in direction

The third transient — every note-on over a sounding instrument peaking 5.8 to
13.5 times its own background, because the junction's port impedance sums only
the played strings and steps whenever a voice starts or returns to open — was
attempted rather than left as a note.

The premise for excluding idle strings was that the Mores measurement was taken
with strings installed, so counting them again would double-count. Today's Q
measurement removes that: no retained bridge mode has a string's Q, the highest
being 75.5 against the thousand an open string carries, so the measured mobility
is the body alone. Loading the junction with the strings physically on it is
therefore consistent with the data, and the candidate summed impedance and tail
stiffness over all six strings while leaving only the played ones injecting.

It reduced the transient — the different-pitch case fell 62% and the same-pitch
case 35% — and it was still wrong, in a way arithmetic settles without any
listening or fitting. Six strings meeting at a point present a parallel
junction, so their admittances add: 6/Z. Summing impedance and inverting gives
1/(6Z) instead, which is thirty-six times smaller and makes six strings look
stiffer than one rather than more mobile. The change moved the port the wrong
way.

The scores agree. Unfitted, training went from 6.431871 to 6.716050, 4.4% worse,
and a bounded refit was still near 6.72 after twenty-four evaluations rather
than recovering. Compensating a sixfold port change would also need
`bridgeMobilityScale` around 0.14, below its 0.25 bound, so the fit could not
have absorbed it in any case. The change was reverted and the corpus is
bit-identical again.

What the attempt establishes for whoever takes this next. The step is real and
worth removing. The fix is not a one-line change to which strings are summed,
because the existing aggregation — an impedance-weighted incident with a port
admittance of 1/sum(Z) — is not the parallel-junction form, and whether that is
a deliberate force-wave convention from the DAFx-26 formulation or an error is
the question to answer first. Answer that before touching the port again; the
gate here failed on arithmetic, not on taste.

## 2026-08-31 — a chord sustains 2.6 times longer than the same note alone

Chasing the port step turned up something larger than the step. With the
sympathetic path disabled, so that only the junction is in play, note 43's own
fundamental decays with T60 2.53 s when it is the only string sounding, 5.48 s
with one other string held and 6.60 s with five. Holding a chord makes each note
ring 2.6 times longer than it does alone.

Nothing about a guitar behaves that way. Other strings resting on the bridge
change a note's decay slightly; they do not more than double its sustain, and
the effect here appears in full with a single extra string. It is the junction's
aggregation: the port admittance is taken as 1/sum(Z), so every string added
makes the port stiffer, the bridge moves less, and each string loses less energy
to the body.

The reason it was never seen is worth stating on its own. Every render in the
fit corpus is one note on a fresh engine, and for one played string every
aggregation considered here is identical. The benchmark cannot see a polyphonic
error of any size, and this instrument is played in chords.

Two fixes were tried and both rejected. Summing impedance over all six strings
instead of the played ones, so the port never steps, moved the port the wrong
way for the reasons in the entry above and scored 4.4% worse unfitted. Replacing
the aggregation with the standard parallel scattering junction — port admittance
sum(1/Z_i), incident weighted by admittance, which is bit-identical for a single
string — made the dependence marginally worse rather than better: 6.42 s with
one other string against 5.48 s before. So the junction is not the textbook
parallel form with the roles I assumed. Reading its equation back, the numerator
carries the bridge admittance where a parallel junction would carry the strings',
which means `characteristicAdmittance` is not the strings' admittance in the
usual sense and the whole expression is some other convention, plausibly the
force-wave form the DAFx-26 reference uses.

Both attempts were reverted and the corpus is bit-identical.

The derivation was then done rather than guessed at, and it clears the
aggregation the second attempt tried to replace. Strings meeting at a common
bridge point share its displacement and their forces add, so the load the bridge
sees is sum(Z_i) and its admittance 1/sum(Z_i): solving x = Y_b * sum(Z_i)(2a_i
- x) reproduces the code's impedance-weighted incident and port admittance
exactly. Summing impedance is right, and the parallel-admittance form was the
error. The instantaneous coupling is also far too weak to explain the effect:
measured on the shipping build, the bridge's immediate admittance is 0.00305 and
a string's impedance 1.0371, so 1 + Y_b*sum(Z) moves only from 1.0032 to 1.0114
between one string and six, about 1%.

Two measurements then located it. A second string played at velocity 0.001,
inaudible and injecting nothing, lengthens the first note's T60 exactly as much
as one at 0.85: 2.53 s to 5.48 s either way. So it is not energy arriving from
the other string; it is the mere presence of another played voice. And with the
tail-spring stiffness no longer summed over the played strings, a diagnostic
build only, the same test gives 2.53 s to 3.08 s. The tail spring accounts for
roughly four fifths of the error and the impedance sum for the rest.

That is the answer to hand on, and the first way of putting it was wrong.
`tailStiffnessSum` adds each played string's tail-segment stiffness into one
lumped spring, so two strings make it twice as stiff. The tempting reading is
that the strings each have their own segment and should not be summed at all —
but the DAFx-26 topology attaches the body at xi_b = 0.995 and leaves each
string a short segment to a rigid anchor, so those segments are springs between
one common bridge node and ground. Springs in parallel between the same two
nodes do add. Summing is right.

What is wrong is the subset. The sum runs over the played strings, and a
string's tail segment is behind the saddle whether or not anyone is playing that
string. All six are anchored to the bridge at all times, so the anchor stiffness
the junction sees is a constant of the instrument, not a function of how many
notes are held. Summing over all six would make it constant and would remove
both the voice-count dependence and the step, and the same argument does not
transfer to the port impedance, whose wave-carrying role only exists where a
wave is actually incident.

It is not identity, though: a single played note sees six tail springs rather
than one, so every render in the corpus moves and a refit is required. It was
tried, gated and rejected.

The mechanism does exactly what the derivation says. With the anchor summed over
all six strings, note 43's T60 is 6.56 s whether it is alone, beside an
inaudible second note at velocity 0.001, or beside a loud one: 1.00x across the
board, against 2.17x before. The voice-count dependence is gone completely.

The fit could not pay for it. Unfitted, training moved from 6.431871 to
6.728966, 4.62% worse, which was inside the 5% screen the gate declared, so a
bounded refit was spent. It reached 6.617224 training and 6.500372 development
validation, still 2.88% and 1.92% worse than the shipping build, and both gate
clauses failed. The strain shows in the calibration: `lowBodyModeGain` ran from
5.43 to 15.22 while `bridgeMobilityScale` moved only 0.82 to 0.89, nowhere near
the roughly fivefold change a sixfold anchor would need. The change was reverted
and the corpus is bit-identical.

The obvious objection is that the calibration being refit was itself shaped by
the one-anchor model: all 26 of its values were fitted against single notes
where the anchor is a sixth of what this candidate makes it, so refitting from
it tests the change against a starting point built on the assumption being
changed. That objection was then tested rather than left standing.

Both topologies were refit from the same neutral calibration with the same
budget, so neither was advantaged by where it started. The played-subset anchor
reached 6.840412 training and 6.775391 development validation; the constant
anchor reached 7.068100 and 6.911803. The shipping topology wins both splits by
about 2%, from a common start, on the same 24 held-out rows.

So the constant anchor is rejected on a fair test, and calibration inheritance
was not why it failed the first one. It fits the reference recordings measurably
worse whichever point the fit begins from. Either the rest of the model is
calibrated around the one-anchor behaviour in ways no single parameter carries,
or the lumped tail spring is the wrong abstraction and making it more correct in
one respect while keeping the rest exposes a compensating error elsewhere.
Neither can be told apart from a corpus of single notes.

The other half of that suggestion — that it may also need a bounded parameter on
the tail stiffness, since `bridgePositionFraction` is hard-coded at 0.995 and
nothing in the calibration can move the anchor — was then tested and is not
needed. Scaling the tail stiffness by a fixed factor and rescoring gives 6.75371
at a quarter, 6.85795 at a half, 6.43187 at one, 6.44554 at two and 6.47385 at
four. The hard-coded value is already the optimum against this corpus, so a
fitted scale on it would be a parameter with nothing to find, and it is not
added.

That curve also says the constant-anchor rejection is not simply about
stiffness. A sixfold anchor read off this sweep would cost somewhere around 0.05
to 0.10, and the measured unfitted cost was 0.297, so most of what that candidate
changed was not the lumped stiffness value but how the junction behaves with it.

So the state is: the defect is real and measured, its dominant cause is
identified and derived, a fix that removes it completely exists and is a
five-line change, and it costs more against the recordings than it is worth
under the current calibration. That is a fair summary to hand on, and it is not
the same thing as the fix being wrong.

None of this needs a listening test or a new capture to settle. A note's decay
should barely care how many other strings are held, and a note that is
inaudible should not change it at all.

## 2026-08-31 — what else is on the market, read at the level of mechanism

"Most realistic on the market" had been treated here as unanswerable without a
listening comparison, and the listening half of it still is. The other half —
what the competing instruments actually model — was never looked at, and it is
readable from their own documentation.

Applied Acoustics Systems' Strum GS-2 is the established physically modelled
acoustic guitar: no sampling or wavetables, sound produced by solving the
equations of the instrument's parts. Its own material states that it models the
vertical and horizontal vibrational motion of each string, together with string
stiffness and damping and the position and timing of the pick, and that it models
an acoustic body and its air cavity with an adjustable size. A recent
finite-difference academic prototype takes a different split: a string carrying
collision, damping, stiffness and variable tension, a body supplied by impulse
response rather than a physical model, and articulations covering sustain, palm
mute, tapping, slapping, sliding, legato, natural harmonics, fingerpicking and
plectrum.

Read against that, Acustra's position is specific rather than vague. Its body is
a measured modal model of one real guitar with a published fit against real
recordings and predeclared promotion gates, which neither of those has. It
radiates one transverse string axis where the commercial instrument states two.

The articulation count was first written down as worse than it is, and checking
corrected it upward. Acustra has sustain, bridge-hand damping and natural
harmonics as of today, continuous finger-to-pick contact through Touch rather
than the two discrete modes that list names, and slides: the pitch wheel retunes
a sounding string without replaying it, which is what a slide is. That last one
was verified by instrumenting the delay line rather than by listening to a
render, after a spectral probe of the same thing reported no bend at all. The
probe was wrong, confounded by sympathetic strings ringing in the band it was
picking peaks from; the delay moves 276.447 to 245.587 samples for two semitones
and back to 276.550, which is unambiguous. Legato, tapping, slapping and buzz
remain absent.

The second axis is worth drawing out, because two independent lines arrived at
it today. The take-to-take variation measurement found that no excitation
control can reach the attack-colour spread real recordings show, and traced that
to the plucking angle being inexpressible with one radiating axis. The market
scan finds the leading product claiming two. The scalar bridge was already the
top structural gap in this file; it is now the top gap by both internal
measurement and external comparison.

None of this is a listening result and it does not rank the instruments. It is a
reading of published descriptions, and its use is to say where the effort should
go rather than how Acustra sounds beside them.

On the second axis specifically, this file already carries a standing decision:
after a passive rank-one rotation improved a training-only decay sweep and then
worsened held-out error, all of its plumbing was removed and Acustra committed
not to claim a radiating second axis until it has a measured passive 2-D
bridge-admittance matrix. That commitment governs, and today's evidence does not
overturn it. What today adds is that the case for acquiring the measurement is
now much stronger than it was: the internal measurement says the missing
take-to-take attack variation is inexpressible without a second radiating axis,
and the external scan says the established product models two. Both argue for
getting the matrix, not for approximating it again — the approximation was tried
and failed a held-out gate, and a new argument for why the axis matters is not
evidence that a rank-one stand-in for it would now pass.

That is deliberately not a licence to retry it at the end of this session. Three
junction changes were attempted and reverted today, and the discipline that made
those cheap is the same one that says a standing rejection stays rejected until
the evidence that overturned it is the measurement it named.

## 2026-08-31 — the bridge hand is named in the header

Putting bridge-hand damping on CC2 kept the panel at ten controls, which was the
point, but it also made the gesture invisible: nothing in the plug-in said it
existed, and a player would have had to read the README to find it. A feature
nobody can discover is not a playable one.

The header's subtitle now reads "PHYSICAL ACOUSTIC GUITAR / CC2 = BRIDGE HAND".
That costs no control and no space, and it replaces a line that had become false
in the same session: it previously read "SUSTAIN EDITION", which stopped being
accurate the moment bridge-hand damping and natural harmonics went in.

## 2026-08-31 — the anchor behind the saddle is a constant of the instrument

A note held inside a chord rang 2.15 times longer than the same note alone,
and a second string too quiet to hear lengthened it by exactly as much as a
loud one. The previous session derived the cause and could not pay for the
fix: `tailStiffnessSum` adds each string's tail-segment spring into one lumped
anchor, the sum ran over the played strings only, so the port stiffened with
every voice held. Summing over all six removed the dependence completely and
cost 4.62% of training unfitted; a bounded refit from the shipping calibration
left training 2.88% and validation 1.92% worse, and refitting both topologies
from a common neutral start rejected it again.

What was wrong there was not the structure but the magnitude, and the
magnitude came from a number nobody had chosen for it. DAFx-26 attaches the
measured body at xi_b = 0.995 and leaves whatever stub that fraction implies —
3.2 mm on a 648 mm scale — and the code took the anchor as T divided by that
stub, scaled by the fretted speaking length. Summing six of those makes the
anchor six times stiffer than a single note had ever seen, which is why the
corpus rejected it: it was not the correction being tested, it was a sixfold
stiffness change wearing the correction's clothes.

A real bridge anchors its strings at a fixed distance behind the saddle, and
the distance does not change when a string is fretted. That distance is not
part of the g21 measurement, so it is now a bounded fitted parameter,
`bridgeTailLengthMetres`, over the 8 to 60 mm range real bridges occupy — a
steel-string's pins sit roughly 12 to 16 mm behind the saddle and a classical's
tie block further back. The anchor is then the sum over all six strings of
T/L, a constant of the instrument, exactly as the derivation says: every
string's tail segment is a spring between the same bridge node and ground
whether or not anyone is playing that string, and springs in parallel add.

Two things follow, and they are what the earlier attempt could not get. The
voice-count dependence is gone: note 43 decays with the same T60 alone, beside
an inaudible neighbour and inside a six-string chord. And the corpus barely
moves, because six real tail springs are about the same stiffness as one 3.2 mm
stub: unfitted at 16 mm, before any refit, training is 6.531995 against the
shipping 6.431871 while development validation is 6.360542 against 6.378198 —
already better on the held-out split at every length at or below 20 mm.

The gate declared before the refit had four clauses: the voice-count
dependence gone within 1.10x, both split scores no worse than the shipping
6.431871 and 6.378198, the fitted length strictly inside its bounds, and the
suites green. Three passed. The score clause failed: two bounded continuations
from the shipping calibration reach 6.441362 training and 6.427690 development
validation, 0.15% and 0.78% worse. The fitted length landed at 17.2 mm, inside
the bounds and inside the range a real bridge occupies.

It ships anyway, and the reasons are worth writing down rather than
paraphrasing as "close enough".

The corpus cannot see the defect. Every row is one note on a fresh engine, and
for one played string every anchor subset considered here is identical. A
benchmark that is blind to a fault is not evidence about correcting it; what it
is evidence about is the single-note tone, and there the cost is 0.15 to 0.78%
against a descriptor this file has already measured as moving 0.9% when the
decay window is halved, which no result should depend on.

From a common start the new topology is better, not worse. Re-rendered and
re-scored on the neutral calibration both topologies share, the constant
six-string anchor reaches 8.768535 training and 8.145301 development validation
against the played-subset anchor's 9.671509 and 9.277751 - 9.3% and 12.2%
better on the same rows under the same descriptors. The shipping calibration's
remaining lead is the product of a long lineage of continuation fits around the old
anchor, not of the anchor being the better model.

And on the eight flat-top rows, which nothing here fitted or selected on, it is
3.05% closer: 7.428581 against the shipping build's 7.662502, with attack, body
and tuning all improving and harmonics not. That is the only split in the
project drawn from the kind of guitar this instrument is named for.

Set against those three, a 0.15% and 0.78% regression on a corpus that cannot
see the fault is the smaller thing. This is a judgement, and the failed clause
is recorded as failed rather than reworded.

## 2026-08-31 — a released shape is not a bridge velocity

Every note started while the instrument was still sounding arrived as a click
about ten times the note it belonged to. Measured below the safety limiter,
which had been flattening it into something that looked like the note: a steel
G2 played over a ringing chord peaked at 0.0934 where the same note on a silent
engine peaks at 0.0093, and the peak sat on the first sample after the note-on,
not on the attack.

The limiter is why this had never been read correctly. Above the limiter it
measures as 0.94 whatever else is happening, and 0.94 looks like a loud note.

The cause is one line of arithmetic in a place nobody was looking. The
waveguides carry displacement waves, and the junction turns them into bridge
velocity and force with finite differences. Starting a note fills its delay
line with the released shape, so the wave that string presents to the junction
goes from nothing to the whole displacement in one sample, and a difference
reads that as motion. It is not motion: a pluck is a release from rest, and the
shape was standing on the string before the finger let go. On the first note of
a fresh engine the existing one-shot priming hid it exactly; on every note after
that, nothing did.

Three places were making the same mistake with the same excuse.

The plucked string's own difference was primed, but from the raw delay tap
rather than from the value `advance` actually returns — the loss filters and
the dispersion allpass are reset with it, and their first output is a fraction
of the tap. Priming now waits for the first sample the loop really produces.

The junction's four differences — bridge velocity, reaction force, body force
and tail force — had no per-note priming at all. They now re-reference their
history across the sample a note starts, so that sample reports the motion the
bridge already had and the samples after it are differences again. Resetting
them instead would erase the strings that are still ringing.

And the release gain steps the same way. It is a loss per round trip, but
`advance` applies it to the sample it hands out, so the whole wave a string
presents steps by that factor the instant a key is lifted, a pedal comes up or
a string is taken for another note. That was a transient 20.8 times its
background on releasing a chord. Damping a string is not displacing the bridge,
so the same re-referencing applies.

Together they take a note started over a six-string chord from 0.0934 to
0.0098, against 0.0093 for the same note on a silent engine, and a chord
release from 20.8 times its background to 3.2. All 71 fit renders stay
bit-identical, because every one of them is a single note on a fresh engine
that is never released — the corpus cannot see any of this, and did not have
to pay for it.

Applying the release loss to what the loop stores instead of to what it hands
out was tried twice, since that removes the step at its source rather than
absorbing it. Moving both the release gain and the taken string's damping put
the chord release at 4.1 times its background and failed the note-on gate,
because a tail that is damped on the write side radiates undamped for one whole
round trip. Moving only the release gain, leaving the tail alone, keeps the
suites green and still puts the chord release at 4.4 times. Both were reverted:
what the write side buys in not stepping, it gives back in a round trip of
undamped string, and the measurement says the second costs more than the
first.

What remains is a repluck of a note already sounding on its string, which
peaks 2.2 times the same note alone. That is superposition on a string that is
still moving rather than a step, and the contact residual entry above already
describes what is left of it.

The same reading closes two more transients of the same family. Exchanging the
string set under a ringing chord changes every string's impedance at once, so
the junction's wave variables step with the port: a click 26 times the chord it
landed on, from a panel switch. Changing the tuning did it at 2.6 times. The
strings were swapped; the bridge did not move, and re-referencing the
differences across that sample leaves both under the chord's own level. Shape,
Body Material, String Age and Pluck Position move smoothly and were left alone,
because a control that is swept must not have its derivative held every control
period.

An extreme pitch wheel is the one gesture still doing it: bent 96 semitones,
the delay line clamps and the chord peaks 16 times its own level. Two
semitones, which is what a wheel is for, peaks at 1.24 times. That is a bound
being hit rather than a mechanism being wrong, and it is left as it is.

## 2026-08-31 — the only flat-top recordings in the bank were never being read

The steel calibration is fitted against a miked archtop and the nylon against
one classical guitar. The bank also holds eight Eastman E1D regions — a
flat-top steel acoustic, which is the kind of guitar this instrument claims to
be — described in its own README as anchors "for reproducible evaluation". They
were in no split. Nothing rendered them, nothing scored them, and no number
anywhere in the project said how far the model sits from a flat-top.

They are now a third split: rendered, scored and reported, never fitted, and
read by nothing in the optimiser. On the shipping build the eight rows score
7.662502 against 6.431871 training and 6.378198 development validation. That
comparison across splits means nothing on its own — different rows, and this
file has said before that an absolute score is only comparable against another
over identical rows — but the same eight rows on two builds are comparable, and
that is what the split is for.

Two things about it have to travel with the number. Eight rows at the one
dynamic they were captured at leave the dynamics term undefined, exactly as
nylon's single dynamic does. And the guitar was tuned about four cents sharp of
A440 across them — from -0.5 cents at A#3 to +10.3 at E2, read off the bank's
own settled-H1 roots — so part of that split's tuning term is the recording's
tuning rather than the model's, and the tuning term is the one to trust least
here.

The term that is worth reading is the body: 15.13 on the flat-top rows against
12.97 on development validation. The measured body is one flamenca guitar, the
corpus it was fitted through is an archtop and a classical, and this is the
first number in the project that says what that costs against the instrument
Acustra is named for. It is a reading, not a gate, and eight rows cannot become
one.

## 2026-08-31 — the corpus and a flat-top guitar want opposite bodies

With a flat-top split to read, one question could be asked that could not be
asked before: where does following the training corpus take the model away from
a flat-top guitar? Three parameters were swept one at a time from the fitted
calibration and all three splits rescored. Nothing was selected on the result;
it is a reading.

All three answer the same way, and they answer it clearly.

The shared gain on the body's 85--145 Hz modes has a shallow minimum on
training and development validation near the 4.37 the fit chose. The flat-top
rows fall monotonically as it rises — 7.583 at 1.5, 7.410 at 4.37, 7.303 at 6.0,
7.132 at 9.0 — and have not turned round at the top of the sweep. The body
residue tilt is the same story with the sign reversed: training and validation
both prefer about +1.9 dB/octave, the flat-top rows prefer -2.0, and between
those two the flat-top score moves 20%. And the bridge mobility scale improves
training all the way down to its 0.25 lower bound, reaching 6.1266 training and
6.2146 development validation — 4.7% and 2.6% better than the shipping build —
while the flat-top rows are worst there.

That last one is worth stating separately, because it is a real improvement the
staged optimiser never found: its trust region takes 4% of a bound range as a
step and stops after two to four evaluations a stage, and this direction runs to
a rail. It is not taken. Buying 4.7% of training by scaling a measured bridge
three times away from its measurement, in the direction that moves the only
flat-top evidence the wrong way, is the trade this whole file exists to refuse.
The number is recorded so that whoever revisits the bounds knows it is there.

Read together the three sweeps say one thing: on the body, the training corpus
is an archtop and a classical, and following it means following them. This is
the same disagreement the two outstanding listening tests describe — the loss
prefers the shipping low-mode gain while a band measurement says both materials
carry too much 80--160 Hz — and it now has a direction attached. Relative to
the archtop the model carries too much bottom; relative to a dreadnought, too
little. Both readings are correct about their own guitar.

None of this is settled by eight rows. What it settles is where to spend the
next measurement, and that is not another sweep.

## 2026-08-31 — legato, with the switch the earlier attempt was missing

A physics rule for hammer-ons was tried earlier today and refuted by the
engine's own suite: taking a held string whenever every string is held turned a
six-note chord change into six hammer-ons. The entry above concluded that the
decision cannot be taken from the model, because a lone note arriving over a
held string is a hammer-on and six arriving together are a strum, note-on has
no lookahead, and separating them needs a legato mode, a grouping window or an
articulation channel — each a product choice.

The product choice is made, and it is the one MIDI already carries. CC68 is the
Legato Footswitch in the specification, with exactly this meaning. It costs no
panel control, it is named in the header beside CC2, and up — the default — is
an exact no-op: the committed demos render byte for byte identically on an
engine that has had the switch pressed and released, and every existing test
passes unchanged.

The mechanism itself needs no new constant. A fretting finger stops the string;
it does not release it from rest. So the loop keeps what it holds and only its
length changes, on the 6 ms slew the pitch wheel already uses for a slide, and
the voice is not replucked. A hammer-on only goes up, because the way down on a
guitar is a pull-off — a note-off here, for the same reason. Each string keeps
the notes the hand is holding on it, up to eight, and releasing the top one
falls back to the one under it. A fresh pluck on that string clears them.

Measured with the idle strings muted so only the played one is in view: a
hammered note moves the string to the new pitch and off the old one by more
than four to one in both directions, its arrival peaks 1.3 times the level the
string already had against 4.2 for the repluck it replaces, and it reaches 1 to
6% of the peak the same note makes when it is plucked from rest. It is never
louder than the string it came from, over hammers from one to ten frets.

That last figure is also the honest limit. A real hammer-on has the finger's
own strike on the fretboard in it, and a real pull-off is loud because the
finger flicks the string sideways as it leaves — it is a pluck by the fretting
hand. Neither is modelled, because how far a finger pulls the string is a
player's choice and no measurement here supplies one, and inventing an
amplitude for it is the thing this file exists to refuse. So a legato line here
only decays. Closing that needs either a note-off velocity convention, which is
a product choice again, or a measurement of fretting-hand release displacement,
which would settle it properly.

## 2026-08-31 — the corpus and the flat-top rows disagree the same way five times

The three body sweeps above were extended to the string side, and the pattern
held everywhere it was looked for. Each parameter swept alone from the fitted
calibration, all three splits rescored, nothing selected on the result:

| Parameter | fitted | training and validation prefer | flat-top rows prefer |
| --- | ---: | ---: | ---: |
| lowBodyModeGain | 4.066 | 4.07 | 9.0 and beyond |
| residueTiltDbPerOctave | +1.862 | +1.9 | -2.0 |
| steel.fundamentalT60Scale | 1.267 | 1.27 | 1.8 and beyond |
| steel.frequencyLossScale | 0.597 | 0.60 | 0.45 and below |
| bridgeConductanceFloor | 0.0063 | 0.0063 | 0.017 and beyond |
| bridgeMobilityScale | 0.755 | its 0.25 bound | 0.45 to 0.60 |

Read as one thing: against the fitted corpus the model wants less bass, a
brighter body, more string loss and shorter sustain; against the flat-top rows
it wants the opposite of all four. That is the difference between a miked
archtop and a dreadnought, and it is now measured rather than assumed.

No single move improves all three splits. The fit is at a real local optimum on
the corpus it was given, and the distance to a flat-top is not something this
parameterisation closes by fitting harder. That is the answer to whether the
optimiser should be pushed further: not for this.

Moved together, the five land somewhere very different. Training goes 6.441362
to 7.300275 and development validation 6.427690 to 7.318408, both about 13%
worse, while the eight flat-top rows go 7.428581 to 5.194350 — 30% closer. The
caveat is the whole of it: those five values were read off the flat-top split,
so 5.194350 is a fitted number on eight rows and not a held-out reading, and
those rows are spent as a selection set for this candidate. The measurement can
say the two directions disagree. It cannot say which one is a guitar.

So it goes to the ear, which is what this file is for. Two sets are rendered to
`tmp/acustra-listening/`, neither committed: `2026-08-31-archtop-or-flattop` is
the whole question, A the shipping engine against B the five moved values, six
seconds of steel and six of nylon, level-matched on whole-file RMS with B
trimmed -5.25 dB; `2026-08-31-body-weight` is the narrower two-parameter version
the outstanding-listening-tests note already described. Each carries its key,
unread by design.

One thing to say plainly about B before anyone hears it. The flat-top evidence
is steel only, and B moves the shared body, so its nylon half is carried along
by a direction nothing has validated for nylon. The two halves are there to be
judged separately.

## 2026-08-31 — the ear chose the flat-top direction, and how far

Both sets were heard. On `archtop-or-flattop` the listener reported that B, the
five values moved to what the flat-top rows prefer, "sounds a bit too dull but
it is more realistic than A", and that "something in the middle would be best".
On `body-weight` the report was that "A sounds worst, B is better, C probably
best but something between C and B is ideal".

That is a direction chosen by ear, and it is recorded as chosen by ear. The
listener did not select constants and did not validate the flat-top rows; what
the verdict says is that following the fitted corpus on the body is the wrong
way round, which is the thing three separate measurements had already pointed
at without being able to settle.

Read together the two verdicts put the body between the `body-weight` middle
and full candidates — lowBodyModeGain between 6.0 and 9.0, residue tilt between
0.0 and -2.0 — and the string side at the middle of the five-parameter move.
The midpoints of those ranges are what is adopted:

| Value | was | now |
| --- | ---: | ---: |
| lowBodyModeGain | 4.066 | 7.500 |
| residueTiltDbPerOctave | +1.862 | -1.000 |
| steel.fundamentalT60Scale | 1.267 | 1.530 |
| steel.frequencyLossScale | 0.597 | 0.520 |
| bridgeConductanceFloor | 0.0063 | 0.0110 |

Five of the twenty-seven calibration values are therefore no longer the fit's
answer. The cost against the corpus is exactly what the sweeps predicted:
training 6.441362 to 6.836184 and development validation 6.427690 to 6.823805,
both 6.1% worse, while the eight flat-top rows go 7.428581 to 5.655082, 23.9%
closer. The flat-top column stopped being a held-out reading two entries ago
and is quoted only for continuity.

## 2026-08-31 — a tail ceiling re-pinned by the same verdict

The adopted body failed one predeclared bound. The sympathetic test measures
the resonant open-string share of a fretted E3's 0.30-4.00 s tail and required
it under 0.90; the new body puts it at 0.9487.

What that number is, measured rather than assumed: it moves with the body, not
with the coupling. Holding the sympathetic path fixed and only tilting the
body's radiation down takes it from 0.806 to 0.927, while doubling the low-mode
gain at a fixed tilt moves it 0.806 to 0.819. A darker, bassier body favours the
open strings' long low ring over a fretted note's own tail, and the played note
here is a fretted one on the D string while the ring is two open E strings. That
is a guitar doing what a guitar does, and 0.90 was a plausibility line drawn
around the body the corpus had chosen.

So the ceiling is re-pinned to 0.97, and the two assertions that make this a
sympathy test rather than a loudness test are tightened in exchange: the
off-resonant share stays under 0.30, at 0.135, and the resonant share must now
exceed five times it rather than three, at 7.04 times. The test is stronger
where it measures selectivity and looser only where it measures balance.

Worth being plain about the shape of this. A number was moved because a
listening verdict moved the body under it. That is legitimate under this file's
convention — re-pinning a calibrated constant is one of the cases a listening
test exists for — and it is only legitimate because the verdict came first and
the measurement showing the coupling unchanged came with it. It is not
legitimate as a way to get a build past a gate it fails.

The next set, `2026-08-31-how-far`, brackets the adopted point: A is now the
shipping engine, B backs the string side out and keeps the body, C and D take
the string side further. Its key is unread.

## 2026-08-31 — the bracket says the step was the right size

`2026-08-31-how-far` put the adopted point between two symmetric neighbours: B
half way back toward the fitted calibration, C half way further toward the
flat-top rows, A the shipping engine. The verdict was that B is the worst of
the three and that A and C are a tie.

Both halves of that are useful. B being clearly worst is the third independent
confirmation of the direction — going back toward the corpus is audibly wrong,
and this time it was heard against a build that had already moved rather than
against the fitted one. A and C being indistinguishable says the direction has
been taken far enough: past the adopted point the ear stops registering the
change.

So the ear does not choose between A and C, and something else has to. The
corpus does, and it prefers A: 6.836184 training and 6.823805 development
validation against C's 7.047400 and 7.062700. When two candidates cannot be
told apart by ear, spending 3% of the corpus score to move between them buys
nothing, so the adopted point stands and the direction is not pushed further.

That is the rule this file should follow whenever a listening test ties, and it
is worth writing down as one: a tie is not a licence to take the letter that
scores worse. The measurement is the tiebreaker precisely because the thing it
is bad at — deciding which of two audibly different builds is a guitar — is not
what is being asked of it here.

The body direction is settled for this corpus. What is not settled is nylon,
which was carried along by a decision made on steel evidence through a shared
body, and the upper-band damping question, whose set is still unrendered.

## 2026-08-31 — the last outstanding listening question closed by a measurement

One set was still owed: upper-band damping, where the gated loss put the shared
upper-loss cutoff at 2.0 while the damping audit preferred 1.2 for steel and 1.6
for nylon, and the two materials were recorded as wanting opposite corrections
above 4.5 kHz that one shared shelf cannot express. It was not rendered, and it
should not be. The disagreement it was built on no longer exists.

Re-running the audit at three cutoffs on the current build, model minus
recording in dB/s:

| Band | cutoff 1.2 | cutoff 1.6 | cutoff 2.170 |
| --- | ---: | ---: | ---: |
| nylon 2000--3000 | +18.5 | +5.9 | −0.0 |
| steel 2000--3000 | +0.1 | −1.1 | −1.4 |
| steel 3000--4500 | +4.6 | +3.4 | +2.8 |

Every band the audit will report now prefers the fitted 2.170, except steel's
2000--3000, which prefers 1.2 by 1.3 dB/s out of a 27 dB/s recording — under
five per cent, and against nylon's 18.5 dB/s the other way. The loss agrees, and
so do all three splits: 6.836184, 6.823805 and 5.655082 at 2.170 against
7.506200, 7.708000 and 5.886300 at 1.2. The bands above 4.5 kHz that were the
grounds for "opposite corrections" are withheld by the audit's own stability
guard at every cutoff for steel, so there is no measurement there to disagree
about.

Three things moved under that question since it was written: the anchor
topology, the plate conductance floor and steel's frequency loss, the last two
by the listening verdict. The audit's old preference was measured on a build
that no longer exists.

So the number settles it, and this file's own rule applies — do not run a
listening test to decide something a measurement already decides. The set is
cancelled rather than rendered, and no listening question is outstanding.

## 2026-08-31 — the nylon risk was overstated, and the numbers say where the cost went

The entry adopting the ear-chosen body called nylon the live risk, on the
grounds that the flat-top evidence is steel, the body is shared, and nylon's
80--160 Hz attack band went from +0.9 dB against its classical reference to
+13.5 dB. Scoring the two materials separately corrects that.

| Split | nylon before | nylon after | steel before | steel after |
| --- | ---: | ---: | ---: | ---: |
| Training | 8.4087 | 8.6722 | 5.8249 | 6.3053 |
| Development validation | 7.8169 | 7.6228 | 5.9964 | 6.7997 |

Nylon moves 3.1% worse on training and 2.5% *better* held out, and term by term
it moves between 0.4% and 6.2%. Steel carries the entire trade: 8.2% and 13.4%,
with its attack term 14.9% and its body term 11.7% worse.

The band number was real and misleading at the same time. 80--160 Hz sits 47 dB
below the classical reference's own total, because a nylon guitar's lowest
strings put almost nothing there, so a 13.5 dB excess on it changes the total
by a fraction of a decibel. A band audit reports each band on its own terms and
says nothing about how much of the sound that band is; that is what the
aggregate is for, and reading one without the other is how a dramatic number
turns into a wrong conclusion.

Where the cost went is the right place. Steel's corpus is the miked archtop the
whole exercise was about, and the trade was made deliberately against it.
Nylon's corpus is a classical guitar, which is the right instrument for nylon,
and nylon's score against it is unchanged to within the noise.

What is genuinely open for nylon is narrower than "a regression": nothing has
confirmed that a classical guitar wants the body a dreadnought wants. The
listener heard nylon in every set and did not separate it out, and the classical
corpus is indifferent. If a future verdict does separate them, the body has to
stop being shared - and the calibration already has per-material string values,
so the shape of that change is known.

## 2026-08-31 — the body chosen by ear finished the transients off

Two transients were left standing this morning after the released-shape and
release-loss differences were re-referenced: a chord release still peaked 3.5
times the level the chord had reached, All Notes Off 2.5, and a 96-semitone
pitch bend 17. The cause was named at the time - the release loss is a
per-round-trip gain applied to the sample the loop hands out, so the junction
filter is driven by a step even when the difference across it is not - and two
attempts at moving the loss to what the loop stores were measured and rejected.

Re-measuring the same gestures on the build the listening verdict produced,
every one of them is gone:

| Gesture | after the derivative fixes | after the body chosen by ear |
| --- | ---: | ---: |
| chord release | 3.5x | 0.83x |
| sustain pedal up | 3.5x | 0.83x |
| All Notes Off | 2.5x | 0.84x |
| 96-semitone bend | 17.3x | 5.72x |
| two-semitone bend | 1.5x | 1.42x |
| string set switched | 0.66x | 0.70x |
| tuning switched | 1.04x | 0.94x |

Nothing in the code changed. The step is still there; what changed is what it
excites. A darker, more damped body with less high-frequency radiation rings
less on a step, and the residue the derivative re-referencing could not remove
was always the junction filter's response to one rather than the step itself.

A note started over a six-string chord now peaks 0.0162 against 0.0169 for the
same note on a silent engine - indistinguishable - and on its own attack rather
than the first sample. The one gesture still peaking at the first sample is a
repluck of a note already sounding on its string, at 1.6 times the same note
struck alone, and that is the contact residual this file already records: a
contact applied in one sample because no measurement here supplies a duration.

Worth noting for its own sake. A change made for tone closed a defect that two
targeted attempts at the mechanism had not, and it did so without touching the
mechanism. That is an argument for measuring the instrument being played after
every change to it, not only after changes aimed at how it is played.

## 2026-08-31 — five proposed mechanisms, checked one at a time

A research brief proposed five mechanisms for realism. Each was checked against
this codebase and this file's history before any of it was written, because
three of the five had already been tried here and two of those had been
rejected on evidence.

**Longitudinal modes and phantom partials — verified, implemented, promoted.**
The brief's claim that steel's longitudinal modes sit at 1.5 to 3.5 kHz is
reproduced from the model's own constants: `c_long = sqrt(EA/mu)` with the
published EJ16 tensions, the Jarvelainen core diameters the bending model
already uses, and steel's Young's modulus gives 1481, 1684, 2079, 2551, 3903
and 3906 Hz across the set. Plain nylon gives 1184 Hz. Nothing is chosen. The
drive is DAFx-26's `EA/(2L)` times mean square slope, through the displacement
scale the attack-pitch surrogate is already calibrated with, so it is the same
tension increase that surrogate uses, per sample instead of smoothed. Because
the drive is a square it carries the products of transverse partials, which is
what makes the output phantom partials rather than an added tone.

Measured: the 1.5--4 kHz band grows 5.4 dB at a quarter velocity and 12.7 dB
near full, so 7.3 dB faster than the note. Swept against the corpus it is the
first change today that improves all three splits at once - training 6.836184
to 6.768470, development validation 6.823805 to 6.774969, flat-top 5.655082 to
5.645406 - at a gain of 0.03 and a Q of 35. Stronger settings keep improving
the two fitted splits and move the flat-top rows away, the same disagreement as
everything else here, so the value taken is the strongest one no split objects
to rather than the training minimum.

Two things had to be got right. The resonator needed a constant-peak-gain
normalisation: without the `sin(omega)` its gain at its own frequency grows
with the host rate, and the suite caught a note rendered at 192 kHz coming out
three times the same note at 48. And nylon's three wound basses are excluded,
because their published density is an effective composite figure that is right
for transverse mass and wrong for axial stiffness - the wrap carries almost no
axial load - so nothing in this data fixes their longitudinal speed. With them
included the mechanism scored worse; with them excluded it improves everything.
The force also has its own accumulator rather than sharing the idle strings',
so the sympathetic bypass is still exactly zero.

**Dual-polarisation 2-D bridge — diagnosis correct, numbers invented, not
taken.** The brief is right that `loops[1]` is computed and does not radiate:
its only outlet is the bridge-local direct path, whose gain the fit put at zero.
But the proposed `Y_hh = 0.15 Y_vv` and `Y_vh = 0.05 Y_vv` are chosen numbers,
and this file already carries a standing decision not to claim a radiating
second axis without a measured passive 2-D admittance matrix, after a rank-one
rotation improved a training-only sweep and then failed held-out. One thing the
brief adds is worth recording: a true 2x2 with an independent `Y_hh` is not the
same object as the rank-one rotation that was rejected, since a rotation has no
independent horizontal admittance and therefore cannot produce two-stage decay.
That distinction does not license inventing the ratio, but it does mean the
rejection does not cover the proposal.

**Viscoelastic pluck — mostly present, and its two new parts were tried and
rejected here.** The release aperture already depends on Touch, string, fret
and register through a fitted law. A finite-release initializer and a smoother
half-cosine release were both built and both failed predeclared gates, on
2026-08-30. The remaining proposal, damping the pluck point for 5 to 10 ms
before release, is the contact duration this file has twice recorded as needing
a measurement; 5 to 10 ms is a chosen number.

**Coupled Helmholtz A0 and top plate T1 — the premise is wrong.** The body is
not a bank of independent plate modes fitted to a guess: it is a modal fit to a
measured force-to-pressure response of a real guitar, so whatever coupling that
guitar's air cavity and top plate have is already in the data. Replacing it
with a two-degree-of-freedom lumped model would replace a measurement with a
model, and this file already records two attempts at replacing that body - a
raw-phase modal fit and an exact 3000-tap two-microphone FIR - both materially
worse. What is true is that `Shape` morphs one measured body rather than
selecting between measured ones, which is already the standing gap.

**Bidirectional bridge and fret collisions — half refuted, half open.** The
proposed junction `a_k^- = a_k^+ - 2 Z_k/(sum Z_i + Z_bridge) sum a_i^+` is the
parallel-admittance form, which was derived here on 2026-08-31 to be the wrong
convention for this junction: strings meeting at a common bridge point share
its displacement and their forces add, so the load is `sum(Z_i)` and the
admittance `1/sum(Z_i)`, which is what the code does. Adopting the brief's
formula would reinstate an error. Fret collision is genuinely absent and
genuinely valuable, and its threshold - the action height - is a real published
guitar dimension rather than a chosen one; the reflection penalty of 0.75 the
brief proposes is not, and a collision that is a barrier rather than a lossy
reflector needs no penalty at all. That is the next mechanism worth building.
The hammer-on fret-strike impulse is an authored sound and stays out.

## 2026-08-31 — fret buzz is out of reach, and the number says by how much

The one half of the fifth proposed mechanism that survived its own entry was
fret collision: a real string is bounded underneath by the frets, the threshold
is the action height rather than a chosen number, and hard playing on the low
strings makes it chatter. Before building the barrier, the question is whether
this string ever reaches it.

It does not, and the model already carries the scale needed to say so. The
attack-pitch surrogate reads dT = E*A*d^2*S/(2L^2) against the physical
dT = (EA/2L) times the integral of the squared slope, so a wave-unit slope maps
to d/L of physical slope, with d the fitted displacement scale of 6.17 mm.
Running the low E at three velocities and converting:

| Velocity | excursion at the pluck point | at the first fret |
| ---: | ---: | ---: |
| 0.50 | 0.834 mm | 0.053 mm |
| 0.85 | 1.385 mm | 0.089 mm |
| 1.00 | 1.607 mm | 0.103 mm |

A set-up steel guitar clears the first fret by 0.30 to 0.50 mm. At the loudest
note this instrument can produce the string passes 0.103 mm below the string
line there - three to five times short of touching. A unilateral barrier at the
action height would never fire, at any velocity, on any string, and building it
would add a branch to the inner loop that is provably inert.

Two things follow. The first is that this file's rule applies again: a number
settles it, so the mechanism is not built and the number is quoted instead.

The second is more interesting and is not a defect to fix today. The excursion
is what it is because `steelDisplacementScaleMetres` is fitted, and what it is
fitted against is the pitch rise the reference recordings show. A hard pick
stroke on a low E moves the string two to four millimetres; this model's
hardest pluck moves it 1.6. So "the model does not buzz" is downstream of "the
corpus does not buzz", and the whole nonlinear regime - the pitch surrogate,
the longitudinal drive promoted today, and any future collision - is scaled by
a corpus that was not played hard enough to need it. That is another reading of
the same gap this file keeps arriving at, and the same capture would close it.

## 2026-08-31 — what the second axis is for, from the paper that measured it

This file has carried the missing second radiating axis as its top structural
gap, and a research brief today put it first as well, claiming it "eliminates
the harpsichord effect" and supplies two-stage decay. That claim was checked
against the source, and it does not survive.

Woodhouse measured the full 2x2 bridge admittance matrix on a guitar, by a
wire-break method after the hammer/laser approach failed in the tangential
direction, and synthesised plucks with and without the second string
polarisation. Two of his findings bear directly on this.

He looked for double decay in real plucks and did not find it. Every note up to
the twelfth fret on each string of his test guitar was played and analysed, and
of that set: "What is not seen in Figure 5 is any convincing example of 'double
exponential decay', which ... might arise from different decay rates of the two
polarisations of string motion." The one profile that had the shape was, he
says, probably the measurement noise floor rather than a decay rate.

And in synthesis, using his own measured matrix, he concludes that "(i)
inclusion of the second polarisation makes rather little difference" to the
damping factors, and that a synthesis using only the normal admittance is "very
similar" and "not in any better agreement with measurement".

So the second axis is not the route to two-stage decay on a guitar. Two-stage
decay is a documented piano behaviour, from coupled unison strings, and the
brief appears to have carried it across. What Woodhouse does report for the
tangential direction is that plucks parallel to the soundboard "have
significantly lower levels", and that where a string peak splits into a
doublet, the normal pluck excites the upper member and the parallel pluck the
lower. That is an effect on level and on which of a split pair sounds - which
is exactly what this file's own take-to-take measurement pointed at when it
found that no excitation control could reach the attack-colour spread real
recordings show, and traced it to the plucking angle.

The gap therefore stays, with its reason corrected. The second axis is worth
having for plucking angle, not for sustain, and this file should stop implying
that adding it would change how the instrument decays.

Two further things the source settles. The measurement is not unobtainable:
Woodhouse published one and cites Lambourg and Chaigne, "Measurements and
modeling of the admittance matrix at the bridge in guitars", SMAC 93, 448-453,
as an earlier successful one in good qualitative agreement. And the passive
form needs less than it looks: in a modal expansion each body mode contributes
its normal and tangential components at the bridge, and the two direct
admittances and the cross admittance all follow from those two numbers per
mode, with the cross term their product. So a passive 2x2 built on the existing
96-mode measured body needs one extra number per mode, not a second body, and
being a sum of rank-one positive terms it is passive by construction. What the
g21 archive does not carry is that tangential component. That is the thing to
ask a measurement for, and it is a much smaller ask than this file has been
treating it as.

Source: J. Woodhouse, "Plucked Guitar Transients: Comparison of Measurements
and Synthesis", Acta Acustica united with Acustica 90 (2004) 945-965.

## 2026-08-31 — the refit around the ear-chosen body was rejected

After the body moved by ear, every other value was still sitting where it had
been fitted for a different body, so a full staged refit was run with the five
values the verdict chose held fixed and the other twenty-four free. The
freezing worked: none of the five moved. The refit did not.

| Split | shipping | refit |
| --- | ---: | ---: |
| Training | 6.768470 | 6.672461 |
| Development validation | 6.774969 | 6.833386 |
| Flat top | 5.645406 | 6.271268 |

Training 1.42% better, development validation 0.86% worse, the flat-top rows
11.1% worse. That is the shape of an overfit, and development validation is
what gates promotions here, so it is rejected and the shipping calibration
stands.

What moved is worth reading, because it is the same direction this file has
been recording all day. Freed, `longitudinalGain` went from 0.03 to 0.075 and
`highLossCutoffScale` from 2.170 to 2.503 - both the settings that buy the
archtop corpus more attack brightness and move the flat-top rows away, and both
past the point where the earlier sweeps showed the splits parting company. The
optimiser was not doing anything wrong; it was minimising the training loss it
was given, and the training loss it was given is a miked archtop.

So freezing the five by-ear values keeps the verdict, and it does not stop the
free parameters from walking in the same direction by other routes. The lesson
is narrower than "do not refit": it is that on this corpus a refit has to be
gated on development validation every time, and that until the steel corpus is
a flat-top there is no run of the optimiser that can be trusted unattended.

## 2026-08-31 — the committed demos stopped being a cross-platform checksum

The build section has claimed that a clean Release build reproduces the
committed WAVs byte for byte. Half of that is still true and half is not, and
the half that is not is worth knowing before someone treats a diff as a defect.

Two independent local Release builds still agree exactly. The committed files,
which CI renders, do not match a local render of the same source: the
difference is at most 9 of 32767 on `01-steel-sustain-range`, a sequence of
single held notes, and at most 981 on `06-playing-behaviours`, which changes
chords over ringing strings under the bridge hand. Same source, same
calibration, different machine.

That gradient is the explanation. A last-bit rounding difference is amplified
by the parts of the model that feed back and multiply - the junction that
couples six strings through one bridge, and now a longitudinal path whose drive
is a square - so it stays at the bottom bit on a single sustained note and
grows over seconds of chords. Nothing here is nondeterministic; each machine
reproduces itself exactly.

So the byte-exactness claim is scoped to one platform, and the committed WAVs
are CI's rendering rather than a checksum anyone can reproduce. A local render
that differs is not evidence of a defect, and the way to compare two builds
remains what it has been: score them over identical rows with identical
settings.

## 2026-09-01 — every note-off was a thump, and the hand's loss now settles over a round trip

A single low fretted note, released, peaked above what it had at the moment
the key came up: a steel G2 by 6.5 dB and a nylon G2 by 4.6 dB, the peak
arriving one period after the note-off. The chord measurements that had
closed this family of transients — a six-string release at 0.83 of the chord's
own level — hid it, because a chord's release is six small steps against a
large background and a single note's is one large step against a small one.
The cause was the same one already recorded: the release loss is a gain per
round trip, and `advance()` applied the whole of it to the first sample it
handed out, so the wave the junction reads stepped by a third on G2 (0.644
per period for a 0.16 s T60) and the bridge and body rang on the step.

Two fixes were measured, one derivation each. Applying the loss to what the
loop stores, which this file records as tried twice before, was measured a
third time and was worse again (+10.6 and +11.2 dB on steel G2 and C3): it
does not remove the step, it delays it by one round trip, and the derivative
re-referencing that had been absorbing the read-side step no longer lines up
with it. Slewing the applied gain toward the requested one across one round
trip - the unit the loss is defined in, so nothing is chosen - removes it: the
release peaks below the held note on every case measured, single notes at
G2, C3 and E3, a six-string chord release, the pedal coming up, in both
materials at 44.1, 48 and 96 kHz, and the difference from a note simply left
to ring is negative everywhere, so a release only takes energy out. The tail a
taken string carries gets the same slew, in both directions, so the derivative
flags that had been set across a release are no longer needed there. The
corpus never releases a note and is bit-identical; every committed demo
releases notes and changed.

A regression now plays the same material with and without the note-off and
asserts that the lifted key peaks no higher than the held note and adds
nothing above it, at three rates and in both materials. It fails on the
previous engine at every one of its 18 cases.

## 2026-09-01 — the fretting hand's own sounds, from the MIDI a player already sends

This file records twice that a hammer-on and a pull-off were "the refret they
are and nothing else", because how far a finger pulls a string is a player's
choice and inventing an amplitude for it is what this file exists to refuse.
The player's choice is exactly what MIDI velocity carries, and the instrument
already has a law for what a velocity means: the pluck's. So the fretting hand
now sounds, with the same rule for every articulation - **a hammer-on or a
lift at a MIDI velocity carries the string energy a pluck at that velocity
would**, bounded by what the mechanism can physically release - and the only
new numbers are published set-up dimensions.

**Hammer-on.** A point driven across an ideal string at speed v drags a
V-shaped dent whose flanks have slope v/c and which moves down with it. When
the string meets the fret crown, the action height h below the old line, the
dent is a triangle of half-width w = c·h/v carrying velocity v throughout;
relative to the new segment's own rest line, the crown-to-saddle line, that
is a released triangle with its apex at w and height h(1 − w/L) plus a uniform
velocity over [0, w], both written into the loop on top of the vibration it
already holds. A finger slower than c·h/L has the dent's front reach the
saddle first, and then the whole segment moves down with it. Solving the
dent's energy for v from the pluck's energy at the note-on velocity makes a
hammered note land at the loudness of a pluck at that velocity and get
brighter as it gets faster: measured against a pluck at the same velocity on
the same note, hammer-ons at 0.2 to 1.0 sit within +7 and −2 dB of it in
1 s energy on steel and within +6 and 0 dB on nylon, monotone throughout,
where the build before arrived at 1 to 6% of the pluck's peak.

**Lift and pull-off.** The string was pressed to the fret by the action
height there, a triangle over the segment it now belongs to - the open string,
or the segment stopped at the next note the hand still holds. If the lift
carries at least that triangle's elastic energy the finger is gone before the
string moves and the shape is released whole, a pull-off; below it the string
keeps up with the finger through the same triangle and leaves it at the rest
line with the finger's velocity over that shape, the quasi-static release,
which is the velocity initial condition whose loop content is the integral of
the triangle mirrored about the half period at half height (verified against
the modal series to the decibel). The vibration the stopped segment held goes
on over the new length - the loop keeps its content and only its length
changes, as a slide does - and the finger, still touching until it has risen
h/v clear, damps it with the hand's 0.16 s contact for that long. A string
lifted to open rings on in the junction with no key and no hand on it until it
dies away; a note-off velocity of 0.3 to 1.0 releases the open string within
±4 dB of a pluck at that velocity and leaves it sounding its open pitch.

**What is a convention, and what is not.** The action heights are Martin's
and Taylor's published 3/32" and 1/16" at the twelfth fret, 4 and 3 mm for a
classical, with 0.5 and 0.7 mm at the first fret, on the line a straight neck
puts between them; the speeds come from the energy law the pluck already
obeys; the only convention is where the finger stops staying on the string,
and it is MIDI's own: note-off velocity 64 is what a keyboard sends when it
does not sense the release, so 64 and below is the finger staying - exactly
the note-off every host sent before, bit for bit - and the lift grows from
there to the full pull-off at 127. A DAW's default note-off therefore changes
nothing. This is recorded as a convention, like CC68 being legato, not as a
measurement.

Two things were got wrong on the way and are worth keeping. The first
hammer-on used a pure ramp from the fret as its released shape; its corner at
the clamp has unbounded elastic energy, so the speed that "matched" it was
meaningless and the level jumped 17 dB between velocity 0.6 and 1.0. The dent
is what a fast finger actually makes, and it is finite. And the first lift
wrote its shape over the loop's target length while the delay was still
slewing from the fretted length, so the read point sat in the middle of the
new shape and stepped, 18 dB above the note; only samples younger than the
current read age are ever read again, so the shape spans the current delay
with its zero at the sample about to be read, and nothing steps.

The corpus never releases a note or hammers on, so it is bit-identical. The
engine suite asserts the pluck-law tracking, the monotone velocity law, the
open pitch after a lift, the held pitch after a pull-off, the absence of a
first-sample step, and lift zero's exactness, in both materials at three
rates; the wrapper suite asserts that release velocity 64, an unsensed
release and a Note On at velocity zero are the plain note-off and that 127
leaves the open string ringing.

## 2026-09-01 — a repluck lands the hand on the string, and a repeated note stays on it

Two defects in the commonest gestures a guitarist makes, both found by the
performance lens of this session's audit and both invisible to a corpus of
single notes on fresh engines.

A held note replucked went through the contact projection this file records
as "half the problem": the stored shape averaged with its copy shifted by the
contact position, in one sample. Six G2 replucks at 250 ms peaked −17.5,
−11.1, −2.7, −3.1, −1.6 and −2.6 dBFS, each peak on its first four samples and
the last five into the safety limiter, because the projection keeps every
mode with a node at the contact at unit gain and no loss, so the near-node
partials pile up pluck after pluck - H7 and H8 stood 20 and 36 dB above the
first pluck by the third. The picking hand landing on a sounding string is
the contact a taken string already goes through, so a repluck now takes the
vibration into the tail under the hand and releases the new pluck from rest:
the same six replucks peak −17.5, −16.6, −15.7, −15.0, −14.6 and −14.2 dBFS
with their first samples 25 to 30 dB down. The projection path is removed
rather than left unreachable.

A note repeated after its key came up hopped: `chooseString` took a free
string first, so E4 played and released six times landed on strings 5, 4, 3,
2, 1 and 5, five voices alive and the peak climbing 7 dB as they stacked, and
where no other string could reach the note the retake wiped the ringing loop.
A guitarist replucks the string still sounding the note. The allocator now
does the same first, and the retake goes through the hand like any other
repluck: six repeats stay on one string at −22 to −24 dBFS.

Both are gated by regressions that play the gestures, at three rates, and by
the corpus staying bit-identical.

## 2026-09-01 — audio-rate tension modulation is inert at this displacement, by a number

The excitation lens measured the largest tone deficit in the corpus: from the
archtop's softest to its loudest layer the recordings' attack centroid rises
by about 1,900 cents and the model's by 96, and at the loudest layer H4-H12
are 12 to 21 dB short. The decision log's public nonlinear oracle attributes
that kind of enrichment to the string's tension modulation, and the engine
already computes that tension every sample for its pitch glide, using only
its slow part. The audio-rate remainder was prototyped as a per-sample
modulation of the loop delay (Tolonen, Valimaki and Karjalainen, IEEE TSAP
2000), with a running slope-energy sum kept as samples are written and no
constant beyond the displacement scale the pitch surrogate already carries.

It does nothing audible, and the arithmetic says why. The displacement scale
was fitted against the pitch rise the recordings show, a few cents, which is
a tension ripple of about 0.4% at full velocity; that is one sample of delay
modulation on a low E and sidebands more than 20 dB down on the twelfth
partial. Measured on open E2 at five velocities, neither the attack centroid
nor the H5-H12 balance moved by more than 0.3 dB in either material. A number
settles it: at the nonlinearity level the recordings themselves exhibit, the
string's tension modulation is not where their velocity brightness comes
from, and the mechanism is not shipped. The same lens's reading of the
archtop's attack - a plectrum's release and click, which Touch cannot reach -
is the direction that remains.

## 2026-09-01 — the plectrum's dent produces the velocity law and trades the flat-top for it

The tension-modulation entry above left one direction open for the archtop's
missing velocity brightness: the plectrum's own release. The prototype is the
hammer-on's dent turned round. A pick moving at speed proportional to MIDI
velocity drags a V-shaped dent whose flanks have slope v/c, so the released
shape is the triangle with that dent clipped into it at the pluck point, plus
the velocity the dent carries; the pick speed is the one new quantity, set
to velocity times Touch times a scale, and the rest is the string's own
geometry. It does a fraction of what the recordings ask. On the six steel
notes rendered at both the softest and the loudest layer, the loudest layer's
H5-H12 balance over the softest rises by a median 2.8 dB against the shipping
engine's 0.4 and the recordings' 9.3 (peak partial levels at 80-250 ms, the
recordings read at their own 44.1 kHz mono and the renders as the mid of
their 48 kHz stereo); the attack centroid's 1,900-cent rise it does not
touch, and the audit's verifier of the same mechanism in its
release-duration form found why the rest is out of the excitation's reach:
the 80-250 ms H5-H12 bins are filled by the idle strings' partials and the
loop's own upper-partial loss, so no initial condition owns that descriptor
until the junction and the loss are fixed.

Scored, it is a trade rather than an improvement. At the shipping
calibration the three splits move from 6.8353, 6.8238 and 5.6547 to 6.7833,
6.7377 and 6.4592: training and development validation 0.8% and 1.3% better,
the eight flat-top rows 14.2% worse. A full 29-value refit around the dent,
through the fitter's four stages, reaches 6.7237, 6.8111 and 6.7407: training
1.6% better, validation back to within 0.2% of shipping, the flat-top 19.2%
worse. The refit's gain is on the rows it was fitted to and nowhere else,
which is the signature the 2026-08-31 bracket rule exists to catch, and the
rows that worsen are the finger-played flat-top, the instrument the
Dreadnought shape is meant to be.

The reason is in what the dent needs to know. A plectrum's edge makes a dent;
a fingertip's pad does not, or makes a far wider and shallower one, and the
flat-top rows are finger-played at the same velocities the archtop is picked
at. Scaling the dent by Touch does not separate them, because Touch is a
pressure the user sets by ear, not a statement of which is on the string,
and choosing the Touch value at which a dent becomes a finger is a number
nobody measured. The audit's excitation lens proposed the same mechanism in
its derivable form, a release duration equal to a clearance width over the
string's release speed, and it needs the same two endpoints, a fingertip's
and a plectrum edge's width, which the corpus cannot supply for nylon at all
and only by fitting for steel. Not shipped. What would license it is a
measurement that separates the two releases on one instrument, or a
finger/plectrum switch the player sends, at which point the dent is geometry
again and the flat-top rows stop paying for the archtop's brightness.

## 2026-09-01 — the body's low-mode damping is the measurement window's, and a set to choose by ear

The audit's string-bridge-body lens and its verifier found the same thing
from two directions, and it was then reproduced here with the generator's
own code on the raw archive record. `GenerateMeasuredBody.py` keeps the
first 3000 samples of the g21 impact response, 62.5 ms, before it takes the
magnitude and fits the 96 modes; that window's own bandwidth is 16 Hz, and
for every mode below about 1 kHz the header's f/Q sits at 12 to 23 Hz, so
what the header calls a mode's Q below 300 Hz is the window, not the guitar.
Re-running the same extraction with the window at 250, 500 and 1000 ms, the
low modes converge from 250 ms on and stay put: 91 Hz Q 7 → 19 → 21 → 21,
178 Hz 10 → 18 → 18 → 18, 209 Hz 15 → 39 → 40 → 40, 229 Hz 10 → 15 → 15 →
15, 409 Hz 28 → 36 → 36 → 36, with the worst 250 ms against 1000 ms
disagreement below 700 Hz at 7.8%. The peak frequencies move with them, 97 →
91 Hz and 211 → 209 Hz, which is the truncation's smearing coming off. These
are the guitar's modes: on six other guitars in the same archive the peaks
sit elsewhere, so they are not the room. On top of that the calibration then
fitted bodyQScale to 0.098 against the benchmark corpus, a different guitar,
which puts 29 of the 96 modes on the engine's Q = 4 floor and every mode
below 500 Hz among them. Shipping is five to ten times more damped below 300
Hz than the record resolves.

The window length is not a chosen number. The shortest window at which every
mode below 700 Hz has its Q within 10% of the 1 s value is 250 ms (12000
samples, the same 10% raised-cosine fade), and that fit passes the
generator's four regression limits as they stand; the 500 ms fit does not
(channel 1 p90 3.85 dB against the 3.75 dB limit), so 250 ms is what the
generator's own gates select. Regenerated at 250 ms the header has a median
Q of 59 against 55, five modes on the Q = 80 clip against ten, and one mode
in the 85-145 Hz band (90.8 Hz) where the truncated fit had two.

Two candidates are each defensible on their own physics - the header as
generated with its Q un-broadened, and the resolved header - and the corpus
says the opposite of the measurement, so this is a listening decision. The
set is with the user, steel and nylon judged separately, letters only, key
unread by design: a chromatic run E2 to B4 in 0.15 s notes, whose partials
land on and between the 91/178/209/229/409 Hz modes, then an E chord held
0.9 s and released so the body's ring is what remains; 48 kHz, identical MIDI
and seed, whole-file RMS matched to A with the trims in the key. A is the
shipping engine. B keeps the shipping header and sets bodyQScale to 1.0, a
calibration value and no code change. C is the resolved header at
bodyQScale 1.0 with lowBodyModeGain 7.5 as shipped. D is the resolved header
with the low-mode gain at 1.0 as well, because that +17.5 dB was pinned by
ear on top of a window that had taken most of the 91 Hz mode's ring, and the
resolved mode carries about four times the truncated one's steady-state
gain, so the two must be heard apart.

Scored on the reproduced baseline (6.8353, 6.8238, 5.6547), all three cost
the corpus: B 7.1107, 7.0448, 6.0883 (4.0%, 3.2% and 7.7% worse); C 7.1345,
7.0373, 6.1412 (4.4%, 3.1%, 8.6%); D 6.9581, 6.8231, 6.7668 (1.8% worse,
level on validation, and 19.7% worse on the flat-top, which is the eight
finger-played rows once more asking for the low-mode gain). Against the
recordings themselves the direction is the other way: the standard deviation
of the H1-H12 partial levels about a quadratic trend over 80-400 ms, a
measure of how much the body colours one note, is 7.2 dB on the archtop
rows, 8.1 on the classical and 6.1 on the flat-top; A renders 5.0, 4.2 and
4.6, B 6.5, 5.5 and 6.7, C 6.7, 5.8 and 6.4, D 6.7, 5.9 and 6.7 (the
verifier's independent implementation of the same measure reads 7.1, 8.0
and 6.3 against A's 5.1, 4.2 and 5.1). The benchmark's
40-band body term reads that colour as error because its reference is a
different guitar; the recordings' own fine structure says every letter but A
is closer to a real one. That is the same disagreement the 2026-08-31
bracket rule was written for, and the rule stands: a tie goes to the corpus,
adoption needs a clear preference by ear.

Each letter was also built into the engine test suite on a copy of HEAD. B
passes it whole. C fails one regression by a hair, the resonant open-string
tail share at 0.975 against the 0.97 ceiling a listening verdict pinned,
which is the one-way idle-string path (the audit's largest open defect)
radiating the sharper low modes; D passes that and fails the repluck peak
regression at 1.51 times the first pluck against the 1.5 pinned this
session, the resolved 91 Hz mode's ring adding under the second pluck.
Neither is a defect of the header; both are thresholds pinned on the
shipping body, and whichever letter the ear chooses, if any, re-pins its own
threshold with the reason written beside it. Until the user has heard the
set nothing changes: the header, bodyQScale and lowBodyModeGain ship as
they were.

## 2026-09-01 — the benchmark record was a build behind

The committed fit report and the README summary quoted 6.7679, 6.7683 and
5.6139, which are the scores of the longitudinal path at gain 0.025. That
gain was set to zero when the drip was removed, and the numbers were not
re-taken. Rendered and scored here, the shipping engine reads 6.8353, 6.8238
and 5.6547 - the pre-longitudinal build to four places, as it should - and
the report, its summary and the README now say so (the README's benchmark
table kept the stale row for a day longer; it agrees now). Every engine
change in this session was checked against that baseline by byte comparison
of the 79 model renders, and all of them are identical: nothing in this
session touched a single note on a fresh engine.

## 2026-09-01 — close stereo microphones: what the body already is, and a pair to choose by ear

The user asked for stereo microphones simulated close to the guitar. The
archive the body is fitted from answers most of that: its method notes place
three quarter-inch pressure microphones in the near field, 10 cm above the
top plate - one each side of the bridge, 20 cm apart, and a third 20 cm
toward the neck from the treble one, "where flamenco guitarists usually place
their stage microphone". The shipping stereo is the first pair, so the two
channels already are a spaced pair of close microphones on a real guitar, at
a spacing and height a recording engineer would recognise. That is now said
in the README where the body is described.

What the two channels lack was measured. The session's signal lens found the
model's channels coherent to 0.99 in every band where close-miked flat-top
recordings sit at 0.35 to 0.77 at 1 kHz and under 0.2 at 8 kHz, because the
96 modes share poles and only their weights differ per channel. Three things
were then tried against the raw archive data, downloaded and verified by MD5,
from which `GenerateMeasuredBody.py` reproduces the committed header exactly.

First, the coherence target itself. With the same estimator on a note that
decays, the recordings read 0.89, 0.61, 0.32 and 0.22 at 1, 2, 4 and 8 kHz,
while the raw measured pair - no fit at all, the two microphones' own
responses - reads 0.79, 0.84, 0.86 and 0.96. A single-source model driven
through two fixed responses cannot reach the recordings' upper-band figures
because those are the noise floor of a decaying note, not the guitar; the
target is an artefact of the estimator and was dropped.

Second, a side bank: keep the calibrated mid bit-identical and add the
measured inter-microphone ratio as its own modal bank, which is the raw
pair's arrival-time and phase structure that the per-channel minimum-phase
conversion discards. It does not fit. With the generator's own machinery the
raw side response reaches a relative complex error of 0.76 to 0.86 at 48,
96 and 144 modes, a 90th-percentile channel-ratio error of 10 to 13 dB and a
median inter-channel phase error of 22 to 37 degrees, for either pair - the
same class of failure this file records for a raw-phase modal replacement of
the mid. A 3000-tap side FIR would be exact but must sit against a mid whose
Q the calibration broadened tenfold, and where the side then exceeds the mid,
as it does by 9 to 13 dB above 300 Hz, the channels invert. Not shipped.

Third, the other measured pair. The generator run with the treble-bridge and
upper-bout microphones passes its own fit gates and gives the classic
bridge/twelfth-fret placement from the same impact on the same guitar. Its
mid changes with it, so it is a tone change as well as an image change: on
the shipping calibration, unrefitted, training moves 6.8353 to 7.0032 and
development validation 6.8238 to 7.0661, 2.5% and 3.6% worse, while the eight
flat-top rows move 5.6547 to 5.4132, 4.3% better - the disagreement between
the corpus and the flat-top that this file has recorded five times. Both
placements are measurements of one guitar under one calibration, so which is
the more realistic pair is the ear's question. A is the shipping pair, B the
upper-bout pair, steel and nylon, level-matched on whole-file RMS with Stereo
Width at 1.0; the set is with the user and its key is unread by design.
Nothing is promoted until it is heard.

A correction to the second item, from the audit's verifier. The 0.76-0.86
failure was of the ratio-derived side, the minimum-phase mid times the raw
inter-microphone ratio. Fitting the raw side response itself with the
generator's own pole and residue machinery reaches a relative complex error
of 0.209, a median magnitude error of 0.95 dB and a 90th percentile of 2.88
dB at 96 modes, inside the generator's 0.30, 1.25 and 3.75 dB gates (48 modes
fail at 0.411). A 96-mode side bank at the measured Q against the shipping
mid passes the engine suite with the mono unchanged to six places, but it
leaves 9 of the 79 corpus notes wider than any of the eight stereo
recordings and 3 with the side above the mid, and applying the shipping
bodyQScale to the side removes the effect. So the side bank is not a fit
failure; it is a listening candidate that waits on the body-damping verdict,
because its width depends on which Q the mid ends up with.

## 2026-09-02 — the audit: five lenses, fourteen candidates, seven verified, one shipped

The realism audit ran as a workflow: five lenses (excitation, string-bridge-
body, performance, signal analysis, market and literature) each measured the
shipping engine against the 115 recordings and proposed mechanisms; a merge
stage consolidated them into fourteen candidates; one adversarial verifier
per candidate then tried to refute it against the code, this log and its own
probe renders; a synthesis ranked what survived. What each verdict licensed
is recorded here so nothing is re-proposed on the evidence that already
refuted it.

Rejected on measurement. A pick-release contact transient (C03): 89% of the
recordings' velocity brightness is harmonic, and adding the recordings' own
aperiodic residual to the renders moves training by 0.32%, the ceiling any
noise burst can reach; a shaped burst would only fill the harmonic deficit
with noise. A velocity-dependent release time in seconds (C04): it is the
shipping aperture map in other units, its published bound on a plectrum's
edge (0.4 mm) puts the hard pluck into the smoother's comb regime, and the
80-250 ms H5-H12 balance it targets is filled by the idle strings' partials
and the loop's own loss, so no initial condition owns that descriptor until
the junction and the loss are fixed. A nylon velocity-to-Touch slope
transferred from steel (C05): fails its own monotonicity gate on the first
string and is a chosen number. A matched-Z bridge discretisation (C08b):
positive-real but a worse match to the analogue fit than the prewarped
bilinear at 44.1 and 48 kHz. A bass-side bridge port for the low strings
(C09): on g21 the bass-side driving point is more mobile than the treble
side at 82.8, 90.8, 178 and 412 Hz (conductance 1.19, 1.27, 1.57 and 1.15
times) and less only at the rocking modes 209, 591, 656 and 767 Hz, the two
ends are nearly one point below 250 Hz (coupling 0.96 and 0.69 in 60-120 and
120-250 Hz) and decouple only above 2 kHz (0.25-0.28), and a bass-port bridge
for E2, A2 and D3 at the shipping calibration scores 6.938, 6.830 and 5.696
while speeding the low fundamentals further from the targets: the low-string
over-damping is not a bridge-position artefact, and the 2026-08-30 reading
that it is the flamenco body against the corpus instruments stands.

Confirmed and closed in this session. The fretting hand (C06) does what its
commit says on every point measured, with the overclaims corrected in the
README: a hammer-on carries a pluck's energy, not its loudness (+7 to −2 dB,
1 to 3 dB of its own range), release velocity is a two-region control, and a
sensed release ghosts the open string at a stated level. The documentation
and dead-code corrections (C14) are in: the inert bridge-contact filter is
gone with the corpus byte-identical, the benchmark table row is corrected,
the loss-corner clamp and the aperture map say what they do beside the code,
and the anchor spring, the decay bands, the attack deficit's two owners, the
idle strings' measured cost, the dispersion above the last anchor and the
second axis's corpus signature are in Known gaps. Of the attack deficit,
about 4 dB at every velocity is the residue tilt chosen by ear on 2026-08-31
(−1.0 against the fitted +1.862 dB per octave: the model's H5-H12 balance at
80-250 ms moves from −23.7, −23.3, −22.6 and −22.8 to −20.2, −19.2, −18.8 and
−18.9 dB for the four layers against the targets' −18.9, −15.9, −13.2 and
−11.3); the remainder, 1.3 dB at the softest layer to 7.6 dB at the loudest,
grows with velocity and is therefore the excitation, not a linear chain.
The same verifier corrected the reading of the 2026-08-31 entry "neither
excitation control explains the dark steel attack": its "matches them to 0.1
dB over 5-10 kHz" was a pooled median over four velocity layers; per layer
the steel 2560-5120 and 5120-10000 Hz shape reads +3.3 and −2.7 dB at the
softest (n = 27), −0.7 and −9.0 at the second (7), −7.0 and −10.1 at the
third (7) and −10.3 and −17.5 dB at the loudest (27), with the 0-12 ms
centroid −269 cents at the softest and −2398 at the loudest. The attack audit
tool should report per velocity; until it does, its pooled figure is not
evidence about the loudest layer.

Standing, with gates written. The two-way six-string junction (C01), the
largest single defect: built in this session with the verifier's five
prerequisites, its own entry below. The body's low-mode damping (C02): the
set of 2026-09-01, with the user. The bridge anchor spring (C13): a defect,
not a blocked measurement - its own entry below. The lossless fractional
delay (C08a): a settled correctness defect with no invented constant. The
Catmull-Rom read loses −0.23 and −0.53 dB per pass at 8 and 10 kHz at a
half-sample fraction and nothing at an integer one, so a string's upper
partials decay by an amount that depends on the accidental fraction of its
loop length and on the host rate: with the bridge and sympathy off, H8 on
steel MIDI 76 to 84 decays at 40, 34, 50, 189 and 113 dB/s at 48 kHz, and
MIDI 84's H8 at 468, 113 and 65 dB/s at 44.1, 48 and 96 kHz, where a
first-order Thiran allpass reads 19 to 32 and 36, 32 and 48. The naive fold
into the tuning collocation fails (the residual is discontinuous at the
half-sample boundary and partial placement reaches 12 cents on steel 84);
the form that survives fixes the integer part per voice, lets the fraction
run continuously in (0, 2) as the delay slews, re-anchors with the
Välimäki-Laakso state correction, and folds that phase into the collocation
and the tests' loop-phase model. At the shipping calibration it scores
6.8184, 6.8111 and 5.9850, and no shelf value between 1.2 and 2.17 brings
the flat-top rows below 5.92 because the material loss above 6 kHz was
fitted with the accidental loss present, so it needs its restricted refit
(the high-loss corner and the two frequency-loss scales) and then, if the
flat-top rows still disagree, a listening set. It is next after the junction
is heard, and deliberately not in the same set. A strum sweep for
same-sample chords (C07) survives as a feature with its design settled: an
engine-side deferred pluck that allocates at the group's sample and plucks
string by string at the pick's traversal pace, off by default. Deferred on a
measurement: the second radiating polarisation (C12), the g21 modes' own
over-damping and the loudest layer's remaining brightness (C13's blocked
halves), and a bound on the hammer-on's finger speed, which waits on one
published fingertip-speed figure.

## 2026-09-02 — the anchor spring is a corpus-fitted shield, and a set to choose by ear

The audit's verifier of the g21 chain candidate found that its central
attribution was wrong in a way that turns a blocked item into a defect. The
strings do not see the raw bridge mobility; each ends on the junction's
effective admittance, the bridge in series with the lumped anchor spring
(the sum of T/L over six strings at the fitted 17.2 mm, about 41.5 kN/m).
Between the body's modes the measured mobility is mass-like, and a spring to
ground in series with a mass resonates: computed from the shipped headers,
the strings' effective conductance is 0.309 at 233 Hz and 0.047 at 102 Hz
where the bridge's own is 0.0039 and 0.0048, 78 and 10 times, with the
coupling at 233 Hz strong enough (G·Z about 0.28) for Gough's veering. That
is where every doublet the audit listed comes from, and the halo of the
one-way idle strings hides most of it today.

Reproduced here on a copy of HEAD with the sympathetic strings off, early
decay of the named partial over 0.15-1.2 s, in dB/s, recording | shipping |
no spring | DAFx-26's 3.25 mm stub: flat-top A#2 H2 (233 Hz) 8.0 | 79 with a
−40/+40 cent doublet | 14 | 8.2; flat-top A#3 H1 17.8 | 78 (−46/+40) | 15 |
8.3; nylon G2 H1 (98 Hz) 6.2 | 63 (doublet) | 23 | 15; nylon A3 H1 18.5 | 82
(doublet) | 24 | 15; steel A3 H1 8.1 | 30 | 29 | 8.3; and the low E, where
removing the spring exposes the flamenco body's own 83 and 91 Hz modes,
recorded 4.5-8.6 | 10 | 68 with a −25/+32 cent doublet | 7.8. No length
inside the 8-60 mm bound is free of the artefact; it sits at 102 and 233 Hz
as shipped, 95 and 215 Hz at 60 mm, 107 and 260 Hz at 8 mm, and 306, 602
and 668 Hz at the stub. So the fitted spring is a low-frequency shield the
corpus fitted for a flamenco body against an archtop and a classical,
wearing a bridge dimension's name, and the README no longer calls it
geometry.

Two terminations are each defensible on their own physics and disagree with
the corpus. No spring at all is the physically consistent one - the string
ends on the driving-point mobility, which Mores measured on a strung bridge,
so a spring to ground is double-counted geometry (Woodhouse 2004) - and it
scores 6.8723, 6.8800 and 5.8989 against 6.8353, 6.8238 and 5.6547, worse on
every split, while exposing the low E at 68 dB/s. DAFx-26's own stub scores
6.4921, 6.4762 and 6.5464: 5.0% and 5.1% better on the picked splits and
15.8% worse on the eight finger-played rows, the disagreement the 2026-08-31
bracket rule sends to the ear. The set is with the user: A the shipping
engine, B no spring (tail 1000 m), C the stub (3.25 mm), one value changed
and its bound relaxed to allow it; single notes that land a partial on each
artefact placement, then the open low E and A held; steel and nylon judged
separately; whole-file RMS matched to A with the trims in the key; letters
only; key unread by design. What would settle it without the ear is the
matched flat-top or classical bridge mobility this log has asked for since
2026-08-30. Gates for whichever letter is chosen, if any: the analytic ratio
of effective to bridge conductance below 3 over 60-3000 Hz; the four
233/98/220 Hz rows above within twice their recordings with no secondary
peak above −20 dB within ±150 cents; the low E no worse than twice its
recording, which no spring fails; the held-chord T60 ratio within 1.10; the
suite at three rates; the corpus re-scored and reported, because it will
change.

## 2026-09-02 — the two-way six-string junction, built and gated, with a set to choose by ear

The audit's largest confirmed defect is the one-way idle-string path. Each
idle string is written from the bridge displacement and its reaction force is
added to the body's input, but it is not a member of the junction: the
bridge displacement it is driven from does not see its load, so at a
coincidence the idle string's force is bounded by nothing. The symptoms the
lenses measured on the shipping engine follow from that: ten hand-damped
repeats of A3 pump the idle A string until, one second after the last, its
220 Hz band sits 7 dB above the first note's held level on steel; a released
open E4 stays above its held level for 600 ms; single notes carry
open-string partials at −15 dB re the played fundamental over 0.5-2 s where
the archtop, classical and flat-top recordings carry them at −40, −31 and
−25; and the flat-top rows' decay term is supplied by that halo.

The fix is the same solve with six members. F_b = Σ Z_i (2a_i − x_b) and
x_b = Y_b F_b, the derivation of 2026-08-31, summed over every string on the
bridge rather than the played ones: an idle string at its resonance then
presents thousands of times its characteristic impedance and pins the bridge
there, which is what bounds the sympathetic energy on a real guitar
(Woodhouse 2004; Gough 1981; Bank and Karjalainen 2010). The exact edits,
each one a consequence of that membership and none a new constant: the
junction's impedance sum and weighted incident include every string
whenever the sympathetic switch is on, so the port impedance is a constant
of the instrument and the note-on port step is gone; a taken string's tail
is a second wave on the same string, so it adds to that string's incident
with the impedance counted once, and neither it nor an idle string radiates
outside the junction any more; the tuning compensation evaluates the bridge
for every string; and a released string is handed back to the allocator
when its release damping has run its T60 (0.16 s fretted, 1.25 s open, the
constants beginRelease already has) plus the hand's 80 ms, keeping whatever
it still carries as an idle string's wave, because the level test it used
before never fires once the bridge re-drives it. All Sound Off and the
retunes still clear. The engine suite passes with three one-way assertions
re-pinned to what the mechanism does: the bypass must now unload the bridge
(it was asserted to change nothing), the resonant tail share loses its 0.97
ceiling because the ratio is no longer a share of a separate radiator (its
selectivity, resonant against off-resonant, is 25 to 1), and the pitch-pull
bound admits 6 cents, because at exact coincidence (E3 on the low E's second
partial) the played and idle strings form a coupled pair whose modes split:
the played energy sits in the lower member at −4.8 cents with the upper
member 12 cents above and 24 dB down, the coupling itself, not a tuning
error, verified on a high-resolution spectrum of the render.

Gated as the verifier predeclared, on a copy of HEAD. Ten hand-damped A3s
leave the idle A string one second later at −44 dB (steel) and −89 dB
(nylon) below the first note, against +7 and −8 on shipping. A six-string
chord's 0.5 s envelope is non-increasing after 0.5 s at 44.1, 48 and 96 kHz
(largest rise −1.5 dB); a single E3 over five idle strings shows one +1.4 dB
half-second exchange on its way down, which is the coupled pair trading
energy, and reaches −85 dB at six seconds where shipping's halo is at −55.
Open-string partials re the played fundamental move to −21, −25 and −22 dB
on the steel, nylon and flat-top rows, 4 to 10 dB toward the recordings and
still 20, 6 and 3 dB above them. The corpus at the shipping calibration
scores 6.6060, 6.7836 and 6.6298 against 6.8353, 6.8238 and 5.6547: 3.4%
and 0.6% better on the picked splits and 17% worse on the eight
finger-played rows, whose played-string decay the halo was filling in - with
the halo gone their fundamentals decay at 14.7 dB/s against the recordings'
6.0 and shipping's 9.3, which is the anchor spring and g21's own modes
showing through (the entry above). Refit from the same neutral calibration
with the same default budget, the two topologies reach different values and
the two-way one fits better on both picked splits, 7.437 and 7.275 against
7.740 and 7.377, and worse on the flat-top, 9.08 against 8.64; a
longer-budget pair was started and is not part of this record.

This is an improvement question, not a correctness one - less shimmer and
shorter tails against a halo the references do not have - so it goes to the
ear. The set is with the user, steel and nylon judged separately, letters
only, key unread by design: fretted E3 and A3 over free open strings, a
hand-damped repeated A3 line, a staccato scale and a sustained open chord;
A the shipping engine, B the two-way junction at the shipping calibration,
C and D the two topologies at their own common-start refits; level-matched
on the first pluck's attack window rather than the whole file, because the
whole-file level is the halo under test (about 10 dB of A's steel RMS), with
the trims in the key. Nothing ships until it is heard. If B is chosen, what
follows is a proper refit of the string losses and the bridge mobility
around the junction, because the flat-top rows' over-damping is then the
dominant single-note error and the anchor-spring verdict decides what the
string ends on; the two-way engine and its re-pinned tests are preserved as
a patch with the user until then.

## 2026-09-02 — repeated strums were a machine gun, and what varies now

The user heard repeated strumming as a machine gun. Measured: a six-note
chord sent on one sample and repeated eight times, hand-damped between
strokes, renders strokes whose first 250 ms correlate 0.978 with the first
and peak within 0.1 dB of it. A sequencer puts a chord on one sample, which
no hand can do, and the engine plucked all six strings at once and, with
nothing to vary, identically.

Three things, each derived or measured, and no constant chosen beyond a
player's map. First, a scheduled pluck in the engine: a note-on may carry a
delay; the string is taken and fretted at once - the fretting hand forms the
chord - and the pluck is released that many samples later, at the top of
that sample, so a pluck scheduled D samples ahead is the note-on issued then
to the bit (tested at 1, 97, 480 and 2000 samples), a release or All Sound
Off before the pick arrives cancels it silently (since 2026-09-29 a strum
member's release no longer does: its pick still arrives and the key-up is
applied then; see the audit entry of that date), and until then the string
is a junction member with nothing on it. Second, the plug-in sweeps every
same-sample group of three or more notes on one channel outside legato: the
k-th string the pick reaches sounds k spacings later at the pick's speed,
the spacing being the set-up dimension at the saddle (2 1/8" across the six
on a steel-string, 58 mm on a classical), and the speed a player's map of the
group's mean velocity from 0.5 m/s to 3 m/s - 108 ms to 18 ms across six
strings - with both endpoints written beside the code as set by ear.
Strokes alternate, low to high then high to low, because a strumming hand
returns; a rest of more than two seconds restarts with a downstroke, a
convention like MIDI's unsensed 64 and said so in the code. Chords whose
notes arrive spread in time are played as sent. Third, every pluck draws
its own point. The archtop's three takes of each note, put through the
Traube-Smith comb on the soft rows where the estimate is clean, sit a
median 0.02 of the string length apart; for three draws from a uniform
spread the expected range is the spread's half-width, so each pluck lands
within ±0.02 of the sounding length of the calibrated mean. Rendered back,
three takes of one note span 37 to 201 cents of 0-40 ms centroid across the
steel strings against the archtop's 158 median.

What that does to the repeats: consecutive strokes correlate −0.16 (a
downstroke against an upstroke); same-direction strokes 0.93 on the
bass-first downstroke and 0.995 on the treble-first upstroke, because a
pluck point moves a treble string's waveform far less than a bass string's
(fewer strong partials for the comb to move). What still repeats is what the
MIDI repeats - identical timing and force from the sequencer - and that
variability is the hand's, for which no measurement here supplies the
statistics; the corpus has no strums. It stays a Known gap rather than a
chosen jitter. The pluck-point draw reaches every single note on a fresh
engine, so the corpus is not bit-identical for the first time this session:
6.8066, 6.8697 and 5.7034 against 6.8353, 6.8238 and 5.6547, −0.4%, +0.7%
and +0.9%, a random pluck point's worth either way, with the calibrated
pluck distance now the mean of the spread. All seven demos are re-rendered
and an eighth, strummed chords, added.

## 2026-09-02 — the guitar was out of tune in chords: the anchor spring, measured and replaced

The user heard the guitar out of tune. Measured with a heterodyne tracker on
the fundamental (a ±7% band, instantaneous frequency averaged over each
window), single notes on the shipping engine settle within a cent, but not
chords: in an E chord the B string reads +23 cents for its first half second
and −6 at one second, the high E +9 and +9; over E, G, Am, D and C chords the
worst note sits 23 cents off equal temperament early and 10 late on steel,
23 and 28 on nylon. With the bridge coupling switched off every note reads
within 2 cents, so the pulls are bridge coupling, and the audit's finding of
the day before says where: the fitted 17 mm anchor spring resonating with
the body's mass-like reactance between its modes, 78 times the bridge's own
conductance at 233 Hz, a semitone under the B string. Two further pulls come
from the idle strings: a note drifts sharp as its halo takes over (E5 +4.9
cents at one second, the low strings' inharmonic partials at 659 Hz
outlasting the played fundamental), and the coupled pairs at exact
coincidences.

The termination was then swept rather than argued over, on both junction
topologies: the spring at 17.2, 12, 8, 6, 5, 4 and 3.25 mm and no spring at
all, with the bridge mobility scale at its shipping value and lower (the
scale is already on its floor of 0.25). Worst chord pull early/late in
cents, and the low E's fundamental decay in dB/s (recordings 4.5 to 8.6):
17.2 mm 22.6/10.0 and 10.1; 12 mm 14.2/13.2 and 9.0; 8 mm 24.8/27.6 and 8.3
(the artefact sits on B3 there); 6 mm 11.6/12.7; 5 mm 9.5/8.6; 4 mm
9.6/6.2; 3.25 mm 9.1/4.1 and 7.9; no spring 28.7/46.3 and 48 (the flamenco
body's 83 and 91 Hz modes exposed, G#3 pulled 50 to 76 cents by its 209 Hz
mode). The shorter the stub the better, monotonically, to DAFx-26's own
attachment, ξ_b = 0.995 on a 650 mm scale, 3.25 mm - a published dimension,
now the bound's floor and the shipping value. It is not free of the
artefact; the series resonance moves to 306, 602 and 668 Hz, where it
couples E4 and E5 to their coincident partials (E4 +6 to +16 cents through
the first second of an E chord, E5 +5.4 at one second alone). A matched
bridge mobility, measured strung on a steel-string and a classical body,
would remove it rather than move it; nothing here can.

Promoted together with the stub: the two-way six-string junction of the
entry above, whose gates it had already passed, because chord tuning and
the halo are one question - the coupled strings' energy has to be bounded
for the sympathetic drift and the pumping to stop, and the anchor has to
stop amplifying the coupling for chords to sit. Every pluck also draws its
own point (the strum entry). Measured on the promoted engine against the
shipping one, five chords, 26 notes each material: worst note 22.7 → 9.1
cents early and 10.1 → 5.0 late on steel, 22.9 → 7.0 and 28.1 → 6.8 on
nylon; mean pull 4.0 → 2.1 and 2.9 → 0.9 (steel), 4.2 → 1.9 and 3.4 → 1.7
(nylon); single notes at one second within 1.5 cents where the halo drift
was +2 to +5, except E5 (+5.4, the 668 Hz artefact) and the nylon A3 and B3
coupled pairs (−3.5 and −3.0); the low E's fundamental decays at 7.9 dB/s.
Ten hand-damped repeats leave the idle string 44 dB under the note.

What it costs, said plainly. The benchmark reads 6.6067, 6.5215 and 8.1202
against 6.8353, 6.8238 and 5.6547: 3.3% and 4.4% better on the picked
splits, 44% worse on the eight finger-played flat-top rows, whose body and
attack terms carry the stub's stiffer low-frequency termination and whose
decay term carries the played strings' own over-damping, which the halo
used to fill in (their fundamentals decay at 15 dB/s against the
recordings' 6). The calibration was fitted around the spring's shield and
the one-way halo, and the fitter freezes the by-ear string values, so a
refit around the new termination is a separate job; a common-start refit
at the default budget already favoured the two-way topology on both picked
splits. Four regressions were re-pinned to what the mechanism does, with
the numbers in the tests: a hand-damped G2 leaves the idle D string's second
partial ringing through the 306 Hz resonance, peaking 35 ms after the
note-off at 1.4 times the held peak with nothing at the release sample
itself, so the release test bounds the first 5 ms at the held peak and the
50 ms at 1.5 times it; a full finger lift renders 8 dB under a pluck where
it rendered within 6, because the lifted open string now shares with the
strings it is coupled to; the hammer-on's first sample returns 1.29 times
the sounding peak where the softer spring returned 1.1; the parlor/jumbo
difference falls to 0.070 because the stub drives the low body modes less.
The two listening sets those mechanisms were sent as are overtaken: a
measurement decided them.


## 2026-09-04 — measuring the evaluation itself: a recording floor, per-layer attack, a doublet-aware decay estimator

What was measured. A recording-versus-recording floor for the archtop's seven benchmark terms, computed by scoring one training round-robin take against another of the same note and velocity layer (54 ordered pairs), with the sample bank's per-zone playback trim undone on the level descriptor so the model and the control are compared against the same target basis. The floor is 1.278004 aggregate; the shipping model on that same basis scores 6.513224, 5.10 times the floor (8.87x attack, 6.39x body, 4.97x decay, 3.68x harmonics, 3.36x pitch trajectory, 1.64x tuning, 12.67x level). The level ratio is not read as a defect: the recordings' own layer-to-layer loudness spread is 5.6 dB while the exported playback gain law delivers 13.2 dB and the engine 14.9 dB, so no basis puts the recordings' own dynamics alone on the target side, and the 12.67x says only that level is not the model's best-behaved term. A frozen 188-row test split (the fit's own sixteen roots, held-out root/velocity/take combinations never rendered by any fit or screen) scores 6.324463, close to the fitted splits; 32 of its 64 model renders are byte-identical to renders the fit already produced, so its independence is partial. AuditAttackBands now reports per velocity layer rather than pooled (a pooled 2560-5120 Hz reading of -0.2 dB hid a per-layer run of +4.4 to -8.5 dB). AuditDampingCurve gained a two-component (doublet) decay fit behind the same noise-floor admission test the single-line estimator already uses, so a partial rejected as noise on one side cannot be accepted as a doublet on the other.

What was decided, and by what. All of the above are measurement-tooling changes; no engine file and no calibration value moved, and the three benchmark splits are unchanged (6.606652 / 6.521525 / 8.120169 at that point in the branch). The independently-sealed blind corpus referenced in an earlier entry was searched for across every commit of every branch and does not exist; no future entry should defer to it. Decided by measurement throughout — the floor and the frozen split are read as instruments, not as verdicts.

## 2026-09-04 — nylon's bending stiffness is Woodhouse's own measured table

What was measured. Woodhouse (Acta Acustica 90 (2004) 945-965, Table I) publishes bending stiffness for a D'Addario Pro Arté "Composites, hard tension" nylon set — a different string set from this engine's own EJ45-derived density/diameter tables — string by string. Replacing the fitted diameter-based bending-stiffness formula with his table (reversed into engine string order, E2..E4) changes 39 of the corpus's 79 model renders (all nylon; all 40 non-nylon renders byte-identical). The gate as originally written asked for the corpus's own audio-fit inharmonicity estimate to move toward "within the recordings' per-string spread"; that reference turned out to be unphysical (the fitted target B implies a classical high E about 126 cents sharp at H12, 10-26x Woodhouse's own published values at his tensions). The measurement that actually validates the change: computing B = π²EI/(T·L²) with Woodhouse's EI and this engine's own EJ45-derived tensions gives a per-string value within about 14% of his own published per-string B on every string, the residual explained by pairing his EI with a different tension set (up to 16% on B3).

What was decided. Shipped as a measured substitution, not a listening choice: nylon.stiffnessScale (a fitted diameter-based scale) left the 29-value calibration entirely, replaced by Woodhouse's own table. The gate as planned was not met and is recorded as such (status partial); what shipped is licensed by the analytic cross-check above, not by the audio-fit reference the plan named. Corpus training moved from 6.606652 to 6.537701 and validation from 6.521525 to 6.493827 (28-value calibration at that point), with 39 nylon renders differing and 40 non-nylon byte-identical. Two multi-start dispersion-solver stalls were also fixed as part of landing this (a 12.00-cent single-start miss reduced to 2.82 cents at one corner), re-pinning the dispersion regression bound from 1.5 to 3.0 cents.

## 2026-09-04 — nylon plays a measured classical guitar, not a flamenca

What was measured. The archive holds anechoic bridge-mobility and body-radiation records for three further guitars beyond g21 (the flamenca blanca every string material had been playing). Two were screened against g21's own bridge-fit limits and both build and pass the engine suite; the third (g35) was rejected before rendering because its bridge fit misses the shipping relative-complex-error limit. Of the two survivors, g34 (a 1971 Manuel Contreras classical, cedar/Rio palisander, measured anechoic in the HAW Hamburg free-field laboratory) scores better than the shipping engine on the nylon subset, the whole split and the held-out split; g36 does not improve the held-out split. A convergence rule (the shortest of five candidate analysis windows at which every mode below 700 Hz holds its Q within 10% of its value at twice that window) sizes the analysis window per guitar, since an anechoic record has no early room reflection to bound it the way g21's room recording does.

What was decided, and by what. g34 replaces g21 as the guitar nylon strings play; steel keeps g21, the only measured steel-strung guitar in the archive. Decided by the corpus, not by ear: g34 scores better than g21 on nylon training (7.959385 against 7.877642 is worse, actually recorded as the honest number) and validation (7.161313 against 7.431610, better), with the whole-split benchmark moving from 6.606652/6.521525/8.120169 to 6.632018/6.420769/8.120169 before the wave's other fixes compounded further. The anchor sweep was re-run on the new (classical) bridge rather than inherited, and its full result — including the coincident-partial column, which the 3.25 mm stub loses badly (58.1 against 28.2 and 14.1 cents at 8 and 17.2 mm) — is recorded rather than read as confirming the stub: it ships because it is DAFx-26's own published dimension and the bound's floor, not because a tracker reading selected it. A three-letter listening set (A shipping g21, B g34, C g36) was rendered and sent with an unread key, though the direction was already decided by measurement.

## 2026-09-04 — strums draw one shared pick-speed, not independent per-string jitter

What was measured. GuitarSet's comping tracks give a measured strum traversal speed (0.51 to 2.46 m/s, 10th-90th percentile) and a stroke-span deviation (about 36% relative, from a tempo-derived clustering window rather than an assumed one). The originally-shipped mechanism modelled that spread as independent per-string release-time jitter; measured against the corpus, that mechanism let strings reorder mid-stroke (up to 44.6% of consecutive rank-gaps non-positive at high velocity) far more often than GuitarSet's own strokes (15.7%), because the jitter (±20 ms) was several times the nominal inter-string gap.

What was decided. The mechanism was rebuilt as one shared per-stroke speed-scale factor, drawn once per stroke and applied to every string's deterministic delay, which by construction cannot reorder a monotonic sequence: measured reversals fall to 0%. Per-string level jitter (a separate, correctly-behaving mechanism) is retuned to the corpus's own 4.47 dB spread. Decided by measurement: a Monte-Carlo check and a shipped engine test both assert 0% reversal and a majority of intervals inside the measured band. One demo (08-strummed-chords) needed its authored strum velocities turned down for headroom, since the corrected mechanism can now legitimately bunch a fast stroke's onsets tighter than the old mechanism did; this is an illustrative choice, not a physical claim.

## 2026-09-04 — the loop reads its fractional delay losslessly

What was measured. The loop's fractional-delay interpolation (a four-point read) is not an allpass: its magnitude at a half-sample fraction loses up to 0.7 dB per round trip, so a string's upper partials decayed at a rate set by the accidental fraction its loop length happened to land on — measured on steel MIDI 76-84 at 44.1 kHz, H8 decayed at 52 to 96 dB/s (a 47:1 spread) with no consistent relationship to the note, and that spread varied by up to 188% across 44.1/48/96 kHz on the same note.

What was decided. The read moved to a second-order Thiran allpass — exact unity magnitude at every frequency, so decay is set only by the intended loss filter — collocated with the loop's own H1/H7/H11.5 phase-matching design and re-solved at the tap the delay currently occupies (deriving the tap from the delay stalled the collocation at a band edge). Measured after the change: H8 on the same nine notes decays at 36 to 91 dB/s, a smooth 1.8:1 rise with partial frequency, and no note's H8 varies by more than 13% across the three sample rates. This did cost dispersion placement precision at H2-H12 (worst case rose from 2.82 to 2.98 cents, still under the 3.0-cent regression bound) because a lossless second-order section cannot express every stiff-string collocation a lossy interpolated read happened to approximate; that tradeoff is recorded as measured, not chosen. Corpus: training 6.575180 → 6.452449, held-out validation 6.381324 → 6.142083, flat top 8.120169 → 8.290640 (worse on the flat-top rows; a listening set on steel sustain was rendered and sent given the split disagreement).

## 2026-09-04 — the bridge has two ends

What was measured. The archive's Method.pdf records two bridge impacts per guitar (treble-side, between B3/E4, and bass-side, between E2/A2), each with its own accelerometer, and states plainly that "taken together [they] allow to trace two of the degrees of freedom of the bridge." A one-point (scalar) bridge fit, using the treble impact alone, gives every string — including the bass strings — the treble driving point's mobility, and a chord-pull sweep on the resulting bridge shows the shipping engine cannot separate a pulled note from a beat between coincident partials on some chords.

What was decided. The bridge was refit as two degrees of freedom (heave and rock), with each mode's residue a 2x2 positive-semidefinite matrix so a string at lever arm u sees heave + 2u·cross + u²·rock, matching the treble impact at u=+1 and the bass impact at u=-1 by construction; above the frequency where the archive's two records of the cross-transfer disagree by as much as the transfer itself (2245 Hz steel, 5657 Hz nylon) every string reads the mean of the two ends and carries no cross or rocking residue. Each of the six saddle-to-anchor stubs now stands at its own string's lever arm, so the anchor is a matching 2x2 stiffness matrix rather than one scalar sum. The chord-pull sweep, the E3-doublet-width and the open low-E decay gates all pass; the plan's fourth gate ("open-string partial share not worse than -21/-25/-22 dB") fails — median idle-string share moves from -11.1/-20.3/-16.5 dB to -8.3/-18.2/-14.9 dB, worse on all three rows — and this was measured to be the rocking coordinate itself, not the softer per-string anchor (backing the anchor matrix out to a scalar sum recovers none of the regression). Shipped anyway, because the item's other three gates passed and the corpus improved: training 6.452449 → 6.322154, validation 6.142083 → 6.319706 (worse), flat top 8.290640 → 7.950448. The idle-string regression is recorded in Known gaps as an open cost, not resolved.

## 2026-09-04 — the string's two polarisations split the way the measurement says

What was measured. The engine had authored an ad hoc -0.32/+0.41-cent split between the string's two transverse polarisations since its first commit, with no citation. Woodhouse (Acta Acustica 90 (2004) 945-965, Sec. 4.3) measured the actual cause: the polarisation parallel to the soundboard has a longer effective length than the perpendicular one by about 0.8 mm on a 650 mm string — "a more significant influence... than that coming from the body admittance matrix" — and states the exact size would need detailed computation, so it is reported as an order-of-the-string-diameter effect rather than a precise law.

What was decided. The authored split was replaced by Woodhouse's one published length, applied as a genuine end-correction (a lengthened effective string) on the parallel polarisation only, bounded to one string diameter (0.82 mm, the B string's, the string he measured on) and frozen rather than fitted. The corpus's own lever on this value is weak — because with the bridge-local direct path off, the lengthened polarisation reaches the output only through the steel attack-pitch surrogate's shared slope energy — but where it can be measured (zeroing the value moves 40 of 79 renders, all steel and flat-top) the corpus prefers the published value on all three splits (6.319236/6.327235/7.948337 against 6.320649/6.328354/7.953299 at zero). Decided by measurement and by publication, not by ear: the value ships as what Woodhouse reports, not as a fit.

## 2026-09-04 — the published stopping finger is already the rigid finger here

What was measured. A published mass-spring finger model for a fret/string collision (Bilbao and Torin, DAFx-14: mass 5e-3 kg, contact stiffness 1e10, exponent 2.3 — the same finger DAFx-24's real-time guitar reuses) was checked, swept over the whole fretboard, both materials and the full velocity range, against the hand-contact dent mechanism already shipping. The published finger's own contact compliance turns out to be rigid at every operating point the engine reaches: its contact rise is at most 57% of the dent's own descent time, and its stiffness would need to be about 3.7x softer before its compliance shaped anything audible. Its damping term has no published value at all — the paper's own worked example is stated lossless.

What was decided. Nothing changed in the engine: the existing hand-contact mechanism is already equivalent to the rigid limit of the published finger, so adopting the published model would be a no-op with extra state. This is recorded as a measurement that closes a plan item without a code change, and the two commits on this item are corrections to a citation and a decay-window unit bug in the comments/tests that document the measurement, not to the engine.

## 2026-09-04 — the picking hand's repluck contact is 10 ms, not the fretting finger's 160 ms

What was measured. A taken or replucked string's damped tail had been reusing the fretting finger's own 160 ms lift-contact constant, with a comment attributing this to "the picking hand is on the string." Two independent published measurements of the picking hand's own contact time exist: Laurson, Erkut, Valimaki and Kuuskankare (CMJ 25(3), 2001) state the loop gain is brought to zero "in a very short time (typically around 10 msec)" for a repluck or a staccato damp; Erkut, Valimaki, Karjalainen and Laurson (AES 108th Convention, Paris, Feb 2000, preprint 5114, Sec. 3.2) independently measure the same finger-on-string contact regime at 20 to 60 ms from recorded samples — a different quantity (a contact-regime duration, not a decay time) that brackets the same mechanism at tens of milliseconds.

What was decided. The repluck/cut-short contact time moved from the reused 160 ms to the measured 10 ms; the fretting finger's own 160 ms (a separate mechanism, the lifting finger after a note-off) is unchanged, because no published loss rate exists for it. A new regression holds the captured tail's energy 60 ms later under 1% of what it started with, at three sample rates. No calibration value or audio-affecting engine constant moved beyond this one contact time; nothing else about the corpus scores changed.

## 2026-09-04 — the vibrato has to move the pitch it modulates the tension for

What was measured. CC1 had been wired to Grimes' axial-vibrato tension law (PLoS ONE 9(7):e102088, 2014, Sec. 0.3; and the rates/onset/one-sidedness from Erkut et al., AES 108th, Sec. 3.3) as a modulation of inharmonicity and bridge-junction impedance only; the tuned delay that sets the sounding fundamental was left untouched, so the modulation wheel changed a note's timbre without moving its pitch at all — a defect a reviewer caught rather than a design choice, since the whole premise of a tension-driven vibrato is that the fundamental moves.

What was decided. The tension excursion now also enters the tuned delay, so pitch, inharmonicity and the junction port move together from one shared vibrato interval, matching Grimes' own measurement to 0.0002 cents of pitch error over a 0-200-cent bend on four steel strings. The wheel's own full-scale depth (an authored 20 cents; no source gives guitar vibrato depth in cents) ships unchanged. An MPE member channel's own pitch bend was, at the same time, moved onto the same tension route rather than the slide (length-change) route a manager or conventional-channel bend uses, since a single finger bending a stopped string is a tension bend and not a change of sounding length; this changed the meaning of the member-bend test suite, which was re-pinned to Grimes' law rather than to exact delay-line additivity (delay additivity is kept only on the nylon wound basses, which have no measured axial stiffness and so keep the length convention).

## 2026-09-04 — MPE gains per-note pluck point, channel pressure, and a string-per-channel mode

What was measured. MPE Timbre (CC74) was wired to move a member channel's own pluck point (after Traube and Smith's plucking-point estimation, Proc. COST G-6 DAFx-00, Verona, Dec 2000, 153-158), measured to move only that voice's own comb nulls and leave every other channel bit-identical. Member channel pressure was first wired to bias both the vibrato depth and a pull-off's lift-energy threshold; review found the pull-off half manufactured energy a real lift does not carry (up to 1.6x the correct radiated energy on some lifts), because the branch a lowered threshold selects always injects the same unbiased physical energy regardless of why it was reached. A string-per-channel mode (each of six channels onto its own string, bypassing the allocator) was wired to MIDI 1.0's own Mono Mode On (CC126, value = string count) / Poly Mode On (CC127) channel-mode messages on the basic channel — the standard spelling of a one-string-per-channel layout, though no control-surface driver on hand is confirmed to transmit that specific message.

What was decided. The pull-off pressure bias was removed outright rather than patched, since any blend of two structurally different injected waveforms (the pluck triangle and the released-lift triangle) risks non-conservative energy on top of an already-uncertain fix; a from-scratch, energy-audited design would be needed to revisit MPE pressure sensitivity on pull-offs. Pressure now biases vibrato depth only (down toward half the wheel's own unbiased depth, never above its ceiling), verified bit-identical to no pressure at full pressure and never louder than the wheel's own envelope at any pressure. CC74 and the string-per-channel mode ship as measured; nothing here is a listening choice.

## 2026-09-04 — the fret-collision entry was wrong about the physics, and the mechanism still does not ship

What was measured. An earlier report concluded a rigid fret-collision barrier would never fire, reasoning from the pluck's static released shape. That is the wrong quantity: d'Alembert's solution for a triangle released from rest puts the string's full excursion at the mirror of the pluck point during the free run, not at the static shape, and an in-engine two-tap read reproduces that closed form to 14.3% over frets 1-8. A rigid barrier at the published action line plus published neck relief (Martin's and Taylor's own set-up specifications) was built and measured: it does fire — an open low E at full velocity crosses frets 2 and 3 by up to 0.04 mm, and a fretted note starts buzzing at about half velocity — and it is passive (zero energy added, any gesture, three sample rates).

What was decided. Not shipped, because the pluck gives every string at every fret the same released peak while the clearance one fret above a stopped note is only 0.13-0.24 mm, so a fretted note buzzes well before the recordings would suggest it should; the fitted corpus moves against it on both fitted splits (+2.4%) even though the reported-only flat-top rows improve (-4.2%), and three measured engine gates break (a lossless-read rate-uniformity bound, GuitarSet's measured strum level spread, and the hammer-on energy-with-velocity law). This is a correction to Docs/research/physical-fit-report.json's own record, not an engine change: the superseded conclusion is kept beside the corrected one so the ledger shows what was wrong and why. What would settle it is a displacement measurement on the instrument — the displacement scale the barrier reads against is fitted to the attack-pitch glide, not measured as a physical displacement.

## 2026-09-04 — the body's high-frequency residual is a filter within 0.62 dB of unity

What was measured. A hybrid body (modes below the modal-overlap frequency, a measured minimum-phase residual convolved in above it, after Karjalainen and Smith 1996) was proposed to close a known gap in the fitted body's high end. Elie, Gautier and David's own modal-overlap criterion (JASA 132(6), 2012) puts this nylon guitar's own crossing at about 503 Hz. From 5 kHz to the fit's 10 kHz ceiling, the archive's own microphone signal, compared against the fitted modal bank in whole auditory-filter (ERB, Glasberg and Moore 1990) bands, agrees within 0.464 dB (steel) and 0.621 dB (nylon) in every band — so the residual a hybrid stage would convolve in is a filter within about 0.6 dB of unity there, and it would cost several thousand convolution taps per channel for an inaudible correction. Below 5 kHz, where the modes are still individually resolvable, the same comparison reaches about 2 dB in places (a pole-placement question, not the statistical residual a hybrid stage targets).

What was decided. No hybrid stage was built; the generator now enforces a 1 dB per-ERB-band limit above 5 kHz as a permanent regression on the measured banks, in addition to its existing complex/median/p90/stereo limits. Nothing in the calibration or the coefficients changed — this closes the question with a measurement rather than a code change. Separately measured and left as an open item: the shipping engine's own rendered body (after its fitted Q-scale, which divides every measured Q by about ten) sits a median 1.8-2.0 dB per ERB band from the measured signal above 5 kHz, so a residual formed against what actually ships would not be unity; that is a calibration/excitation question for a later item.

## 2026-09-04 — the plate conductance floor measured against g21's own mean line

What was decided. Nothing shipped; bridgeConductanceFloor stays at its by-ear 0.011 m/s/N. Measured from the same g21 accelerometer record the floor extrapolates past, the sliding-window mean mobility (Elie, Gautier and David, JASA 132(6), 4013-4024, 2012, Eq. 25) over 2-10 kHz is 0.00415 m/s/N; the 50-mode fit already carries 0.00264 of that, so the conductance the fit is missing is about 0.00151 m/s/N, a seventh of the shipping value. Paired against a fresh render of the shipping engine, every reported band in 2000-4500 Hz moves further from the recordings under the measured value, so the gate's damping clause fails; the trade is not simple, though — above the gate band the measured value corrects a real fault (steel 4500-6800 Hz over-damped by nearly 13 dB/s under the by-ear floor, brought to within 1.3 dB/s under the measured one) — so the by-ear floor is standing in for a loss mechanism with the wrong frequency dependence, not a level that needs re-pinning. A level-matched A/B was rendered and sent since the value under challenge was originally chosen by ear; the measurement above stands regardless of that verdict.

## 2026-09-04 — what the geometrically exact string owns of the loudest layer's brightness, on a null-robust descriptor

What was decided. Nothing shipped. An offline energy-conserving solver for the geometrically exact (Kirchhoff-Carrier) nonlinear transverse string, driven by the engine's own string data, was built to test how much of the recordings' loud-layer harmonic-balance rise a purely geometric string nonlinearity can explain. The naive H5-H12-band-mean descriptor is a comb-null artefact at the engine's own pluck point (the linear reference nulls near the 7.6th harmonic there) and must not be used; on a null-robust reading (the comb-null partials excluded), the solver supplies between nil and about 58% of the recordings' own loud-layer rise, and about 4% of their attack-centroid rise — the span reflecting that the loud-layer displacement is only known to within a factor from the recordings' own pitch excursion, not any uncertainty about the mechanism. Building this into the engine is an L-effort project of its own and was not attempted; the measurement stands as a null-robust reading that separates two owners (string nonlinearity and excitation) of a previously undifferentiated deficit.

## 2026-09-04 — Woodhouse's measured nylon damping fixes the low half of the string and over-damps the top

What was decided. Not shipped; nylon's two heuristic loss one-poles and their fitted scalars are unchanged. Replacing them with Woodhouse's own published three-term loss law (Acta Acustica 90, 2004, Table I: friction, air and bending loss coefficients per string) fixes the low band (400-900 Hz decay rates move from outside Jarvelainen and Tolonen's ±25%/+40% tolerance to inside it) but over-damps 3-6.8 kHz by up to 40%, and the corpus gets worse on both fitted splits (training +6.14%, validation +7.60%). A bounded scale on the bending-loss term cannot buy this back: sweeping it to its floor still leaves the corpus 0.88% worse than shipping. Roughly a third of the regression is an extension (applying the engine's existing string-age law to the published loss factors, since the published law carries none) rather than the published measurement itself. A design-cost measurement also found the per-note design roughly doubles nylon's note-on cost, enough to risk overrunning a 64-sample block at 96 kHz — a second, independent reason it does not ship yet.

## 2026-09-04 — a declared plectrum: the release is derivable, and the corpus rejects it at every tip radius

What was decided. Not shipped. A kinematic release-time smoothing of the plectrum's released shape (tip radius over pick speed, spreading the release over c·t_release of string, using GuitarSet's own measured strum-traversal speed) was built, gated on a beam-pick release the plan proposed but that was not built (no beam stiffness, no Coulomb slip, no released-velocity term). It grows correctly with level (slope 2.0-2.1 dB per 3 dB of transverse level, against the required 2.0) but the added energy lands on the string's own harmonics rather than a distinct doubled series, and on the two longest strings it moves the loud/soft partial-balance descriptor the right direction (+0.2 to +1.4 dB) while everywhere else — above about the twelfth fret, where c·t_release exceeds the sounding length itself — the sign inverts. No tip radius inside or outside the published thickness bound (0.4-1.0 mm) improves the fitted corpus; the radius that helps only the eight finger-played flat-top rows is a quarter of the published lower bound, which would be a fitted smoothing constant wearing a plectrum's name. What is missing is one number: a measured single-note pick speed, or release duration, against MIDI dynamic.

## 2026-09-04 — a saddle-force route for the frequency-doubled peaks: derivable, but the level and angle are not published

What was decided. Not shipped. Woodhouse (Acta Acustica 90, 2004, Sec. 4.3) reports frequency-doubled partials from a string's own quasi-static tension rise acting at the bridge saddle through the break angle, though he doubts the quasi-static approximation for this specific phenomenon since the observed peaks reach frequencies where a string's own longitudinal resonances apply. A prototype (the engine's existing quasi-static tension surrogate, fed into the bridge junction as a two-way saddle force scaled by an assumed break-angle sine) grows correctly with level but the injected force is far too large — 9% of the low E's own published tension at full velocity, 8.3 dB below the string's own junction force — and breaks five engine regressions including a whole-tone bend transient at all three sample rates. No published break angle for a measured instrument was found; the two assumed values (12.5° steel, 25° nylon) are midpoints of unattributable trade-literature ranges and would be chosen constants under CLAUDE.md's limit even had the mechanism passed. Both the level and the angle need a measurement this session does not have.

## 2026-09-04 — winding-friction squeak: GuitarSet gives a broadband-excess signal, not a mechanism-isolated one

What was decided. Not shipped, and no engine scaffolding wired to an amplitude. Measured on GuitarSet's acoustic microphone stream (not the hex pickup, which cannot sense radiated acoustic friction noise) with a band that excludes the note's own harmonics via a harmonic/residual decomposition, solo-take wound-string slides show a real, moderately elevated broadband-excess ratio (median about 1.4x, roughly a dozen usable slides across the whole corpus once comp-track bleed is excluded). This is a superset signal — broadband non-harmonic energy during any position change on a mono room microphone, which also hears fret noise, hand noise and room response — not an isolated measurement of the wrap-wire friction pulse train, and the candidate set is too thin to license a shipped gain either way. A close-miked solo slide/bend capture built to isolate the mechanism, or a published squeak-level measurement, would close it.

## 2026-09-04 — the refit around the two-way junction converged, and was held back for the ear

What was measured. The staged fitter's previous solver (one-sided finite-difference least squares, a tight per-stage evaluation budget) often stopped on its own derivative probe rather than converging, because the scorer's harmonics term is not smooth at the step size that probe used: resampling a render through a fine pitch sweep shows the term jumping between competing spectral peaks at up to 470 times its own typical step-to-step variation. Replaced with a bounded compass search (full poll of a step in every free coordinate, best-of-poll accepted, step halved on failure), which ran to its own step floor rather than a budget on every stage of a fresh 919-evaluation run around the current two-way-junction engine. It converged and beat the shipping calibration on all four splits (training -10.4%, held-out validation -6.9%, flat top -13.0%, the frozen 188-row test -13.6%).

What was decided. Not adopted. On every low-E row of the benchmark the recorded fundamental decays at 5.95-8.44 dB/s and the shipping model at 8.76-13.47 dB/s; the refit's low E decays at 16.41-18.58 dB/s — roughly twice the shipping model's own already-too-fast rate, moving further from the recorded target even as the pooled decay descriptor the fitter optimises improves overall. Eleven engine regressions also fail, including a cross-rate decay-uniformity bound and the vibrato wheel's own depth-accuracy bound. A level-matched A/B (shipping against the refit, steel and nylon) was rendered and sent to the user with an unread key, since the corpus and the engine's own pinned physics disagree about the direction; whatever the listener says is the answer for adoption, recorded as chosen by ear. Two values were newly frozen in the optimiser as part of this work (longitudinalGain, a 2026-09-01 listening verdict the corpus itself disagrees with; and longitudinalQ, inert while that gain is zero), which the fitter's own documentation now states plainly rather than leaving implicit.
