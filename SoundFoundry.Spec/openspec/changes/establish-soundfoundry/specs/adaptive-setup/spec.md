# Adaptive setup

## Purpose

Refine a preset from the audio available to an instance while keeping changes bounded, explainable and subordinate to the user.

## ADDED Requirements

### Requirement: Phased availability
Phase one SHALL use fixed preset settings without claiming input-driven adaptation. Phase two SHALL add automatic, explainable analysis that starts from those settings while audio plays.

#### Scenario: Initial selection
- **WHEN** a phase-two user selects a source and style
- **THEN** the preset is active immediately and analysis begins during playback without a separate listen-and-apply action

### Requirement: Observable lifecycle
Phase two SHALL expose learning, insufficient input, settled and relearning states and explain the reasons for any automatic changes in understandable terms.

#### Scenario: Learning completes
- **WHEN** 20 seconds of qualifying input have accumulated during playback
- **THEN** the instance settles and stops changing automatic parameters until the user relearns

#### Scenario: Too little input
- **WHEN** 60 seconds of playback elapse without 20 seconds of qualifying input
- **THEN** the instance reports insufficient input, retains the current safe settings and stops adaptation until relearn

### Requirement: Silence and gating
Analysis SHALL count only input with a 400 ms RMS above -60 dBFS as qualifying input. Silence and unqualified audio SHALL NOT cause automatic parameter changes.

#### Scenario: Silence
- **WHEN** the input remains silent
- **THEN** no automatic control moves and the instance reports insufficient input after the specified playback interval

### Requirement: Bounded and smooth changes
Each adaptive parameter SHALL have a published range and rate limit; automatic gain changes SHALL remain within -6 dB to +3 dB of the selected preset and move no faster than 0.5 dB per second.

#### Scenario: Extreme signal
- **WHEN** a qualifying input would otherwise request a gain change outside the permitted range
- **THEN** the applied change remains inside the range and rate limit, and processing remains finite

### Requirement: Manual control takes priority
Touching a musical control or receiving REAPER automation SHALL lock that control against automatic changes until the user explicitly relearns or resets it. Other unlocked controls may continue learning.

#### Scenario: User changes a control while learning
- **WHEN** the user adjusts clarity during learning
- **THEN** the chosen clarity value takes effect and remains under user or host control until relearn or reset

#### Scenario: Automated control
- **WHEN** REAPER sends automation for a control during learning
- **THEN** host automation takes priority and adaptation does not overwrite that control

### Requirement: Explicit relearn
The user SHALL be able to start relearning from another section without stopping playback; relearn SHALL clear manual locks, retain current processing as the starting point and restart the learning window.

#### Scenario: Relearn another section
- **WHEN** the user triggers relearn during playback of another section
- **THEN** the instance enters relearning, clears manual locks and begins a new qualifying-input window without reverting to the factory preset

### Requirement: Persist the applied state
The applied adaptive values, manual locks and lifecycle state SHALL survive project save and reopen. A reopened in-progress learning session SHALL be paused until explicit relearn.

#### Scenario: Reopen during learning
- **WHEN** a project saved during learning is reopened
- **THEN** the last saved applied values and locks are restored and no automatic values change until explicit relearn

### Requirement: Frozen offline adaptation
Offline rendering SHALL use the applied snapshot at render start and SHALL NOT learn or change adaptive values during the render. Host automation SHALL still be applied.

#### Scenario: Repeated offline render
- **WHEN** the same saved state, inputs, render range, host automation and plugin version are rendered twice
- **THEN** both outputs are sample-identical and no adaptive settings are changed by either render
