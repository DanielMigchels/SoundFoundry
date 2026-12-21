# Host and processing safety

## Purpose

Make the plugin usable locally in REAPER with safe processing, durable settings and predictable real-time and offline behavior.

## ADDED Requirements

### Requirement: Free local VST3
The product SHALL run as a Windows VST3 in REAPER without an account, paid service or mandatory internet connection, and SHALL be free to use.

#### Scenario: Offline first use
- **WHEN** a user installs the plugin and launches REAPER with networking disabled and no account
- **THEN** the plugin can be instantiated and all locally implemented processing used

### Requirement: REAPER parameter automation
User-facing processing controls and module bypasses SHALL be exposed for REAPER automation with stable parameter identities across compatible releases.

#### Scenario: Record and replay automation
- **WHEN** a user records a control change in REAPER, saves and reopens the project, and plays it back
- **THEN** the control follows the saved envelope and the resulting change is audible without opening the GUI

### Requirement: Persist user settings
The instance SHALL save and restore source, style, controls, module and comparison states, output ceiling, and adaptive state where available.

#### Scenario: Restore multiple instances
- **WHEN** a project with two differently configured instances is saved and reopened
- **THEN** each instance restores its own settings without overwriting the other

### Requirement: Audio-thread safety
The audio callback SHALL perform no blocking I/O, locks, heap allocations or unbounded work, including during parameter changes, preset switches and state transitions.

#### Scenario: Stress processing
- **WHEN** automated source, preset and control changes are exercised over ten minutes
- **THEN** audio-thread instrumentation records zero allocations, locks or blocking I/O

### Requirement: Predictable processing cost
Processing SHALL have bounded per-block work for every preset, module combination and adaptation state.

#### Scenario: Reference performance
- **WHEN** one stereo instance runs at 48 kHz with 128-sample blocks and its most expensive supported settings for ten minutes on a documented Windows x64 reference machine with a 3 GHz or faster CPU
- **THEN** audio processing takes less than 20% of the block duration at the 99th percentile and reports no callback overruns in the test harness

### Requirement: Correct latency
The plugin SHALL report its current processing latency to the host and align its own bypass with processed audio.

#### Scenario: Impulse alignment
- **WHEN** an impulse is processed through the enabled path and the plugin's bypass with comparison trim at unity
- **THEN** their arrival times differ by at most one sample and the host-reported latency matches the enabled path within one sample

### Requirement: Safe gain and finite audio
The plugin SHALL bound gain, avoid non-finite output and prevent abrupt changes on preset, module or bypass switches. Invalid input SHALL be sanitized and exposed as a diagnostic rather than silently treated as valid analysis.

#### Scenario: Invalid samples
- **WHEN** an input block contains NaN or infinity
- **THEN** output samples remain finite, the affected samples are excluded from analysis and an invalid-input diagnostic is made available

#### Scenario: Transition under signal
- **WHEN** a preset or bypass is switched during sustained audio
- **THEN** the transition is smoothed and output remains finite, with no switch-induced discontinuity greater than 0.1 full-scale amplitude between adjacent samples beyond the unswitched signal's largest adjacent-sample change

### Requirement: Stable offline rendering
The plugin SHALL produce reproducible offline output from identical saved state, audio, automation and render conditions, independent of wall-clock time or network access.

#### Scenario: Render without the GUI
- **WHEN** the same REAPER project is rendered twice offline without opening the plugin GUI
- **THEN** output is sample-identical for identical inputs, render range, host settings and plugin version
