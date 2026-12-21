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
- **THEN** it includes master bus, drum bus, kick, snare, hi-hat, toms, overheads, guitar, guitar bus, bass guitar and vocals with every corresponding style listed in the design

#### Scenario: Guitar processing
- **WHEN** a user selects distorted metal guitar
- **THEN** the interface identifies it as processing an existing guitar signal and does not claim to simulate an amplifier

### Requirement: Musical controls
Each source SHALL expose a small set of labeled, continuously adjustable musical controls appropriate to that source, as specified in the design's catalog.

#### Scenario: Adjustment during playback
- **WHEN** the user changes a source's musical control while audio is playing
- **THEN** the processing responds smoothly without requiring playback to stop or a new analysis pass

### Requirement: Processing and module bypass
Phase one SHALL provide tone shaping and dynamics processing, with individual bypass for each active processing module. Module states SHALL be visible and saved.

#### Scenario: Bypass a module
- **WHEN** the user bypasses the dynamics module
- **THEN** its processing is removed while other enabled modules remain active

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
