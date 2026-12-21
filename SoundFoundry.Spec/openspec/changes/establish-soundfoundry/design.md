# Design

## Context

The repository contains an experimental channel-strip VST3 prototype, not the completed phase-one plugin. See the proposal and capability specs for the product contract. This is a staged design: phase-one behavior must not be presented as already adaptive.

## Goals / Non-Goals

**Goals:** immediate presets for every requested source, transparent control and comparison, safe REAPER use, and later explainable adaptation that converges.

**Non-Goals:** amp simulation, source separation, autonomous whole-song mixing, a guaranteed professional master, cloud processing, paid dependencies, and cross-instance access in phases one and two.

## Decisions

### Delivery phases

1. **Dependable channel strip:** Windows VST3 in REAPER, entire catalog below, EQ with high- and low-pass filters, noise gate, dynamics, saturation, distortion, delay, reverb, stereo enhancement, optional master limiter, metering, comparison, state and automation. Presets are fixed, not analysis-driven. Include generic sidechain guidance; it does not assert that a conflict exists. Actual external-sidechain processing is deferred to phase two.
2. **Adaptive strip:** add local explainable analysis, the lifecycle in `adaptive-setup`, user-confirmed sidechain processing and additional appropriate modules such as de-essing. If a vocal de-ess control is offered in phase one it must actually work; it must not be a nonfunctional placeholder.
3. **Cross-track assistance:** separately specify instance discovery, explicit consent, privacy, signal access, routing and evidence before implementing suggestions. No promise of automatic whole-song mixing.

### Phase-one preset catalog

Every listed row is available in phase one. Guitar styles apply to both individual guitar and guitar bus. Vocal styles and optional male/female starting variants are selectable independently; these labels are starting points, not assumptions about a singer's identity or pitch. Controls are per source and include output trim in addition to those listed; their mappings and actual preset parameters must be published and tested as part of implementation.

| Source | Starting styles / presets | Musical controls | Intent |
|---|---|---|---|
| Master bus | transparent, rock, heavy, intimate | glue, tone, output ceiling | Broad, subtle EQ and dynamics; optional limiter |
| Drum bus / complete kit | modern metal, classic rock, intimate | punch, body, control | Shape the already-summed kit, never individual drum levels |
| Kick | kick | punch, body, clarity | Balance transient and low-frequency weight |
| Snare | snare | punch, body, clarity | Balance attack and body |
| Hi-hat | hi-hat | clarity, control | Shape brightness and tame excess |
| Toms | toms | punch, body, control | Shape attack, weight and dynamics |
| Overheads | overheads | clarity, body, control | Shape the stereo kit image already received, not individual drums |
| Guitar and guitar bus | distorted metal, classic blues, acoustic | body, clarity, control | Mix existing recordings; no amplifier emulation |
| Bass guitar | modern/heavy, round, natural | punch, body, control | Shape low-end weight and dynamics |
| Vocals | soft, aggressive, warm, bright; optional male and female variants | body, clarity, control | Shape recorded voice; phase two adds de-ess |

Preserve those original slots and expand the catalog to 12 styles per source. Group the 50 sources in five columns so every option is reachable without scrolling. The additional sources are:

| Family | Additional sources | Style examples |
|---|---|---|
| Vocals | Lead vocals, backing vocals, vocal doubles, harmonies, choir, rap vocals, harsh vocals, spoken word, vocal bus | Close mic, wide stack, low growl, narration |
| Keys & synths | Keys, piano, electric piano, organ, clavinet, synth lead, synth pad, synth bass, arpeggio, keys bus | Felt piano, neo soul, warm drawbars, pipe organ hall, synthwave |
| Drums | Drum room, percussion, drum loop, electronic drums | Room crush, Latin percussion, breakbeat, trap |
| Guitars & bass | Acoustic guitar, clean electric, rhythm guitar, lead guitar, bass DI, upright bass, 808 bass | Fingerstyle, clean chime, tight metal, singing lead, deep sub |
| Mix & ensemble | Instrument bus, strings, violin, cello, brass, saxophone, woodwinds, orchestra, FX / ambience | Gentle glue, pizzicato, fanfare, film score, deep space |

Use the source's filter, EQ, compressor and width profile as the starting point, then apply the selected style's EQ and threshold offsets and explicit module settings. Style numbers correspond to host automation slots; display the source-specific names in the editor. Vocal variants apply to the entire Vocals family only.

The Musical page includes a bipolar Intimate-to-Harsh slider for every source. At center the style and all manual settings are unchanged. Move left for warmer EQ, gentler compression, less drive and less delay/reverb mix; move right for brighter EQ, firmer compression and more drive. Scale the adjustment by half on the master bus. Apply offsets to the processing targets before smoothing, never to the stored knobs or bypass states. Show the effective EQ response and center the slider on Musical reset or preset load.

Selectors, status, controls, module bypasses, input/output meters, gain-reduction meter, comparison and relearn (phase two) are visible in a compact GUI. The effects have individually editable controls and bypasses for every source; a preset may leave any of them bypassed. Stereo enhancement acts on stereo inputs only and exposes an adjustable width control with a neutral setting. Its width adjustment preserves the stereo signal's mono sum, but cannot repair cancellation already present in the input; mono inputs pass through the module unchanged. For example, a vocal preset may use saturation and an intimate instrumental preset may use reverb, without implying either is always beneficial. Source/style selection applies the preset immediately; selecting a different preset explicitly resets its relevant controls and locks, with confirmation if manual changes would be lost. Module bypass and an internal comparison bypass are distinct from REAPER's own host bypass.

Before implementing the interface, define its layout and visual direction, including accessible labels and how the full set of modules fits the compact GUI. Show an EQ response display, input/output clipping indicators and a stereo correlation meter. Label the correlation meter's measurement point and unavailable state for mono or insufficient signal; correlation alone is not a guarantee of mono compatibility. Users can reset an individual module to the selected preset's settings, with confirmation before discarding manual changes, and use the existing level-matched comparison for the whole chain.

### Processing and gain

Use an ordered, replaceable chain: input meter and bounded input trim; high- and low-pass filters and tone EQ; noise gate; dynamics; saturation; distortion; delay; reverb; stereo width and mid-signal pan; optional source-specific modules as added; optional master limiter; output trim and output meter. Width preserves the mono sum; pan uses a constant-power curve on the mid signal while retaining the side signal, with a neutral center and state preserved across preset selection. Delay and reverb expose adjustable wet/dry mix and time controls; saturation and distortion expose adjustable drive and output level. Publish the exact control ranges and preset mappings during implementation. Preserve effect tails during normal playback and include them in offline renders; account for tail handling and bypass transitions in host integration. Named controls map to documented, bounded sets of DSP parameters rather than pretending to change individual instruments in a sum. Smooth changes and crossfade switches; maintain stable processing order and compensated delay. Limiter ceiling is a **sample-peak** ceiling, not a true-peak or delivery-format guarantee; output trim must not defeat an enabled ceiling. Meter units and clipping indicators must be labeled.

The internal comparison matches a latency-aligned dry path to the wet path over the same qualifying interval; freeze a valid match while comparing and permit a manual trim. Do not promise matching for silence, rapidly changing material, clipping or host-controlled bypass. Indicate the unavailable state and avoid making a global loudness target out of comparison gain. Test matched loudness with a documented measurement window and a steady, non-clipping fixture; the 0.5 dB criterion is not a promise for arbitrary dynamic material.

### Analysis and deterministic state

Start with fixed presets rather than analysis-gated application. In phase two, use gated RMS, peak, broad-band energy and envelope/transient statistics with fixed windows, channel aggregation and deterministic sample-based counters. The published per-parameter ranges include the gain limits in the spec. Record a human-readable rationale for each change; do not infer instrument identity or another track's masking from this signal alone.

On selection enter learning; after 20 seconds of qualifying input settle, or after 60 seconds of playing without enough input stop with insufficient input. Count audio samples while transport is playing, not wall-clock time; silence does not count toward the qualifying window. Stopping transport pauses both counters. Analysis ignores non-finite samples. Manual GUI and host automation lock affected controls; selecting a different preset with confirmation, resetting the control or explicitly relearning clears applicable locks. Relearn preserves the current applied values and restarts counters. State includes values, lock bits and lifecycle; reopen in-progress learning paused, preserving its last values until explicit relearn. Settled and insufficient states remain settled and insufficient. Surface the paused state to avoid implying learning is running.

Offline renders freeze the current applied parameter snapshot for adaptation at render start, while still applying host automation. Thus rendering a learning instance does not mutate the project or depend on render speed. Compare identical render range, initial state, host/plugin versions, sample rate, block schedule and automation; use deterministic algorithms and no time-seeded randomness. Confirm that DPF's VST3 implementation communicates REAPER's offline render mode reliably; if not, resolve this integration gap before committing to DPF or claiming the rendering requirement is met.

### Hosting and technology

Use C++ and provisionally use DPF for experimental builds, with Windows x64 VST3 in REAPER as the first target. The owner approved proceeding without a local REAPER feasibility check; experimental builds must clearly disclose that they are unverified in REAPER. DPF's upstream [feature matrix](https://github.com/DISTRHO/DPF/blob/main/FEATURES.md) lists VST3 sidechain, bypass, parameter changes, state and UI support, but not parameter groups or parameter triggers; verify the exact pinned revision and REAPER behavior, including render mode, dynamic latency, channel layouts and automation before claiming compatibility or phase acceptance. Do not assume the framework alone proves host interoperability.

DPF's [license guidance](https://github.com/DISTRHO/DPF/blob/main/LICENSING.md) says its VST3 target uses its ISC-licensed implementation and requires attribution. Audit the selected revision, transitive code, build tools, assets and trademark/format obligations before release. No paid dependency or service is permitted. The owner selected MIT for SoundFoundry source. The project-local OpenSpec CLI is a development dependency, not an audio runtime dependency.

Audio callback work must be bounded and allocation-, lock- and I/O-free. Transfer parameter/state changes through bounded preallocated structures; compute and display analysis away from the callback where feasible without making processing depend on UI timing. Validate failure and overflow handling, not only the normal path. Report actual processing latency to the host and update it safely when modes change; compensate the internal bypass.

### Sidechain guidance

Initially show generic educational guidance only. Phase two may process a sidechain already supplied by the user; explain how to create/verify a REAPER send, and ask before enabling the proposed processing. Never create or alter routing silently. A signal-specific statement requires both connected signals and evidence, not source labels alone. Cross-instance discovery and whole-mix suggestions are phase-three topics.

### Listening-test plan

Before each phase is accepted, run a level-matched, blinded and randomized comparison against unprocessed audio and a manually prepared baseline. Recruit at least four listeners including two experienced mixing engineers; use at least two rights-cleared recordings for every catalog source, with quiet/loud and sparse/dense sections represented. Include varied voices without treating gender labels as predictions. Test presets at defaults and adjusted settings, including the added effects, and in phase two compare settled, silent and relearned states. Match integrated comparison level within 0.5 dB over each excerpt; disclose and log cases where matching is not reliable. Use safe listening levels and allow breaks.

Collect 1-5 ratings for usefulness as a starting point, tonal balance, dynamics/transient preservation, artifacts and ease of control, plus comments and adverse examples. Report per-source medians, sample counts, outliers, reference settings and all failures. Proposed release gate: median usefulness at least 3/5 for each source and no reproducible severe artifact reported by two or more listeners; investigate and retest failures rather than treating an average as a guarantee. A small panel is directional, not a claim of universal sound quality.

### Engineering guidance

- [iZotope: audio compression](https://izotope.com/community/blog/what-is-audio-compression) describes dynamics, threshold and timing; this informs source-appropriate punch and control rather than a universal compression recipe.
- [iZotope: principles of EQ](https://izotope.com/community/blog/principles-of-equalization) discusses frequency-specific tone shaping and listening in context; it motivates small musical tone controls.
- [iZotope: sidechain compression](https://izotope.com/community/blog/what-is-sidechain-compression) explains one signal controlling another, including kick/bass ducking; it does not justify claiming inaccessible signals were analyzed.
- [iZotope: mastering basics](https://izotope.com/community/blog/what-is-mastering) distinguishes whole-mix mastering from individual-track mixing and emphasizes comparison and refinement.

## Risks / Trade-offs

- [A preset sounds wrong for a recording] -> Offer editable controls and bypass; evaluate diverse rights-cleared material rather than guaranteeing a result.
- [Learning moves a mix unexpectedly] -> Gate and bound changes, expose state, respect manual locks and settle; freeze adaptation during offline rendering.
- [Snapshot rendering differs from live ongoing learning] -> Clearly indicate render uses the current applied snapshot; let users settle or relearn before rendering.
- [Reference performance varies by hardware and host] -> Document the reference machine and block settings; the objective harness target is not a promise for all systems.
- [VST3 render-mode or latency integration is inadequate] -> Run a host feasibility spike before implementation commitment, and do not claim support until verified.
- [Level comparison or limiting misleads] -> Indicate invalid level matches and identify the ceiling as sample peak, not true peak or loudness compliance.

## Migration Plan

The experimental prototype is not a phase-one release; define its state and parameter compatibility before adopting it into the channel strip. Develop and validate each phase independently; ship phase one without adaptive claims. Preserve stable host parameter IDs and version saved state for later phases. If a future release fails compatibility, roll back to the prior plugin build and retain the prior project backup; define forward/backward state compatibility before release.

## Open Questions

- Which distribution channel will the owner choose beyond GitHub Releases? This does not change the free/local product requirement.
- Which rights-cleared recordings and reference hardware will be used for acceptance? Record them in the test report.
- Which exact DPF revision and independently audited dependencies pass the host and license gates?
