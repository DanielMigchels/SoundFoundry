# Tasks

This checklist tracks implementation and acceptance evidence. An item remains
unchecked until every implementation and verification condition it contains is
complete; some code exists for tasks that are still awaiting host or listening
validation.

## 1. Foundation and feasibility

- [ ] 1.1 Audit a pinned DPF revision and all candidate dependency licenses, VST3 attribution and format obligations; record the results and unresolved owner decisions.
- [ ] 1.2 Verify a minimal Windows VST3 in REAPER supports required channel layouts, sidechain input, automation, state, host latency updates, effect tails and offline-render detection; document observed results and resolve blockers before claiming compatibility or phase acceptance. Experimental DPF builds may proceed without this check.
- [ ] 1.3 Define stable parameter IDs, state versioning, finite-value handling, and bounded audio-thread communication; verify serialization round trips and transition stress tests.
- [ ] 1.4 Define the GUI layout and visual direction before implementing it, including module access, labels and processing feedback.
- [ ] 1.5 Define high- and low-pass filter and noise-gate ranges, preset behavior and detailed acceptance tests.

## 2. Phase one: dependable preset strip

- [ ] 2.1 Implement EQ, high- and low-pass filters, noise gate, dynamics, saturation, distortion, delay, reverb, stereo enhancement, safe gain, bypass and metering; verify independent controls, finite output, gain limits, smooth transitions, effect tails, stereo width, mono-sum preservation, mono input and audio-thread instrumentation.
- [ ] 2.2 Implement every source/style preset and mapped musical control from the catalog; enumerate and exercise each preset in automated tests and document the mappings.
- [ ] 2.3 Implement master tone, glue, optional limiter and sample-peak ceiling; verify ceiling behavior, metering and absence of forced loudness normalization.
- [ ] 2.4 Implement latency reporting and internal level-matched comparison, including insufficient-input indication and manual trim; verify impulse alignment and matched-level scenarios.
- [ ] 2.5 Implement REAPER automation, instance persistence, local offline operation and generic sidechain guidance; verify multi-instance reopen, effect settings and tails, and envelope playback with networking disabled.
- [ ] 2.6 Run the reference performance, real-time safety, gain-staging, mono-playback and reproducible render scenarios; publish hardware, settings, results and any limitations.
- [ ] 2.7 Run the phase-one listening plan against every source and resolve or document release-gating failures.
- [ ] 2.8 Implement and test individual module reset, EQ response visualization, input/output clipping indicators and stereo correlation feedback, including unavailable states.

## 3. Phase two: adaptation and expanded processing

- [ ] 3.1 Implement deterministic gated analysis and lifecycle states; test silence, insufficient input, settling, stop/start and relearn.
- [ ] 3.2 Implement bounded, smoothed adaptive changes and explanations; test range and rate limits on extreme and varied inputs.
- [ ] 3.3 Implement manual/automation locks, reset and save/reopen semantics; test overlapping host automation and learning across project reloads.
- [ ] 3.4 Freeze adaptive snapshots during offline rendering while honoring host automation; verify repeated REAPER renders against the specified reproducibility scenario.
- [ ] 3.5 Add working vocal de-ess and user-confirmed sidechain processing; test that missing sidechain input produces only generic guidance and routing never changes silently.
- [ ] 3.6 Repeat performance, audio-thread safety and the listening plan for phase two; record and address regressions before release.

## 4. Phase three: separate proposal

- [ ] 4.1 Propose cross-instance consent, access, routing and evidence contracts as a separate change; validate its requirements before any cross-track implementation.
