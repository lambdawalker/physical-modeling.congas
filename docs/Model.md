# Cuero's sound model

[Playing and installation](../README.md) · [Hear the three trios](../Demos/Trios.wav) · [Hear the stroke sequence](../Demos/Strokes.wav) · [Browse the profiles](../Screenshots/Profiles.png)

## What to listen for

In [Trios.wav](../Demos/Trios.wav), a low drum, a middle drum and a high drum each get one open stroke at velocity 100. Each group lasts 3.3 seconds. Classic starts at 0.0 s, Studio at 3.3 s and Stand at 6.6 s. The same dry microphone settings and gain apply throughout. Notice how much longer the Stand conga rings and how high the Studio lead sits.

[Strokes.wav](../Demos/Strokes.wav) uses one second per classic stroke. The tenth example plays an open tone and closes it after 65 ms, so you can hear what the choke does. [Cuero.wav](../Demos/Cuero.wav) uses the default three drums and a short original [MIDI arrangement](../Demos/Cuero.mid) at 100 BPM. All demonstrations are synthesized. There is no reference audio in the repository or installer.

## Physical model

For the new [hand gestures](../README.md#hand-gestures), each contact supplies its own area, level, noise and mode weights. All gestures use the open strike as the reference radius, or the explicit X/Y point. Their residual hold is zero. Pressure, hold time, final pressure and release shape govern damping. Press reapplies this envelope without an impulse or sympathetic excitation. Rub adds a finite train of friction impulses. Classic strokes retain their original offsets and damping.

Each drum retains its vibration through subsequent hits. Sixteen head resonators use radial shapes sampled from Bessel functions, including a split pair of the first non-axisymmetric mode. The open pitch anchors that pair. A lower axisymmetric mode responds strongly to a center stroke. Two resonances approximate the open air column and two represent the shell. [The generator](https://github.com/lambdawalker/physical-modeling.pulso.common/blob/main/tools/membrane.py) reconstructs the [mode table](https://github.com/lambdawalker/physical-modeling.pulso.common/blob/main/include/pm/dsp/radial_modes.hpp).

- **Geometry and tuning.** At fixed tension, pitch varies inversely with diameter and with the square root of head mass. The tuning control scales frequency by semitones. Stiffness stretches higher partials. Lug imbalance splits the paired modes. Shell height, belly, temperature and the opening affect the air resonances. Compact shells reduce cavity drive.
- **Hand contact.** A stroke sets a nominal radius, area, damping, noise and high-mode emphasis. The hand's position and angle project signed impulses onto individual mode shapes. A broad palm attenuates high spatial frequencies. Slaps have delayed fingertip contact. Flams use a second impulse, while rubs use a short series of friction impulses. A hard attack briefly stretches the membrane.
- **Damping.** Each sample rotates the resonator state, then attenuates it by its own loss and the current hand pressure. The pressure ramp moves from initial to final pressure after a hold. The loss depends on the contact radius and shape of each mode. A muted stroke also has its own damping. Opening the hand cannot restore lost energy. CC1 takes over from the current pressure over 5 ms.
- **Performance.** Velocity, hand choice, seeded variations, aim drift and a short-term fatigue state affect each new contact. Microtiming and swing affect sequenced notes. The same strike sequence and seed at a fixed rate are repeatable. The engine uses fixed voice storage, with no per-hit sample buffers.
- **Recording path.** Each microphone applies distance attenuation, angle response and a frequency roll-off. Sympathetic excitation acts on the drums before mixing. Bleed mixes the other close microphones. The room uses a four-line feedback delay network. The stereo build sums all drums and the return. Cuero Multi starts with One mix. By instrument uses seven drum pairs and Room on pair 8. By mic adds seven B pickups on pairs 9–15. See the [pair map](../README.md#cuero-multi-routing).

This is a reduced modal approximation. The shell and air filters, hand coupling constants and microphone responses are listening choices. The model does not solve a three-dimensional fluid field or the full nonlinear deformation of a hide. Head motion in the editor is exaggerated and slowed for visibility. Model names describe sources of inspiration and imply no endorsement.

## Dimensions and musical references

The default 30-inch shells follow the LP Classic family, with an [11-inch quinto](https://www.lpmusic.com/products/lp522x-classic-11-quinto/), [11¾-inch conga](https://www.lpmusic.com/products/lp559x-classic-11-3-4-conga/) and [12½-inch tumba](https://www.lpmusic.com/products/lp552x-classic-12-1-2-tumba/). The smaller and larger ends draw on the [Galaxy 9¾-inch requinto](https://www.lpmusic.com/products/lp811z-galaxy-9-3-4-requinto/), [Giovanni Palladium series](https://www.lpmusic.com/drums/giovanni/), [Meinl 13-inch Floatune](https://meinlpercussion.com/en/products/fl13nt-m6259.html) and [11-inch Compact](https://www.lpmusic.com/products/lp825-giovanni-11-compact-conga/).

Diameter is independent of tuning. A player can tune a smaller head below a larger one. Default pitches, effective shell dimensions, secondary partials, head loads and damping are model settings unless an observation is explicitly listed below. The Ash, Bahia, Solar, Pocket, Matanzas and Havana designs explore other constructions. The [profile table](../Source/Controls.hpp) records each starting value.

[Pulpo Audio's D’Pinga Congas](http://pulpoaudio.pulponet.de/?page_id=174) informed the per-drum controls, articulation coverage and pattern workflow. The basic heel, toe, slap and open pattern follows [Rhythm Notes' tumbao lesson](https://rhythmnotes.net/tumbao-rhythm-on-congas/). The two-bar variations are original studies, including low-drum answers and a high-drum call. They are starting points for editing.

## Measured anchors

The Studio presets use isolated MIDI triggers from an audition of the [Native Instruments Cuba library](https://docs.native-instruments.com/pdf-guides/spotlight_collection/Cuba_Manual_English_29_06_2021.pdf). The available patch contained other sounds. MIDI notes 48, 60 and 72 consistently produced the three pitched attacks below across four velocities and repeats. Low, mid and high are inferred roles. There is no claim that all notes in that patch are labeled conga strokes. The three direct measurements repeated after reconnecting.

Thirteen demonstration soundtracks were screened for dominant frequencies, companion peaks, attack brightness and decay. Six stable groups informed the last six profiles. For video fits, the count is the number of candidate onsets within 7 Hz of the target that passed the decay filter. Fast passages, speech, resonant rooms and other instruments can bias the estimates. The Stage voice isolates a frequency cluster in a multi-drum performance, so its physical size is an assumption.

| Profile | Reference or MIDI | Candidate fits | Reference peak | Model peak | Reference decay | Model decay |
|---|---|---:|---:|---:|---:|---:|
| Studio Low | 48 | — | 219 Hz | 220 Hz | 0.75–0.92 s | 0.77 s |
| Studio Mid | 60 | — | 264 Hz | 265 Hz | 0.55–0.61 s | 0.58 s |
| Studio High | 72 | — | 388 Hz | 389 Hz | 0.54–0.55 s | 0.54 s |
| Stand Quinto | [Gear4music 11″](https://www.youtube.com/watch?v=TOJ5DSv7CXg) | 11 | 173 Hz | 174 Hz | 0.95 s | 0.91 s |
| Stand Conga | [Gear4music 11¾″](https://www.youtube.com/watch?v=kD4qigx4KY0) | 27 | 158 Hz | 158 Hz | 1.24 s | 1.17 s |
| Stand Tumba | [Gear4music 12½″](https://www.youtube.com/watch?v=RM246YdVbDc) | 20 | 148 Hz | 148 Hz | 1.10 s | 1.05 s |
| Performer 12.5 | [LP Performer](https://www.youtube.com/watch?v=Vtm5l1hJQB0) | 59 | 185 Hz | 186 Hz | 0.76 s | 0.75 s |
| Patio Quinto | [Quinto sound test](https://www.youtube.com/watch?v=dYkE9jnQfx0) | 15 | 231 Hz | 232 Hz | 0.50 s | 0.52 s |
| Stage Conga | [Karl Perazzo demo](https://www.youtube.com/watch?v=0rwg48uq2ok) | 31 | 275 Hz | 276 Hz | 0.62 s | 0.64 s |

**Reading the table.** A peak is the strongest frequency in the analysis window. The grid spacing is 1 Hz through zero padding. That spacing overstates the true precision of short, moving drum tones. Decay is an extrapolation of time to a 60 dB amplitude loss. The video values use median slopes from isolated segments. The Studio ranges come from observed early envelope drops across velocity probes. The model estimates fit 10 ms levels between 30 and 360 ms at velocity 100.

The [fitted voicings](../Source/Membrane.hpp) adjust three companion modes and strike weights. For example the Studio Mid has a prominent 311 Hz component beside 264 Hz, while Performer has a weaker component near 300 Hz beside 185 Hz. The Stand profiles retain less treble than the bright edited videos. Matching open-tone peaks and approximate decay cannot establish a match for every articulation or velocity.

## Reproduce the checks

From the repository root, run `scripts/test.sh` and then `uv run Source/tools/measure.py`. This drives the standalone engine renderer at 48 kHz. Supply a short local audio or video path to analyze a reference with PyAV. It prints candidate onsets, frequencies and decay estimates. Compare only like strokes and listen to the originals before changing the profile. Run `uv run Source/tools/demo.py` to rebuild the three WAVs and MIDI file with Python's standard library.

The C++ regression suite exercises 27 profiles × 15 classic strokes, weak and strong hits, live damping, delayed contacts, choke, controller precedence, control endpoints, transport, MIDI export, variable block sizes and 22.05–192 kHz stress cases. It checks for differences when a control is active. An audible or realistic difference still needs a listening test. The optional hosted smoke test checks the actual stereo VST3 and is separate from the renderer.
