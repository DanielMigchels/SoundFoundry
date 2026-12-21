# Sidechain assistance

## Purpose

Help users consider sidechaining without implying inaccessible signals have been analyzed or changing host routing without consent.

## ADDED Requirements

### Requirement: Generic sidechain guidance
The plugin SHALL provide contextual, clearly generic guidance for useful sidechaining, including kick-triggered bass ducking, without claiming to have detected a particular conflict.

#### Scenario: Bass without sidechain input
- **WHEN** a user opens bass mode without a connected sidechain
- **THEN** the plugin may suggest kick-triggered ducking as a general technique but does not claim that a kick or masking was detected

### Requirement: Signal-specific evidence
A signal-specific sidechain suggestion SHALL require access to both relevant signals and SHALL identify the inputs and the observed evidence on which it is based.

#### Scenario: No second signal
- **WHEN** only the main input is available
- **THEN** the plugin makes no claim that another track overlaps, masks or conflicts with it

#### Scenario: Both signals available
- **WHEN** a future supported analysis inspects a connected main and sidechain input and presents a specific suggestion
- **THEN** it identifies both inputs and its observed evidence rather than claiming whole-project awareness

### Requirement: User-controlled setup
Sidechain suggestions SHALL require explicit user confirmation before enabling a proposed processing change, and SHALL NOT silently create or modify REAPER routing.

#### Scenario: User declines suggestion
- **WHEN** a user declines a sidechain setup suggestion
- **THEN** the processing and REAPER routing remain unchanged

#### Scenario: User accepts suggestion
- **WHEN** a user accepts guidance for kick-triggered bass ducking
- **THEN** the plugin presents the steps to create or verify the send and only enables its own sidechain processing after explicit confirmation

### Requirement: Cross-track phase boundary
Cross-instance coordination and whole-mix suggestions SHALL be deferred to phase three and SHALL require separately specified access, consent and evidence.

#### Scenario: Initial phases
- **WHEN** a user uses phase one or phase two
- **THEN** the plugin does not claim to inspect or mix tracks that were not connected to the instance
