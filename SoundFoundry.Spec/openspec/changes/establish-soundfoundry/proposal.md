# Proposal

## Why

Mixing often starts with repetitive setup, but automatic tools can obscure decisions or demand a separate analysis pass. SoundFoundry aims to provide useful, editable starting points immediately while respecting the engineer's judgment and the audio actually available to each instance.

## What Changes

- Specify a free, local Windows VST3 for REAPER, with source/style presets, EQ, dynamics, saturation, distortion, delay, reverb and stereo enhancement, plus approachable controls, bypass, metering, automation and persistent settings.
- Specify a later, explainable adaptation lifecycle that runs while audio plays, settles, honors manual edits and can relearn without a mandatory listen-and-apply step.
- Specify safe, deterministic processing and informed, user-controlled sidechain assistance; defer cross-instance and whole-mix assistance.
- Specify clear module controls, EQ and stereo feedback, and a GUI design step before interface implementation; include high- and low-pass filters and a noise gate in phase one.
- Stage delivery: first a dependable preset-driven strip with these effects covering every requested source and style, then adaptive analysis and expanded processing, and finally cross-track assistance.
- Establish measurable acceptance scenarios and a separate, level-matched listening evaluation. Presets are starting points, not guarantees of a professional master or an automatically mixed song.

## Capabilities

### New Capabilities

- `source-processing`: Source/style selection, musical controls, modules, master processing and comparison.
- `adaptive-setup`: Input-driven adaptation, manual priority, settling, relearning and deterministic state.
- `host-safety`: Local availability, REAPER integration, persistence, real-time safety and rendering.
- `sidechain-assistance`: Input-aware guidance and user-confirmed routing boundaries.

### Modified Capabilities

None.

## Impact

An experimental channel-strip VST3 prototype exists; it is not the completed phase-one plugin. Future work affects DSP, a VST3 GUI, REAPER integration, build and test tooling, and dependency attribution. C++ and DPF are used provisionally, subject to the design's compatibility and licensing gates; the SoundFoundry source license is MIT.
