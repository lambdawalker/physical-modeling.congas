# Cuero roadmap

[Player guide](../README.md) · [Current sound model and measurements](Model.md)

These 22 proposals explore how a conguero shapes a phrase with both hands. The first five focus on the sound and feel of playing. The remaining ideas cover the instrument, performance tools and recording. The list records the original research questions. Some now have working controls.

## What you can play today

[Model + I/O](../README.md#modeling-and-capture) gives the hands separate strength, scatter and touch. Alternate chooses hands by timing. The damper pad applies one resting contact. A full reach solver and individually tracked fingers remain open questions. Humidity and Wear adjust the material model. Player styles include Relaxed and Aggressive.

A and B already have independent pickup settings and [Multi returns](../README.md#cuero-multi-routing). Inspect displays the spectrum and illustrates membrane modes. The [offline lab](https://github.com/lambdawalker/physical-modeling.pulso/blob/main/docs/escenario.md) compares references and the [shared stage](https://github.com/lambdawalker/physical-modeling.pulso/blob/main/docs/escenario.md#build-and-listen) supplies room and overhead mics. The proposals below go further than those tools.

## First five priorities

| Order | Proposal | What to build | How to hear the difference |
|---|---|---|---|
| 1 | **Independent hands** | Track contact position, pressure and release separately for each hand. Let one hand rest on the head while the other strikes. | Repeat a right-hand open tone while gradually lifting the left palm. Listen for more sustain as contact eases. |
| 2 | **Individual finger contacts** | Extend the delayed slap contact into several fingertip impulses. Vary their spacing, force and landing positions with hand shape. | Compare a tight slap, a loose slap and a finger roll at the same velocity. |
| 3 | **Nonlinear membrane tension** | Extend the current pitch transient so tension responds to membrane displacement and the vibration left by a previous hit. | Play a soft-to-hard crescendo, then a fast double hit. Listen for how the pitch rises and settles after each attack. |
| 4 | **Articulation calibration** | Extend the open-tone measurements to every stroke at several velocities. Compare attack, dominant frequencies, decay and variation across repeated hits against isolated recordings. | Level-match the reference and model, then compare heel, toe, slap and open strokes in a marcha. |
| 5 | **Virtual conguero** | Track which drum each hand can reach, how long it needs to travel and when it can prepare the next stroke. Use that information to suggest playable sticking. | Speed up a fill across conga, tumba and quinto. Listen for natural hand changes and check that a resting hand stays available for damping when needed. |

## Sound and physical modeling

These four follow-up ideas have high priority for the sound model.

| Proposal | Playing goal |
|---|---|
| **Head conditioning** | Explore how humidity, moisture, skin age and wear affect tuning, attack and damping. Compare a dry, taut head with a more compliant one. |
| **Drum tilt and floor clearance** | Model the gap between the drum's foot and the floor. Let the player lift one side to change bass projection and air resonance without retuning the head. |
| **Lug-by-lug tuning** | Extend the existing lug imbalance control with individual tension adjustments. Let uneven tension produce beating and differences between strikes around the rim. |
| **Detailed friction** | Extend the finger rub with continuous pressure and slide speed for short squeaks, longer glides and the sustained moose call. |

## Performance and realism

| Proposal | Playing goal |
|---|---|
| **Player personalities** | Offer editable traditional Cuban, salsa, jazz, aggressive and relaxed starting points for timing, accents, hand choice and touch. |
| **Dynamic rolls** | Sustain alternating strokes while controlling speed, acceleration and intensity independently. |
| **Clave-aware improvisation** | Generate editable variations and fills that follow the selected clave direction and resolve into the next bar. |
| **Additional rhythms** | Add Mozambique, songo, timba, guajira, bembé and rumba variations to the pattern library. |
| **MPE support** | Use MIDI Polyphonic Expression to control pressure, position and movement independently for overlapping notes. |
| **MIDI mapping presets** | Offer General MIDI, electronic drum pad and custom controller layouts alongside Cuero's existing note map. |

## Studio and interface

| Proposal | Playing goal |
|---|---|
| **Dual microphones** | Position separate top and bottom microphones. Adjust distance, polarity and relative delay, then check the blend in mono. |
| **Room microphones** | Move a stereo microphone pair around the rack to control the balance of direct sound, room reflections and stereo width. |
| **Tuning assistant** | Show the nearest musical note and pitch offset for each drum. Suggest intervals across the rack and let players audition the result. |
| **Realistic hand animation** | Animate individual fingers, wrist rotation, palm contact and resting hands from the same contact events that drive the sound. |
| **Membrane visualization** | Use the resonators' amplitudes and phases to show which parts of the head are moving and where vibration dies away. Keep motion optional. |
| **Performance recorder** | Capture a live take with its timing, velocities and controller gestures, then drag the MIDI into a DAW. Keep this separate from pattern export. |
| **CPU quality selector** | Offer Eco, Standard and Studio settings. Measure the audio cost of each with one, three and seven active drums, independently of 3D graphics. |

## Listening and performance checks

Use the [stroke sequence](../Demos/Strokes.wav), [three tunings](../Demos/Trios.wav) and [eight-bar MIDI performance](../Demos/Cuero.mid) as repeatable starting points. For each experiment, keep the kit, velocity and variation seed fixed, listen to the dry sound first, then compare it in the full phrase. Check CPU use with the editor closed and with animation enabled so Cuero stays practical alongside other instruments.
