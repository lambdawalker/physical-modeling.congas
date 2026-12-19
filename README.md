# Cuero

**Download Cuero** · [Windows x64 (.exe)](https://lambdawalker.github.io/physical-modeling.pulso/download/Cuero/windows/) · [macOS universal (.dmg)](https://lambdawalker.github.io/physical-modeling.pulso/download/Cuero/macos/) · [Debian / Ubuntu amd64 (.deb)](https://lambdawalker.github.io/physical-modeling.pulso/download/Cuero/linux/)

[Open the Cuero guide](https://lambdawalker.github.io/physical-modeling.pulso.congas/) · [All Pulso instruments](https://lambdawalker.github.io/physical-modeling.pulso/)

A physically modeled conga family for VST3 and standalone performance. Start with a conga, tumba and quinto. Add up to four more drums, from a pocket drum and a requinto to a 14-inch super tumba. All 27 profiles use the same synthesis engine. There is no sample library to install.

[Hear eight bars](Demos/Cuero.wav) · [Download the MIDI](Demos/Cuero.mid) · [Compare three tunings](Demos/Trios.wav) · [Player guide](Source/standalone/PLAY.txt) · [Model and measurements](docs/Model.md) · [Roadmap](docs/Roadmap.md)

![Cuero's three default drums, surface controls, hand gesture selector and playable keyboard](Screenshots/Viewport.png)

[Model + I/O and output pairs](#modeling-and-capture) · [Pulso feature guide](https://github.com/lambdawalker/physical-modeling.pulso/blob/main/docs/roadmap.md)

## Microphones, effects and 3D navigation

Open **Mic + FX** in the upper left of the viewport. The microphone follows the selected slot and shares its controls with the mixer.

- **Dynamic** emphasizes the impact and body of a hit.
- **Condenser** brings out the first edge and high-frequency detail.
- **Ribbon** rounds the attack and adds warmth at close range.

Start at the same distance and angle when comparing models. Turn a knob by dragging vertically or click its number, type a value and press Enter. Use **Bypass FX** to compare processing while keeping the mic and the existing room sound.

Low cut, tone and compression operate on each source with shared settings. Reverb adds a stereo tail with adjustable decay. Echo has time in milliseconds and feedback. Both returns start at zero. In either split mode, listen to the Room output for the returns. The new controls are available for host automation.

In 3D, drag the middle mouse button to orbit, hold Shift while dragging it to pan, and use Ctrl with the middle button or the wheel to zoom. Home resets the view when the editor has keyboard focus. Left and right buttons retain the playing gestures.

### Virtual studio

**Mics** gives each selected source two microphone paths. On paired engines the controls apply to both channels. A starts on Classic and B starts off. With Radiation enabled, Classic A uses an omnidirectional reference. For placement, select Omni, Cardioid, Supercardioid or Figure 8. The model controls the capsule color independently. Start with Cardioid at 24 cm and a 0° angle. Drag the polar plot horizontally for azimuth and vertically for elevation. Shift-drag changes the distance. These edits move the capsule in the 3D view. Orbiting the camera never changes the mix.

- Azimuth 0° faces the player. Positive angles move right. Elevation +90° is above the source. Angle rotates the capsule off axis. Face away reverses the aim. On the 2D plot the bright dot shows placement and amber indicates negative polarity. In the 3D overlay amber identifies A, teal identifies B and lavender indicates reversed polarity.
- Select a pickup pattern on B to enable the second mic. Try a close dynamic and a more distant ribbon. Mute either channel to hear the other. Flip B changes polarity. With two physical patterns, Align delays each earlier path to the corresponding later arrival. The pair feeds the existing source pan and bus.
- **Shape** controls attack and sustain, drive, a peaking EQ with adjustable frequency and Q, compression and a stereo-linked sample peak limiter. The limiter is off at 0 dB. A negative ceiling enables it. The input compressor is the same control as on Strip.
- **Space** selects Booth, Wood, Stone or Hall. Raise Early for the first wall reflections and IR mix for the later synthetic stereo response. Reverb adds a separate diffuse tail. Set Echo above zero, then choose Free for milliseconds or a tempo division. T means triplet and D means dotted. The clock follows host tempo when available, then the internal tempo or 120 BPM. Bypass FX leaves the microphones and original instrument ambience active.
- **Compare** switches between two editor memories for the current source and shared effects. Switch to B, edit, then click A to return. Copy overwrites the other memory. Level match uses a smoothed RMS estimate for each source before the room returns. It cannot match a muted mic or compensate for a deep polar null. Allow several hits to settle.
- Save and load three user slots separately for All, Mics, Inserts or Space. Saved presets are shared across Pulso editors on the same account. Only the current settings live in host automation. A/B scratch memories last until the editor closes. No operation changes a tuning, note map or execution profile.

With **Radiation** enabled, each capsule receives separate contributions from the parts of the instrument that produce sound. Distance and angle affect their arrival and tone. The drawing compresses long distances. Built-in rooms are synthetic. **Custom IR** uses a WAV you supply.

## Execution profiles

Click the small rectangle above a key to edit it without playing it. Scroll to reach any MIDI note from 0 to 127. The color at the tip matches the destination in the instrument selector. Play the key itself to audition the result.

**Studio** starts with the live controls. **Rock**, **Cha-cha**, **Salsa** and **Timba** each suggest a different fingering for C2–B2 (MIDI 36–47). They are editable maps. You supply the rhythm. Changing an assignment affects only the current layout.

Choose the drum, hand gesture, surface, pressure and release independently. Try **Salsa** on the white keys. C2 and D2 play heel and toe, E2 plays a closed slap, F2 plays an open tone on the first drum, and G2 moves the open tone to the second. The open tone uses flat fingers, no pressure, and an ellipse centered at (64, 16) with radii of 10 and 3. Its long axis follows the nearby rim.

**Edit on the 3D model.** With the key editor open, the amber point marks the saved offset before MIDI movement. The teal area shows the variation shape, radii and angle from **Position**. Click or drag on the assigned drum to move the point without playing a note. A new click can select another playable face. A drag stays on the face where it started. Middle-drag to orbit, Shift + middle-drag to pan and scroll to zoom. If the point is hidden, rotate the model to bring it into view. Use **Copy** first to edit just this key.

![A custom execution projected onto the 3D instrument and its square position map](Screenshots/Execution.png)

- Select a destination or execution with the arrows to assign it, or click **Assign** to accept the displayed pair. **Silence** disables a key. **Default** restores that layout's original behavior for the key.
- Slots 01–08 start with factory executions. Edits affect every key using that execution, even in another layout. **Copy** assigns a free slot from 09–16 to the selected key for independent editing. **Rename** accepts up to 12 printable ASCII characters. Press Enter to save. Click **Reset** twice to restore the shared execution.
- On **Position**, drag the point or set each coordinate from 0 to 127. Choose an ellipse or rectangle, adjust the two radii independently and rotate the area. Zero fixes an axis before rotation. Both radii at zero disable position variation. Each note adds the channel's signed movement to the offset, then samples within both the area and the playable bounds.

### MIDI input for assigned keys

| Mode | X | Y |
| --- | --- | --- |
| Switches (default) | CC102, negative if CC112 ≥ 64 | CC103, negative if CC113 ≥ 64 |
| Bipolar | CC102 − 64 | CC103 − 64 |
| Separate | CC102 − CC112 | CC103 − CC113 |

Select the mode on **MIDI input**. It applies to every layout in the instance. CC121 resets movement on that channel. The host saves the maps and profiles with the project. Standalone keeps the mappings with the kit.

## Editing controls

The top bar shows the full preset name and an abbreviation on each numbered slot. The piano shows note names and octaves alongside the typing shortcuts. MIDI note 60 is C4.

Drag a knob up or down. Click its number once to type in the displayed unit. Press **Enter** to apply or **Esc** to cancel. A dim **CC --** is unassigned. Click any CC badge, type a controller number from 0 to 119 and press **Enter**. Press **Delete** while editing a badge to clear its override and restore any available factory mapping.

Drag the amber center up or down to change a value. Drag the teal outer ring to change its variation, or click either number to type. At 0% the ring is off. A depth of 25% on a 0–100 control allows 60 to range from 35 to 85. The engine picks a new value for each strike or movement and leaves the knob at its base setting.

Use Gesture, X, Y and Pressure to the left of the piano. Gesture selects the hand shape. X and Y place the strike. Pressure sets the damping. Set Velocity on Surface, Decay on Play and Microtiming on Groove. The release controls stay independent.

### Surface point

Drag the amber point beside the piano. Click X or Y to type a coordinate. The arrow opens a larger view with separate sliders for X and Y variation. Click either teal percentage to type it or its badge to assign a controller. Right-click the pad to center it. Right-click a slider to reset that axis.

Choose the ellipse for a rounded area or the rectangle for independent X and Y movement. The teal area stays within the current surface. Set one slider to zero to move along a line, or both to zero to repeat the same target.

## Hand gestures

Select a drum and use **Hand gesture** beside the piano. Click its name to hear it. Keep the target fixed and switch between Palm and Slap, then keep Slap and move from the center to the edge. For a muted slap, raise Pressure and lengthen Hold on **Release**. Switching gestures leaves the radius, X/Y target, resting hand and pressure envelope alone.

Send **CC110** on the drum channel (1–7) before playing the first key of its octave. The fixed notes below play that gesture directly on the drum channel, regardless of the current selection.

| Dial | Gesture | CC110 | Fixed note | Contact |
|---|---|---|---|---|
| 1 | Flat fingers | 0–18 | 16 | Even finger contact, a good starting sound |
| 2 | Palm | 19–36 | 17 | A wide, soft contact that favors low modes |
| 3 | Heel | 37–54 | 18 | A compact strike with the base of the palm |
| 4 | Fingertips | 55–73 | 19 | Narrow, light contact |
| 5 | Slap | 74–91 | 20 | A sharp attack with a delayed finger snap |
| 6 | Press | 92–109 | 21 | Reapply pressure to a ringing head without a new attack |
| 7 | Rub | 110–127 | 22 | A short series of friction pulses controlled by Slide speed |

**Press** needs a sounding head and some pressure. Try 70% Pressure, a short Hold, a 50 ms Release and zero Final pressure. Play note 16, then note 21 a moment later. A press on a silent drum stays silent.

**Compatibility.** The host parameter *Hand gesture* uses zero to follow the original stroke parameter. The initial open tone is shown as Flat fingers. CC26 recalls a classic stroke with its original placement and damping. Use the gesture arrows or CC110 to resume independent control. Fixed strokes and factory phrases still play as recorded. New kits store gestures and edited steps in version 2 and can load version 1. Surface takes and exported steps use fixed notes, so later selections leave them intact.

## Play the surface

Open **Surface** and choose **Head**, **Rim** or **Shell** to focus the camera. Click the instrument or set X, Y and Velocity and press **Strike**. On a head, X runs left to right and Y runs near to far, relative to the drum. The center is (64, 64). Coordinates outside the disk land on its edge. On the rim and shell, X wraps around the drum with the seam at the back and Y runs bottom to top. Drag to orbit without triggering a stroke.

The teal ring marks the target and amber shows a hit. Rotation and Spread turn and separate the four modeled finger contacts. The gesture determines how the hand contacts the selected surface. **Place damper** lets you click a separate point on the head (purple). Click **Aim strike** to return to hitting. Try holding Pressure high and moving Damp X during a ringing hit, then vary hold and release on the Release page. Right-click the placement button to clear the point.

| Factory MIDI | Action |
|---|---|
| CC104 | 0–42 Head, 43–84 Rim, 85–127 Shell |
| CC102, CC103 | Strike X and Y, each 0–127. Any of CC102–104 enables positioning on the note channel. |
| CC108, CC109 | Finger rotation and spread on the head. Defaults are 64 and 48. |
| Note On | Velocity sets impact strength. Send coordinates before each note that changes location. |
| CC106, CC107 | Damp X and Y on the drum's own channel. CC1 controls pressure. |
| CC20, CC121 | CC20 returns to the original position control. CC121 clears the channel's target and damper. |

Try CC104 = 0, CC102 = 29, CC103 = 81, then note 36 at velocity 105 on channel 1. Send CC106 = 80 and CC107 = 86 with pressure applied to change the tail. Without position messages, existing MIDI uses the original model. Surface coordinates travel in MIDI and are independent of the saved gesture.

**Record MIDI** captures editor strikes, hand placement and pressure. **Stop & save** writes `~/.cuero/surface1.mid` for library slot 1, replacing that slot's previous take. Play it with the same kit, preserve channels and enable factory CCs. Learned assignments take priority. This recording is separate from the Steps pattern.

## First minute

1. Tap **Q** for an open conga, **A** for the low answer and **R** for a closed slap. Play **W E R E W E Q Q** as straight eighth notes. That gives you heel, toe, slap, toe, heel, toe and two open tones.
2. Press **X** for two bars of marcha. **C V B N M** play the other five phrases. A DAW may reserve some letter keys. MIDI and the on-screen piano also work.
3. Try **Library → Studio trio** for a higher tuning or **Stand trio** for a lower, longer ring. **Five-drum family** adds the requinto and super tumba. Loading a factory arrangement replaces the current controls and edited groove. Save the current kit first if you want to keep it.
4. Click a drum number to select it and its computer keyboard pair. Click the profile name for the [alphabetical picker](Screenshots/Profiles.png). Drag the key bed sideways to reach high notes. The first key of each octave plays the selected gesture. Click the gesture name to audition it.
5. In **Release**, set pressure near 80%, final pressure at zero, hold near 5 ms and release near 45 ms. Compare that with a hold of 180 ms. Move CC1 during a stroke to take over damping.

Drag the view to rotate or scroll to zoom. Click the drum to strike it at that point. Right-click the head for a slap. Drag a microphone to adjust angle and distance. The cube switches between the 3D rack and a lighter pad view. The other icons control vibration, hands and microphones. The Play page puts the variation controls next to their targets.

## Install

Starting with **1.3.0**, each release has its own VST3 ID and filename. After a rescan, select **Cuero 1.3.0** or **Cuero Multi 1.3.0** in your DAW. Keep the previous pair during setup so projects can reopen the plug-ins they used. Choose removal only if you no longer need that pair. Older releases share the original IDs, so keep one unversioned pair for those projects. The standalone app updates in place.

See [all Cuero releases](https://github.com/lambdawalker/physical-modeling.pulso.congas/releases) for older versions and portable packages. The release includes `SHA256SUMS` for package verification.

Get a completed [Actions build](https://github.com/lambdawalker/physical-modeling.pulso.congas/actions/workflows/release.yml). The `cuero-packages` artifact holds Linux and Windows installers and the three portable standalone archives. The `cuero-macos-installer` artifact contains the Mac installer. The `listening-guide` artifact opens offline in a browser. GitHub requires sign-in to download workflow artifacts.

| System | Install | Standalone |
|---|---|---|
| Linux x86-64 | Use `sudo apt install ./Cuero-1.3.0-Linux-amd64.deb` on Debian or Ubuntu, or extract the VST3 ZIP to `~/.vst3`. Change the package path with `sudo dpkg-reconfigure cuero-congas`. | Run `cuero` or unpack the tarball and keep SDL2 beside the executable. |
| Windows x64 | Run the unsigned Setup executable. Choose a writable VST3 folder your host scans. | Run Cuero from the Start menu or extract the portable ZIP with its DLL. |
| macOS 11+ on Intel or Apple silicon | Open the DMG and run Install Cuero. The installer is ad hoc signed and unnotarized. | Run `~/Applications/Cuero.app` or unpack the universal app ZIP. |

Rescan the chosen VST3 folder. **Cuero** mixes stereo. In By instrument mode, **Cuero Multi** sends drums 1–7 to stereo pairs 1–7 and the wet room to pair 8. Enable extra buses in the DAW. Both editions share the same controls. Standalone MIDI uses ALSA, WinMM or Core MIDI. The standalone app requests stereo audio at 48 kHz.

## Note map

Conga, tumba and quinto start on MIDI **36**, **48** and **60**. The four additional drums start on **72**, **84**, **96** and **108**. A note's octave selects the drum regardless of MIDI channel. Host octave labels vary.

| Offset | Stroke | First row | Second row |
|---|---|---|---|
| 0 | Selector, initially open | Q | A |
| 1 | Heel | W | S |
| 2 | Toe or fingertip | E | D |
| 3 | Closed slap | R | F |
| 4 | Bass | T | G |
| 5 | Muted tone | Y | H |
| 6 | Open slap | U | J |
| 7 | Touch | I | K |
| 8 | Rim | O | L |
| 9 | Choke | P | Z |
| 10 | Press bend | piano or MIDI | piano or MIDI |
| 11 | Flam | piano or MIDI | piano or MIDI |

Notes **24–27** use channels 1–7 to address the drum directly. They trigger muted slap, shell tap, finger rub and fixed open in that order. Each of the 15 classic strokes is also available in pad view. Choke silences residual vibration on that drum. Note-off lets it ring.

Notes **30–35** play Marcha, Son 2-3, Son 3-2, Bolero, Cha-cha and Guaguancó. These are two-bar playing studies. The [Steps editor](Screenshots/Steps.png) uses 32 sixteenth notes per drum. Click an empty cell to insert the selected stroke, right-click to erase, then change velocity or timing. A first edit copies the current factory pattern. **Groove** switches between internal tempo and the host transport. The six trigger notes always recall the original phrases. Use the loop to hear your edited pattern.

## Controllers and recall

| CC | Function |
|---|---|
| 1 | Hand pressure, with a 5 ms live takeover |
| 7, 10 | Level and pan |
| 20, 21 | Strike radius and hand angle |
| 22–25 | Release time, hold, final pressure, curve |
| 26 | Recall a classic stroke by `floor(value × 15 / 128)` |
| 27–29 | Hand choice, palm cup, finger snap |
| 110 | Hand gesture, numbered 1–7 as above |
| 64 | Additional damping when unassigned. Channel pressure and key pressure also damp the head. |

Factory controllers follow each drum's channel. **Library → MIDI Learn** binds the next touched parameter to a CC number across channels. Up to 16 learned assignments override conflicting factory controls. **Clear MIDI assignments** restores the factory map if enabled.

Library stores eight numbered kits under `~/.cuero` or the Windows user profile. They include drum settings, the grid and MIDI assignments. **Drag or save MIDI** writes a two-bar file there with the current swing and microtiming. Open notes use key 27 to play correctly when the gesture changes. Import it on a track that preserves MIDI channels.

## Build and verify

Install [uv](https://docs.astral.sh/uv/getting-started/installation/) for the Python tools. Run scripts with `uv run`. The first run can download the interpreter and dependencies declared in each script.

Clone with `git clone --recursive` or initialize an existing checkout with `git submodule update --init --recursive`. The Linux plug-in needs a C++20 compiler, GNU Make, pkg-config, Cairo, X11/XCB, Xext, Xrandr, OpenGL and EGL development files. The Linux graphics build targets SSE4.2. The [workflow](.github/workflows/release.yml) lists the Ubuntu packages, compiler and pinned cross-build dependencies.

```sh
make -C Source -j2 vst3
make -C Source -j2 MULTI=1 vst3
scripts/test.sh
uv run scripts/check-vst3.py bin
uv run Source/tools/demo.py
```

The two bundles appear under `bin/`. Run `uv run Source/tests/host.py bin/Cuero-1.3.0.vst3` with Pedalboard, mido and NumPy to check the hosted instrument. The C++ tests cover all profiles, stroke selection, control changes, output buses, timing, rates, kit recall and interaction geometry. [Measurement instructions](docs/Model.md) describe the optional analysis tools.

For portable builds on Linux, install the workflow toolchain and `uv`, set `DEPS` to a new temporary directory, run `Source/standalone/setup.sh` once, then `scripts/build.sh` and `packaging/linux-windows.sh`. The native macOS job combines the two architectures and checks both VST3s and the installer. Pushing to main builds artifacts. A matching version tag is required for publishing release assets. Run `scripts/site.sh` for the static listening guide and a self-contained `Downloads/Cuero-Listening-Guide.html` that works offline. The Pages workflow is a manual deployment.

Built with [DPF](https://github.com/DISTRHO/DPF), [bgfx](https://github.com/bkaradzic/bgfx) and SDL2. The Linux VST3 uses an off-screen bgfx view. Standalone apps and the portable plug-in editors draw the same 3D geometry in software. Audio runs independently. See [LICENSE](LICENSE) and the third-party notices in the packages.

## Shared Pulso dependencies

After cloning or pulling, run `git submodule update --init --recursive` from this repository. The product pins [Common](https://github.com/lambdawalker/physical-modeling.pulso.common) for DSP, MIDI, editor and build code and [Art](https://github.com/lambdawalker/physical-modeling.pulso.art) for procedural 3D models. Both are build-time dependencies under `Source/vendor/pulso/`. No separate library installation is needed to play the instrument.

## Modeling and capture

Open **Model + I/O** beside **Mic + FX** in Cuero 1.2.0. Start with the factory map. To compare one control, keep velocity fixed and turn off Player humanization and variation.

- **Separate touch and aim.** Use Flat fingers and strike near the outer head. Keep your aim fixed. Set the final pressure to zero, then lengthen the hold in Release.
- **Move the resting hand.** In Bodies, select Part 1, play MIDI 36 and raise Pressure. Drag the damper toward the rim. The strike point on the key stays in place.
- **Play two hands.** In Player enable Two hands and Alternate. Compare left and right touch on repeated eighths. Set both strengths equal to isolate the effect of touch.

**Two hands** enables separate strength, scatter and touch. **Alternate** changes hand choice during quick repetitions. A key's execution profile still selects the gesture. Turning off **Persistence** restarts the struck resonators on the next hit.

**Inspect** shows the spectrum and a slow-motion illustration of a mode. Switch on **Pickup 3D** under Outputs to see how each microphone faces the source. For a measured room, choose **Import WAV** in the plug-in or drop a WAV on the standalone window. Enable **Custom IR** and raise **IR level**.

### Cuero Multi routing

Open **Outputs**, leave **Independent outs** on and click the route name. Each number below is a stereo pair in your DAW.

| Route | What to connect |
| --- | --- |
| One mix | Pair 1 carries the complete mix by default. The standard VST3 and standalone always use stereo. |
| By instrument | Drums 1–7 use pairs 1–7. Room uses pair 8. |
| By mic | A stays on the original part pairs. B uses pairs 9–15 in the same order. Room stays on 8. |

Select **Live stage** on the current strip to activate B. If the host shows fewer than 15 pairs, rescan Multi and enable the additional returns. To restore the older split layout, select **By instrument**.

[Physical model](docs/Model.md) · [Controls and IR formats](https://github.com/lambdawalker/physical-modeling.pulso.common/blob/main/docs/Modeling.md) · [Compare takes in Escenario](https://github.com/lambdawalker/physical-modeling.pulso/blob/main/docs/escenario.md#compare-and-listen)
