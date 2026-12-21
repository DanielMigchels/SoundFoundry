# SoundFoundry: controls and build notes

See the [illustrated user manual](../README.md) for installation, input
calibration, preset selection and a REAPER mixing walkthrough.

SoundFoundry is an experimental Windows x64 VST3 channel strip. It now includes
the phase-one processing surface and a phase-two adaptive preview, but it is
not yet a fully verified release. Presets are editable starting points, not
mixing or mastering guarantees.

The plugin provides source/style presets, musical controls, tone EQ, high- and
low-pass filters, a noise gate, compressor, vocal de-esser, saturation,
distortion, delay, reverb, stereo width and panning, limiter, output gain, peak and
gain-reduction metering, comparison, and adaptive output trim. It includes a
custom GUI, host automation/state parameters, user-confirmed stereo sidechain
processing, and persistence for adaptive state.
The VST3 wrapper reports effect tails and exposes offline-render state to keep
adaptive changes frozen during offline renders.

## Using the editor

![Input trim and level check examples](../screenshots/level-check.png)

**Input Trim** is an automatable -24 to +24 dB adjustment before the main
detector, effects and comparison, independent of the external sidechain.
It defaults to 0 dB and survives preset changes. **Level Check** shows
400 ms stereo RMS plus the selected trim. **Set Level** sets trim once to
the smaller of the correction to -18 dBFS RMS and the correction to a
-3 dBFS sample peak, bounded by the knob range. It is unavailable during
warm-up, invalid audio or input at or below -60 dBFS RMS. **0 dB** restores
unity. The IN peak and correlation meters measure the original signal.

Choose **Source** and **Style** at the top of the rack. The 50 sources are
grouped into Vocals, Keys & Synths, Drums, Guitars & Bass, and Mix & Ensemble.
Each has 12 styles. For example, try **Lead vocals / Rock lead** for presence,
**Backing vocals / Tucked behind** for a softer supporting layer, or **Organ /
Pipe organ hall** for an extended low end and long room decay. These process
recorded audio; they don't generate instruments. All vocal sources have an
optional starting variant on the Musical and Voice pages.

On **Space**, **Pan** shifts the stereo image from 100% left through center
to 100% right. It pans the mid signal with a constant-power curve while
retaining the stereo side signal, so center is unchanged and width is preserved.
Pan is automatable, remains set when changing presets and can be reset on its
own.

On **Musical**, drag **Intimate - Harsh** horizontally or use the wheel.
Click the center to return to the unmodified sound. At -100%, Intimate adds
1.5 dB of lows, cuts highs by 3.5 dB, raises the compressor threshold by
4 dB, reduces saturation and distortion drive by 6 dB and halves delay and
reverb mixes. At +100%, Harsh reverses the EQ, compression and drive offsets
but leaves the space mixes alone. The master bus uses half the adjustment.
Offsets are smoothed and bounded; they don't overwrite knobs or enable
bypassed modules. Musical **Reset** also centers the slider.

An **Edited** label marks changes to the preset. Loading another preset asks
for confirmation if it would discard those edits. The style numbers in the
editor correspond to the host's Style 1 through Style 12. Existing source
and style indices are preserved, but check any **normalized automation** of
these selectors from earlier builds because the ranges have expanded.
For exact settings, `src\Sources.h` defines the starting EQ, filters,
compression and width; `src\Presets.h` applies each style's offsets and
named overrides to that source.

Drag a knob up or down, or use the mouse wheel. Hold **Shift** for fine
adjustments. Amber switches indicate active modules. **Reset** restores only
the named module; **Reset locks** releases adaptive locks without reloading
the preset. Cancel a prompt with **Cancel**, Escape or a right-click.

The needle shows gate and compressor gain reduction in dB. The adjacent
meters show input/output sample peaks in dBFS and input stereo correlation.
The graph shows the EQ and filter response, not a live spectrum. **Compare**
auditions the trimmed dry input; adjust its trim on the Master page. When the match
indicator is off, only manual trim applies.

**Known gaps:** REAPER routing, mono layouts, saved-project/reopen behavior,
offline repeatability, listening quality, and real-time performance have not
been verified in REAPER. The plugin currently declares stereo main and
sidechain buses; mono host layouts are not implemented. Level matching has
unit coverage but not host acceptance; the editor has been exercised in a
local DPF harness, not REAPER. Delay/reverb tails are tested in DSP but not in REAPER.
Cross-instance assistance is intentionally outside this implementation.

Build and run the local checks on Windows with CMake, Git, and Visual Studio
C++ Build Tools:

```powershell
cmake -S SoundFoundry -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The VST3 bundle is `build\bin\SoundFoundry.vst3`. The pinned DPF dependency is
patched locally to report VST3 effect-tail length and offline-render mode; the
patch is applied idempotently by CMake and is stored in `patches`.
On Windows, CMake fetches the two OpenGL headers required by NanoVG from
pinned Khronos revisions and verifies their SHA-256 checksums.

## Build and release on GitHub

**Build** runs on pull requests and pushes to `main`. It builds and tests
the Windows x64 VST3 and uploads the ZIP as an Actions artifact. Pushing
a tag does not publish a release.

To publish, choose **Actions > Release > Run workflow**, select the branch
and enter an unused version such as `1.2.3` (no `v`, each number 0-255).
The same build runs with that plugin version. On success, GitHub creates
`v1.2.3` at the selected commit and publishes `SoundFoundry-v1.2.3-Windows-x64.zip`
on the Releases page. Existing tags are not overwritten.

DPF is distributed under the ISC license. Release archives include `DPF-LICENSE`
and `LICENSE-DejaVuSans.ttf.txt` for the editor's embedded typeface.
