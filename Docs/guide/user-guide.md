# Acustra user guide

Acustra is an acoustic steel-string guitar for VST®3, CLAP and Audio Unit
hosts, with a standalone app. Every note is synthesised in real time from six
physical string models, a measured bridge and a measurement-derived body;
there are no recorded samples. This guide covers version 1.6.3.

## Install

Each package is named `Acustra-<version>-build.<number>-<platform>-<arch>`.
Next to it, `-SHA256SUMS.txt` lists the package's SHA-256 checksums and
`.manifest.json` records the build it came from.

### macOS (VST3, CLAP, Audio Unit, standalone)

The architecture in the file name says where it runs: `arm64` on Apple
silicon, `universal` on Apple silicon and Intel. Acustra is built for
macOS 11 or later.

- **Installer (`.pkg`)**: open it and follow the steps. It installs
  `Acustra.vst3` to `/Library/Audio/Plug-Ins/VST3/`,
  `Acustra.component` to `/Library/Audio/Plug-Ins/Components/`,
  `Acustra.clap` to `/Library/Audio/Plug-Ins/CLAP/`,
  `Acustra.app` to `/Applications/`, and this guide with the licence
  files to `/Library/Application Support/Acustra/Documentation/`.
- **Archive (`.zip`)**: it holds the same folders. Copy each bundle to
  the folder named above.

macOS checks a downloaded installer when it is opened. Bundles unpacked
from a downloaded archive keep the download's quarantine flag, so macOS
checks each of them too when it is first opened or loaded; bundles the
installer puts in place carry no such flag. A build that Apple has not
notarized fails the check: macOS reports that it cannot verify the
developer, and a host may refuse to load the plug-in.

### Windows (VST3, CLAP, standalone; 64-bit)

Unzip the `.zip`. Copy the folder `VST3/Acustra.vst3` into
`C:\Program Files\Common Files\VST3\` and `CLAP/Acustra.clap` into
`C:\Program Files\Common Files\CLAP\`. The standalone app is
`Standalone/Acustra.exe` and runs from any folder. Windows SmartScreen
may stop a downloaded app that is not Authenticode-signed before it runs.

### Linux (VST3, CLAP, standalone; x86-64)

Unpack the `.tar.gz`. Copy the folder `VST3/Acustra.vst3` into `~/.vst3/`
(for your user) or `/usr/lib/vst3/` (for every user), and `CLAP/Acustra.clap`
into `~/.clap/` or `/usr/lib/clap/`. The standalone app
is `Standalone/Acustra`. Both need the system's FreeType and fontconfig
libraries, and the app needs ALSA.

### Uninstall

Delete `Acustra.vst3`, `Acustra.clap`, `Acustra.component` and `Acustra.app`
from the folders above (and, on macOS, `/Library/Application Support/Acustra/`).

## First sound

1. In your host, rescan plug-ins if it does not find Acustra, then put
   Acustra on an instrument track and arm the track for MIDI.
2. Play anything from E2 to C6 (MIDI 40-84) in standard tuning. Notes a
   guitar in the chosen tuning cannot fret are ignored. This guide calls
   middle C (MIDI 60) C4; the on-screen keyboard's labels and the panel's
   legend count it as C3, so their octave numbers are one lower.
3. With no keyboard attached, click the on-screen keyboard at the bottom of
   the window. When it has keyboard focus the computer keys A to K play C5
   to C6 (MIDI 72-84, the keys labelled C4 to C5), with W, E, T, Y and U
   the sharps.

In the standalone app, click **Options** at the top of its window, choose
**Audio/MIDI Settings...**, pick an audio output and make sure your MIDI
keyboard is ticked under the MIDI inputs. The same menu saves and loads
the app's state.

A new instance starts as a spruce Dreadnought in standard tuning, played
with the fingers and heard through the stereo microphones, with a little
of the under-saddle piezo beneath them and a small room around them.

## Factory presets

The host's program or preset menu lists eight factory presets, the same
settings as the Rack Extension's factory patches. A preset sets the guitar,
player and capture controls, turns Sustain off and returns the piezo blend
to NORMAL. FINGERS and CHORDS keep their current settings so the plug-in
latency stays the same. The standalone app has no preset menu.

| Preset | Guitar | Tuning | Playing | Capture |
| --- | --- | --- | --- | --- |
| Dreadnought Steel | Dreadnought, spruce | Standard | Finger | Stereo mic, a little piezo |
| Parlor Steel Fingerstyle | Parlor, mahogany | Standard | Finger | Stereo mic |
| Mahogany Steel Thumb | Auditorium, mahogany | Standard | Thumb | Stereo mic |
| Jumbo Steel Pick | Jumbo, spruce | Standard | Pick | Stereo mic |
| Palm Muted Steel Pick | Dreadnought, mahogany | Standard | Pick | Stereo mic |
| DADGAD Mono Mic | Dreadnought, mahogany | DADGAD | Finger | Mono mic |
| Open G Slide-ready | Auditorium, mahogany | Open G | Finger | Stereo mic |
| Piezo Stage Steel | Dreadnought, spruce | Standard | Pick | Piezo |

Two of them name a gesture that MIDI plays rather than a control: palm
muting is the bridge hand on CC2, and sliding needs a wide pitch-bend
range, set with RPN 0 (12 semitones in the slide demo). In the Rack
Extension these are its Bridge Hand and Bend Range knobs.

## The panel

The host can automate the sound controls, including **Invert Piezo Blend**.
FINGERS, CHORDS, PANIC and the panel view are manual controls. Drag a corner
to resize the window while keeping its proportions.

**Top bar**

- **FINGERS** (Finger Lookahead, off): holds every note back 50 ms so
  the fretting hand sees it coming. A finger that must change fret on a
  string then lets go of the old note and slides there before the pluck,
  rather than with it; the slide's level follows Release Noise. Every note
  sounds 50 ms later, which the host compensates on playback.
- **SUSTAIN** (off): lets every released note ring as the sustain pedal
  does, on every MIDI channel, until its string is needed or the switch is
  turned off.
- **CHORDS** (Gather Chords, off): gathers keys pressed within 30 ms of
  each other into one chord, fretted and strummed as a guitarist would;
  every note then sounds 30 ms later, which the host compensates on
  playback.
- **PANIC**: stops every string at once, clears the sustain pedal and
  returns the strum keyswitches to automatic.

**Guitar**

The body includes gentle damping from a fixed playing posture: contact with
the torso and forearm lets resonances settle sooner. This is always active
and separate from the Mute control's damping of the strings.

- **Construction**: Dreadnought, Auditorium or Parlor, each with a spruce
  top, sets Body Shape and Body Material together; the label reads
  CONSTRUCTION / CUSTOM when they match none of the three.
- **Body Shape** (Dreadnought): Parlor, Auditorium, Dreadnought or Jumbo,
  compact to large; changes the body's resonances and sustain.
- **Body Material** (Spruce): Spruce, Mahogany or Maple soundboard.
- **Tuning** (Standard): Standard, Drop D, DADGAD or Open G; each retunes
  the six strings themselves.

**Player**

- **Picking** (Finger): Finger is balanced, Pick crisp and nearer the
  bridge, Thumb rounder and nearer the neck.
- **String Age** (15 %): fresh strings at 0, worn and darker strings at
  100 %.
- **Pluck Position** (28 %): near the bridge at 0%, farther toward the neck
  as you turn it up. The Pick plays at 0.40 of the Finger's distance from the
  bridge and the Thumb at about twice it.
- **Touch** (58 %): softer, darker contact at 0, harder and brighter at
  100 %.
- **Release Noise** (10 %): the damping hand's contact as a note ends and
  faint noise from fingers sliding on wound strings; 0 adds none, 50 % is
  the nominal level, 100 % twice it.

**Capture & Output**

- **Capture** (Stereo mic): the stereo body microphones, one mono body
  microphone, or the under-saddle piezo through its preamp. Mono mic and
  Piezo send the same signal to both channels.
- **Body** (82 %): how strongly the microphones hear the body (0 still
  keeps it audible); the piezo ignores it.
- **Stereo** (62 %): width between the two microphones; Mono mic and Piezo
  ignore it.
- **Piezo** (20 %): the piezo mixed in beneath the microphones; no effect
  when Capture is Piezo.
- **Room** (10 %): a small studio's reflections around the microphones; 0
  is dry once the room has rung out; the piezo never hears it.
- **Output** (0 dB): final level, -24 to +6 dB.

**Rear panel**

Click **BACK** to see the pickup routing. If adding Piezo makes the low
notes sound hollow, play the same chord while toggling **INVERT**. Keep
the position that gives the chord more body. This reverses only the
pickup mixed into the microphones. With Piezo at zero there is no blend
to change. Piezo-only capture and the separate Piezo output keep their
polarity. Click **FRONT** to return.

**Strings display**: the six strings, the highest at the top. Filled
markers are held frets, outlined markers released notes, and blue-green
open markers sympathetic vibration. The legend repeats the keyswitches
and the wheels' roles.

## Playing

**Range.** Each string reaches its twentieth fret, so each tuning has its
own range: E2-C6 (Standard; MIDI 40-84), D2-C6 (Drop D; 38-84) and D2-A#5
(DADGAD and Open G; 38-82). Anything outside it is ignored. The on-screen keyboard spans D2-C6 (MIDI 38-84);
its labels count middle C as C3, so its top key reads C5.

**Fingering.** Each note is fretted where a hand already on the neck
reaches it, on an open string or the lowest fret when it has the choice. A
key held down keeps its string, so notes held together ring together on
separate strings. A line played legato, each key let go a moment after the
next goes down, stays on its string instead: once one overlap shorter than
0.15 s has shown a line, the next note within a major third takes the last
note's string unless a free string is already under the hand. A chord
change played with the keys overlapping is fretted where the hand is: a
chord that no hand could hold beside the last chord's keys takes their
strings, and those notes end as the new chord sounds. A key held on its
own, a bass or a tune's note, still keeps its string.

**Velocity** is how hard the string is plucked. At ordinary playing levels,
raising MIDI velocity from 72 to 100 gives an accent of about 5–6 dB on the
factory Finger, Pick and Thumb patches. Repeated strums at one velocity keep
a steady level, apart from the natural
differences of stroke direction and strings still ringing. **Release velocity** sets
how firmly the hand damps the string: 64 is nominal, softer key-ups ring
up to about twice as long, firmer ones about half; it also sets the
level of Release Noise.

**Key-up.** A released note keeps ringing for a 32nd note at the song's
tempo (62.5 ms at 120 BPM) before the hand damps it, so the same note
played again in that time continues the ringing string. Hold the key or
use sustain for longer. As the hand damps a fretted note its pitch falls
toward the fret below, as a lifting fingertip lets it on a guitar: as
GuitarSet's players' notes do, hardly at first, then by up to 80 cents as
the note dies away; open strings do not fall.

**Chords and strums.** Notes that arrive together are fretted as one
chord shape and strummed, low to high on a downstroke. The pick meets each
string a few milliseconds early or late, as a real strum does, so one
stroke is never quite the next and the first string heard is not always
the lowest. A strum within a
dotted eighth of the previous one (0.375 s at 120 BPM) is the hand's
return and goes the other way; after a longer gap it is a downstroke
again. The pick strikes the first and last strings of a stroke a little
more lightly than those between them, and an upstroke leans slightly
toward the treble strings. With Picking on Finger, a chord of three or four
strings is not strummed: the thumb and fingers pluck it together, a few
milliseconds apart, and it does not count as a stroke; five or six strings
are brushed as a strum, and a direction keyswitch makes every chord a
strum. A strum across a string the chord leaves out gives that string a
short muted tick, as the fretting hand keeps it quiet. Notes played by hand
arrive a little apart and are plucked one by one, not strummed. While they
keep arriving within 30 ms of each other the chord is still fretted as one
hand holds it, and a note that has to change string for that is plucked
again there. Turn on CHORDS to gather them into one chord before any of it
sounds, at the cost of 30 ms latency.

**Picking.** With Picking on Pick, single notes alternate down and up
by the same rule, as one hand with the strums: eighth and sixteenth notes
alternate, quarter notes and the first note after a rest are downstrokes.
Two notes played together, a power chord say, are one small stroke: the
pick reaches one string about a hundredth of a second before the other. A
small stroke crosses each string more slowly than a full six-string one,
as a strumming hand does. Ordinary Finger and Thumb single notes pluck
toward the palm; an explicit strum key supplies its own direction.

**Keyswitches** below the guitar's range latch the stroke direction on
every channel, whichever channel sends them, until the next keyswitch or
PANIC: MIDI 24 makes every strum (and, with a pick, every picked note) a
downstroke, 25 an upstroke and 26 returns to automatic. A forced direction
sweeps even a two-note Finger/Thumb chord. They never sound. The panel's legend names them
**C0**, **C#0** and **D0**, counting middle C as C3; with middle C as C4,
as in the rest of this guide, they are C1, C#1 and D1.

**Strum keys.** To strum from a keyboard, hold a chord with one hand and
play the rhythm on two keys with the other: MIDI 29 (**F0** on the panel)
strums every key held on its channel downward, 30 (**F#0**) upward, at the
strum key's own velocity, under Finger, Thumb or Pick. The first strum key
switches on Keys mode: from then on a key only frets its string and sounds
at the next strum key, so a chord can be changed ahead of the beat. C0, C#0
or D0 switches Keys mode off; PANIC does too. A strum key with nothing held
plays nothing; one held string still follows the explicit down/up direction.
Strum keys need no CHORDS and add no latency, and work the
same in the Rack Extension.

**Sustain switch and sustain pedal.** CC64 holds released notes on its
channel until pedal-up; SUSTAIN does the same on every channel. They hold
independently, so a note stays held while either holds it. Neither catches
a key-up whose 32nd-note window has already started. Turning the switch
off damps the held notes as a pedal-up does; PANIC leaves the switch as it
is.

**Wheels and controllers.**

- **Mod wheel (CC1)**: vibrato from the fretting hand, fast and shallow
  at first, slower and deeper as the wheel opens, up to 20 cents. Open
  strings take none.
- **Pitch bend**: a slide, the fretting hand moving along the neck. The
  range is 2 semitones unless the controller sets another (RPN 0, up to
  96).
- **Mute (CC2)**: the picking hand resting by the saddle, damping and darkening
  the strings as pressure rises. PANIC and Reset All Controllers leave it
  where it is, so a controller left at full pressure keeps the strings
  muted until it moves.
- **CC65 and CC84**: a slur instead of a new pluck. With CC65 on, send
  CC84 with the held note's number, then the new note, up to an octave
  away on the same string: the string moves to the new fret without being
  plucked again. Anything else is plucked as usual.

## MIDI implementation

All sixteen channels are independent unless an MPE zone is set, except
that CC1, CC2 and the strum keyswitches act on the whole instrument
whichever channel sends them.

| Message | What it does |
| --- | --- |
| Note On / Off | Pluck, with velocity as force; release velocity sets the damping |
| Notes 24-26 | Stroke-direction keyswitches (strums, and picked notes under Pick): C0, C#0, D0 as the panel names them (C1-D1 with middle C as C4) |
| Note 27 | Sustain latch (D#0) |
| Notes 29-30 | Strum keys: F0 strums the held keys down, F#0 up; the first latches Keys mode |
| Notes 31-35 | G0 Fret Move, G#0 Finger Slap (upper bout), A0 Palm Knock (lower bout), A#0 Fist Knock (side), B0 Finger Knock (upper bout) |
| Note 12 | C−1 Palm Slap (lower bout) |
| Pitch bend | Slide; 2 semitones by default (RPN 0 sets 0-96) |
| CC1 | Vibrato |
| CC2 | Mute: picking-hand damping at the saddle |
| CC64 | Sustain pedal, per channel |
| CC65 + CC84 | Slur the held note to the next Note On |
| CC74 | MPE member channels: that note's pluck position |
| Channel pressure | MPE member channels: lowers that note's vibrato depth |
| RPN 0 / RPN 6 | Pitch-bend range / MPE lower zone (RPN 6 on channel 1) |
| CC120 | All Sound Off |
| CC121 | Reset All Controllers (lifts the pedal, not CC2) |
| CC123-127 | All Notes Off; CC126 = 6 on channel 1 gives each string its own channel, CC127 ends that |
| Program change, polyphonic pressure | Ignored |

The six basic guitar noises are synthesized one-shots. Velocity shapes each
contact's force, colour and duration, and each new hit varies the contact,
including the small timing differences between fingers in a slap. They
follow Capture, Room and Output and can play over a held chord. The fret
movement is deliberately quiet; softer velocity gives a slower, quieter
slide and harder velocity a faster, brighter one. Key-up does not cut a
gesture short. Existing performance keys remain at their original pitches.

These are synthesized contact and friction gestures, with no recorded
samples or finite sample-selection bank. Body locations change the effective
force/moment coupling and contact character; they are approximations rather
than measured responses at those exact tap points. G#0 now plays the finger
slap in place of the earlier review's fret tap.

**MPE.** RPN 6 on channel 1 creates a lower zone: channel 1 then manages
the member channels above it (default bend 2 semitones on the manager, 48
on members). A member's bend pushes its string across the fret, as a
bend does, rather than sliding. The zone is not saved with a session;
MPE controllers usually send it again when they connect.

## Outputs and latency

- **Main** (stereo): whatever Capture selects, with the piezo beneath it
  at the Piezo level.
- **Piezo** (mono, optional): the piezo alone, whatever Capture selects. In
  a VST3 host enable the second output in the track's output or bus
  settings; an Audio Unit host always sees both outputs.

Acustra reports seven sensor-alignment samples plus approximately 2 ms of
output look-ahead: 103 samples at 48 kHz. CHORDS adds 30 ms (1543 samples
total at 48 kHz); FINGERS adds 50 ms (2503 samples total, or 3943 with both).
Hosts compensate this delay on playback; live playing hears it.

## CPU

Every string is computed live, so the load rises with the number of
ringing strings, the sample rate and smaller buffers. In the project's
timing run of 11 October 2026, a six-string chord re-picked again and
again at 96 kHz with 32-sample buffers did not always finish in time. If
you hear crackles, raise the buffer size or work at 44.1 or 48 kHz.

## Licences and trademarks

Acustra's source is available under the PolyForm Noncommercial License 1.0.0,
and official builds may be used for any purpose, including making music
commercially (`LICENSE`). Acustra is built with
JUCE, includes code and data from others, and adapts measurements
published under CC BY 4.0; `THIRD_PARTY_NOTICES.md` and the `ThirdParty`
folder beside this guide give their credits and licences.

VST is a registered trademark of Steinberg Media Technologies GmbH.
