# Source processing

## Purpose

Give each instance an immediate, editable source-appropriate starting sound without claiming access to other tracks.

## ADDED Requirements

### Requirement: Immediate starting sound
Phase one SHALL apply an audible, source-appropriate preset as soon as the user selects a source and style, without requiring an analysis pass or confirmation.

#### Scenario: Selection before playback
- **WHEN** a user inserts the plugin and chooses a source and style before starting transport
- **THEN** the selected preset's processing is active on the first input audio and its controls are immediately editable

#### Scenario: Starting point, not guarantee
- **WHEN** the user inspects a preset
- **THEN** the interface describes it as a starting point and does not promise a professional master or a complete mix

### Requirement: Complete initial catalog
Phase one SHALL offer all of the source and style choices in the design's preset catalog. A source without a listed style SHALL have at least one named starting preset.

#### Scenario: Catalog enumeration
- **WHEN** the catalog is enumerated
- **THEN** it includes the 50 sources in the design, including keys, organ, lead vocals and backing vocals, with 12 named, independently selectable styles per source

#### Scenario: Source-specific styles
- **WHEN** the user switches from lead vocals to backing vocals, or from keys to organ
- **THEN** the source browser and style list show the selected source and its own processing choices, and the selected style changes actual processing rather than just the label

#### Scenario: Guitar processing
- **WHEN** a user selects distorted metal guitar
- **THEN** the interface identifies it as processing an existing guitar signal and does not claim to simulate an amplifier

### Requirement: Musical controls
Each source SHALL expose a small set of labeled, continuously adjustable musical controls appropriate to that source, as specified in the design's catalog.

#### Scenario: Adjustment during playback
- **WHEN** the user changes a source's musical control while audio is playing
- **THEN** the processing responds smoothly without requiring playback to stop or a new analysis pass

### Requirement: Intimate to Harsh
Every source SHALL offer an automatable Intimate-to-Harsh slider with a neutral midpoint. The slider SHALL respect module bypass and preserve manual knob settings.

#### Scenario: Return to the edited sound
- **WHEN** the user adjusts the slider towards either end and returns it to center
- **THEN** the intensity offsets disappear without reloading the preset, losing edits or activating bypassed effects

#### Scenario: Reset intensity
- **WHEN** a user confirms a Musical reset or loads a new source or style
- **THEN** the slider returns to neutral

### Requirement: Processing and module bypass
Phase one SHALL provide EQ, high- and low-pass filters, a noise gate, dynamics, saturation, distortion, delay, reverb and stereo enhancement, with individual bypass for each processing module. Each effect SHALL be available for every source, with editable controls; presets MAY leave effects bypassed. Module states and settings SHALL be visible and saved.

#### Scenario: Bypass a module
- **WHEN** the user bypasses the dynamics module
- **THEN** its processing is removed while other enabled modules remain active

#### Scenario: Shape a vocal with saturation
- **WHEN** the user enables saturation on a vocal source and adjusts its drive
- **THEN** the vocal is processed by saturation and the setting can be adjusted or bypassed independently of the other modules

#### Scenario: Add ambience to an instrumental
- **WHEN** the user enables reverb on an instrumental source and adjusts its wet/dry mix and time
- **THEN** the reverb is audible and adjustable without requiring another plugin

### Requirement: Module reset
Each processing module SHALL offer a reset to its settings in the currently selected preset. The plugin SHALL request confirmation before discarding manual changes; a declined reset SHALL leave settings unchanged. Host automation retains priority over reset values.

#### Scenario: Reset a module
- **WHEN** a user confirms resetting a manually adjusted module without overriding host automation
- **THEN** its controls and bypass state return to the selected preset's settings without resetting other modules

### Requirement: Input level check
The plugin SHALL provide an automatable input trim from -24 to +24 dB, initially 0 dB, before the main detector, dry comparison and effects. It SHALL preserve trim across source and style changes, leave the external sidechain unchanged and show a trimmed 400 ms stereo RMS gauge separately from the original input peak.

#### Scenario: Set the operating level
- **WHEN** the user clicks Set Level with valid audio above -60 dBFS RMS
- **THEN** the plugin sets trim once to approach -18 dBFS RMS within its trim limits, reserving 3 dB of headroom for measured peaks where possible, and indicates whether the result is within 3 dB of the reference or constrained by peaks

#### Scenario: Insufficient signal
- **WHEN** the analysis window is incomplete, invalid or silent
- **THEN** the gauge indicates no signal, Set Level is unavailable and the existing trim is unchanged

### Requirement: Processing feedback
The phase-one GUI SHALL show the EQ response, labeled input and output clipping indicators, and a stereo correlation meter with a labeled measurement point. The correlation meter SHALL indicate when it is unavailable, including for a mono host input or insufficient signal, and SHALL NOT imply that correlation alone guarantees mono compatibility.

#### Scenario: Inspect processing feedback
- **WHEN** a user adjusts EQ while processing a stereo signal with sufficient level
- **THEN** the EQ response display reflects the applied settings and the correlation meter displays the measured stereo correlation

#### Scenario: Correlation unavailable
- **WHEN** the host input is mono or the signal is insufficient to calculate correlation
- **THEN** the meter indicates that correlation is unavailable rather than displaying a valid measurement

#### Scenario: Input or output clips
- **WHEN** the measured input or output reaches or exceeds digital full scale
- **THEN** the corresponding clipping indicator is shown

### Requirement: Effect controls and tails
Saturation and distortion SHALL each provide adjustable drive and output level. Delay and reverb SHALL each provide adjustable time and wet/dry mix. Control ranges and preset mappings SHALL be documented. Delay and reverb tails SHALL continue during normal playback and be included in offline renders within the selected render range.

#### Scenario: Delay and reverb tails
- **WHEN** input stops after a signal has excited an enabled delay or reverb
- **THEN** its tail continues during playback and is rendered when the selected offline render range includes that tail

### Requirement: Filters and noise gate
Phase one SHALL provide high- and low-pass filters with independently adjustable cutoff and bypass, and a noise gate with adjustable threshold, attack and release. Their settings SHALL be automatable and saved. Presets MAY leave these processors bypassed.

#### Scenario: Shape a drum recording
- **WHEN** a user enables the high-pass filter and noise gate on a drum source
- **THEN** the filter attenuates frequencies below its cutoff and the gate attenuates audio below its threshold according to its timing settings

### Requirement: Stereo enhancement
Phase one SHALL provide a bounded, continuously adjustable stereo width control with a neutral setting. Width processing SHALL preserve the mono sum and SHALL NOT claim to correct cancellation already present in the input. With a mono host input layout, the module SHALL pass the input through unchanged and indicate that stereo enhancement is unavailable.

#### Scenario: Adjust stereo width
- **WHEN** a user adjusts width on a stereo input with different left and right channels
- **THEN** the stereo image changes smoothly, the mono sum remains unchanged and the module can be bypassed independently

#### Scenario: Mono input
- **WHEN** the host supplies a mono input layout
- **THEN** the module leaves its input unchanged and indicates that stereo enhancement is unavailable

### Requirement: Stereo panning
Phase one SHALL provide an automatable pan control from 100% left through a neutral center to 100% right. It SHALL use a constant-power curve on the mid signal while retaining the side signal; center SHALL leave the input unchanged. Pan SHALL survive preset changes and be independently resettable.

#### Scenario: Pan a stereo image
- **WHEN** a user adjusts pan on a stereo input
- **THEN** the mid signal moves left or right while the side signal is retained

#### Scenario: Center and preset changes
- **WHEN** pan is centered or the user selects another preset
- **THEN** the signal remains unchanged by pan at center and the selected pan value is preserved

### Requirement: Master-bus processing
Master mode SHALL offer subtle tone and glue, output metering, an optional limiter and an adjustable limiter output ceiling, without imposing a loudness target.

#### Scenario: No forced loudness
- **WHEN** master mode is selected with limiting disabled
- **THEN** no loudness normalization or automatic target is applied

#### Scenario: Limiter ceiling
- **WHEN** the limiter is enabled and receives a finite signal within the supported input range
- **THEN** output sample peaks do not exceed the user-selected ceiling by more than 0.1 dB, after latency compensation

### Requirement: Level-matched comparison
The plugin SHALL provide its own latency-aligned, level-matched bypass for comparison, separate from the host bypass. It SHALL show when a reliable match cannot be measured and retain a manual comparison trim.

#### Scenario: Comparing sustained audio
- **WHEN** the user compares processed and bypassed versions after a valid match has been established on unchanged sustained input
- **THEN** their measured integrated levels differ by no more than 0.5 dB over the comparison interval, excluding limiter clipping

#### Scenario: Silence prevents matching
- **WHEN** the signal is silent or insufficient for matching
- **THEN** the interface indicates that matching is unavailable rather than displaying a successful match, and manual trim remains usable

### Requirement: Respect summed inputs
Each instance SHALL process only its connected inputs and SHALL NOT claim independent control of constituent instruments already summed into one input.

#### Scenario: Drum bus is already summed
- **WHEN** a user loads the plugin on a stereo drum bus containing kick and snare
- **THEN** its controls affect the received bus signal rather than claiming independent kick or snare fader control
