# SoundFoundry

SoundFoundry is a stereo channel strip for recorded audio. Put one instance on
a track or bus, set the input level, then choose a sound and adjust it in the mix.
This experimental Windows x64 VST3 has not been verified in REAPER.

![SoundFoundry on Lead vocals, Rock lead, with the input in range](screenshots/rack.png)

## 1. Open it in REAPER

1. Download the Windows x64 ZIP from [Releases](https://github.com/DanielMigchels/SoundFoundry/releases)
   and extract it. Copy the **entire `SoundFoundry.vst3` folder** to
   `C:\Program Files\Common Files\VST3`.
2. In REAPER, open **Options > Preferences > Plug-ins > VST** and rescan.
3. Click **FX** on a track with audio, search for **SoundFoundry**, and add it.
   Start with your monitors turned down and loop a loud, representative section.

## 2. Check the input

Watch **Level Check** at the top left. Click **Set Level** once, or drag
**Input Trim** up or down to adjust by hand. **0 dB** removes the trim.
The setting stays put when you change presets.

![Level Check: low at -29.9 dBFS, in range after a +11.9 dB boost, and high at -9.2 dBFS](screenshots/level-check.png)

| Gauge | What to do |
|---|---|
| **No signal** | Play at least 400 ms of audio. Check the track and routing if it stays dark. |
| **Low** | Raise Input Trim, or use Set Level. Avoid boosting a pause or a noise floor. |
| **In range** | Start mixing. Green is -21 to -15 dBFS RMS, centered on -18. |
| **High / Peak high** | Lower Input Trim. A short peak can be too hot even when the average is low. |
| **Peak limit** | Leave the average low. Boosting more would eat into the space reserved for peaks. |

The gauge shows the last 400 ms of stereo input at the selected trim. **Set
Level** aims for -18 dBFS RMS with 3 dB of headroom for the measured peaks,
within the -24 to +24 dB trim range. It doesn't ride the gain or predict later
peaks. This is a starting level for the effects, not a final loudness target.
**IN** shows peaks *before* trim. If it says **CLIP**, check the source:
turning down the plugin can't repair a clipped recording.

## 3. Choose a sound

Pick **Source**, then **Style**. Each of the 50 sources has 12 starting
styles. Try **Lead vocals / Rock lead**, **Backing vocals / Tucked behind**
or **Organ / Warm drawbars**. **Edited** means you've changed the preset;
choose **Cancel** to keep your edits when prompted.

![Source browser with vocals, keyboards, drums, guitars, bass and ensembles](screenshots/sources.png)

On **Musical**, slide toward **Intimate** for a warmer, closer sound or
**Harsh** for more bite and compression. Click the center to remove the
offset without losing knob edits. Drag knobs vertically or scroll; hold
**Shift** for fine control. Amber **ON** switches are active. **Reset**
restores just that module.

| Page | Use it for |
|---|---|
| Musical | Shape low-end body, clarity and dynamics. Vocal variants are optional. |
| EQ & Filters | Cut rumble or excess highs. The graph shows the EQ curve, not a spectrum. |
| Dynamics | Gate quiet passages and compress peaks. The needle shows their combined gain reduction. |
| Character | Add saturation or distortion, then compensate with that module's output. |
| Space | Blend delay and reverb, adjust stereo width, and shift the stereo image with Pan. |
| Voice | Tame sharp S sounds with the de-esser. |
| Master | Adjust output gain, sample-peak ceiling, dry comparison trim and external sidechain. |

## 4. Compare and finish

Click **Compare** to hear the trimmed input without the effects. **Match ready**
means level matching is available. Otherwise use **Master > Dry Trim**.
Click **Dry** to return to processing. If **OUT** clips, lower **Master >
Output Gain**. Use the REAPER fader to balance the track against the song.
On **Space**, **Pan** runs from 100% left through a neutral center to 100%
right. It shifts the mid signal along a constant-power curve while retaining
the stereo side (width) signal; center leaves the image unchanged. Pan is
preserved when switching presets.

**Adaptive** is optional and separate from Input Trim. It learns an output
adjustment during playback. **Relearn** starts over from the current settings;
**Reset Locks** releases manual locks. For kick-triggered bass compression,
send the kick's channels 1/2 to the bass track's 3/4 in REAPER, enable the
compressor on the bass, then confirm **Master > Sidechain**.

Screenshots show the native editor with a test signal. The plugin requires
stereo buses. Back up projects before trying a new experimental build.
Release archives include the MIT license, `DPF-LICENSE` and
`LICENSE-DejaVuSans.ttf.txt`.
