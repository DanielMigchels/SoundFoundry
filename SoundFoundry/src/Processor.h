#pragma once

#include "Sources.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <new>
#include <vector>

namespace soundfoundry {

inline constexpr float stereoPanPi = 3.14159265f;

enum ParameterId : unsigned {
    OutputGain, HighPassEnabled, HighPassFrequency, LowPassEnabled, LowPassFrequency,
    LowTone, HighTone, GateEnabled, GateThreshold, GateAttack, GateRelease,
    CompressorEnabled, CompressorThreshold, CompressorRatio,
    SaturationEnabled, SaturationDrive, DistortionEnabled, DistortionDrive,
    DelayEnabled, DelayTime, DelayMix, ReverbEnabled, ReverbTime, ReverbMix,
    WidthEnabled, Width, LimiterEnabled, Ceiling, ToneEnabled,
    SaturationOutput, DistortionOutput, InvalidInput,
    SourceSelector, StyleSelector, Punch, Body, Clarity, Control, Glue, Tone,
    SidechainEnabled, SidechainAmount, AdaptiveEnabled, RelearnTrigger, ResetTrigger,
    AdaptiveStatus, AdaptiveGainDb, ComparisonEnabled, ComparisonTrim, ComparisonAvailable,
    InputPeak, OutputPeak, InputClip, OutputClip, StereoCorrelation, StereoCorrelationAvailable,
    VoiceVariant, DeEsserEnabled, DeEsserThreshold, DeEsserFrequency, DeEsserAmount,
    GainReductionDb, Intensity, InputTrim, InputRmsDb, InputWindowPeakDb, Pan, ParameterCount
};

struct ParameterInfo {
    const char* name;
    const char* symbol;
    const char* unit;
    float min;
    float max;
    float initial;
    bool toggle;
};

inline constexpr std::array<ParameterInfo, ParameterCount> parameters{{
    {"Output gain", "output_gain", "dB", -24, 12, 0, false},
    {"High-pass", "highpass_enabled", "", 0, 1, 0, true},
    {"High-pass frequency", "highpass_frequency", "Hz", 20, 2000, 80, false},
    {"Low-pass", "lowpass_enabled", "", 0, 1, 0, true},
    {"Low-pass frequency", "lowpass_frequency", "Hz", 1000, 20000, 16000, false},
    {"Low tone", "low_tone", "dB", -12, 12, 0, false},
    {"High tone", "high_tone", "dB", -12, 12, 0, false},
    {"Noise gate", "gate_enabled", "", 0, 1, 0, true},
    {"Gate threshold", "gate_threshold", "dB", -80, 0, -50, false},
    {"Gate attack", "gate_attack", "ms", 1, 100, 5, false},
    {"Gate release", "gate_release", "ms", 10, 1000, 150, false},
    {"Compressor", "compressor_enabled", "", 0, 1, 0, true},
    {"Compressor threshold", "compressor_threshold", "dB", -60, 0, -18, false},
    {"Compressor ratio", "compressor_ratio", ":1", 1, 10, 3, false},
    {"Saturation", "saturation_enabled", "", 0, 1, 0, true},
    {"Saturation drive", "saturation_drive", "dB", 0, 24, 6, false},
    {"Distortion", "distortion_enabled", "", 0, 1, 0, true},
    {"Distortion drive", "distortion_drive", "dB", 0, 36, 12, false},
    {"Delay", "delay_enabled", "", 0, 1, 0, true},
    {"Delay time", "delay_time", "ms", 10, 1000, 300, false},
    {"Delay mix", "delay_mix", "%", 0, 100, 20, false},
    {"Reverb", "reverb_enabled", "", 0, 1, 0, true},
    {"Reverb time", "reverb_time", "s", 0.1f, 4, 1, false},
    {"Reverb mix", "reverb_mix", "%", 0, 100, 15, false},
    {"Stereo width", "width_enabled", "", 0, 1, 0, true},
    {"Width", "width", "%", 0, 200, 100, false},
    {"Limiter", "limiter_enabled", "", 0, 1, 0, true},
    {"Ceiling", "ceiling", "dB", -12, 0, -1, false},
    {"Tone EQ", "tone_enabled", "", 0, 1, 1, true},
    {"Saturation output", "saturation_output", "dB", -24, 12, 0, false},
    {"Distortion output", "distortion_output", "dB", -24, 12, 0, false},
    {"Processing fault", "invalid_input", "", 0, 1, 0, true},
    {"Source", "source", "", 0, SourceCount - 1, 0, false},
    {"Style", "style", "", 0, StyleCount - 1, 0, false},
    {"Punch", "punch", "", 0, 1, 0.5f, false},
    {"Body", "body", "", 0, 1, 0.5f, false},
    {"Clarity", "clarity", "", 0, 1, 0.5f, false},
    {"Control", "control", "", 0, 1, 0.5f, false},
    {"Glue", "glue", "", 0, 1, 0.5f, false},
    {"Tone", "tone", "", 0, 1, 0.5f, false},
    {"External sidechain", "sidechain_enabled", "", 0, 1, 0, true},
    {"Sidechain amount", "sidechain_amount", "%", 0, 100, 50, false},
    {"Adaptive preview", "adaptive_enabled", "", 0, 1, 0, true},
    {"Relearn", "relearn", "", 0, 1, 0, true},
    {"Reset controls", "reset_controls", "", 0, 1, 0, true},
    {"Learning status", "learning_status", "", 0, 5, 0, false},
    {"Adaptive gain", "adaptive_gain", "dB", -6, 3, 0, false},
    {"Level-matched compare", "compare_enabled", "", 0, 1, 0, true},
    {"Comparison trim", "comparison_trim", "dB", -12, 12, 0, false},
    {"Comparison available", "comparison_available", "", 0, 1, 0, false},
    {"Input peak", "input_peak", "", 0, 1, 0, false},
    {"Output peak", "output_peak", "", 0, 1, 0, false},
    {"Input clip", "input_clip", "", 0, 1, 0, false},
    {"Output clip", "output_clip", "", 0, 1, 0, false},
    {"Stereo correlation", "stereo_correlation", "", -1, 1, 0, false},
    {"Stereo correlation available", "stereo_correlation_available", "", 0, 1, 0, false},
    {"Voice starting variant", "voice_variant", "", 0, 2, 0, false},
    {"De-esser", "deesser_enabled", "", 0, 1, 0, true},
    {"De-esser threshold", "deesser_threshold", "dB", -60, -6, -30, false},
    {"De-esser frequency", "deesser_frequency", "Hz", 3000, 10000, 5500, false},
    {"De-esser amount", "deesser_amount", "%", 0, 100, 50, false},
    {"Gain reduction", "gain_reduction", "dB", 0, 60, 0, false},
    {"Intensity (Intimate to Harsh)", "intensity", "%", -100, 100, 0, false},
    {"Input trim", "input_trim", "dB", -24, 24, 0, false},
    {"Input RMS before trim", "input_rms", "dBFS", -120, 25, -120, false},
    {"Input window peak before trim", "input_window_peak", "dBFS", -120, 25, -120, false},
    {"Pan", "pan", "%", -100, 100, 0, false}
}};

using Values = std::array<float, ParameterCount>;

inline constexpr bool isOutputParameter(unsigned id) {
    return id == InvalidInput || id == AdaptiveStatus || id == AdaptiveGainDb ||
           (id >= ComparisonAvailable && id <= StereoCorrelationAvailable) || id == GainReductionDb ||
           id == InputRmsDb || id == InputWindowPeakDb;
}

inline constexpr bool isPresetControl(unsigned id) {
    return !isOutputParameter(id) && id != SourceSelector && id != StyleSelector &&
           id != AdaptiveEnabled && id != RelearnTrigger && id != ResetTrigger &&
           id != ComparisonEnabled && id != ComparisonTrim && id != InputTrim && id != Pan;
}

inline constexpr float inputReferenceDb = -18, inputToleranceDb = 3, inputPeakLimitDb = -3;

struct LevelCheck {
    enum Status { NoSignal, Low, InRange, High, PeakHigh, PeakLimited };
    Status status;
    float rmsDb;
    float suggestedTrim;
};

inline LevelCheck checkInputLevel(const Values& values) {
    const float trim = values[InputTrim], raw = values[InputRmsDb], peak = values[InputWindowPeakDb];
    if (values[InvalidInput] > .5f || !std::isfinite(raw) || !std::isfinite(peak) ||
        raw <= -60 || peak < raw - .01f)
        return {LevelCheck::NoSignal, -120, trim};

    // An absolute trim from the raw signal prevents repeated clicks stacking gain.
    const float rms = raw + trim, headroom = inputPeakLimitDb - peak;
    const float suggested = std::clamp(std::min(inputReferenceDb - raw, headroom),
                                       parameters[InputTrim].min, parameters[InputTrim].max);
    auto status = LevelCheck::InRange;
    if (trim > headroom + .01f)
        status = LevelCheck::PeakHigh;
    else if (rms > inputReferenceDb + inputToleranceDb)
        status = LevelCheck::High;
    else if (rms < inputReferenceDb - inputToleranceDb)
        status = trim >= headroom - .01f ? LevelCheck::PeakLimited : LevelCheck::Low;
    return {status, rms, suggested};
}

// Forty 10 ms buckets keep level checks independent of the host's block size.
class InputMeter {
public:
    void reset(double rate) {
        *this = {};
        bucketSize_ = static_cast<unsigned>(std::lround(rate * .01));
    }

    void push(float left, float right, bool valid) {
        current_.energy += .5 * (left * left + right * right);
        current_.peak = std::max({current_.peak, std::fabs(left), std::fabs(right)});
        current_.invalid |= !valid;
        if (++frames_ != bucketSize_)
            return;
        buckets_[position_] = current_;
        position_ = (position_ + 1) % buckets_.size();
        current_ = {};
        frames_ = 0;
        if (position_ == 0)
            ready_ = true;
        if (!ready_)
            return;

        double energy = 0;
        float peak = 0;
        for (const auto& bucket : buckets_) {
            if (bucket.invalid) {
                rmsDb_ = peakDb_ = -120;
                return;
            }
            energy += bucket.energy;
            peak = std::max(peak, bucket.peak);
        }
        rmsDb_ = static_cast<float>(10 * std::log10(std::max(1.e-12, energy / (bucketSize_ * buckets_.size()))));
        peakDb_ = 20 * std::log10(std::max(1.e-6f, peak));
    }

    float rmsDb() const { return current_.invalid ? -120 : rmsDb_; }
    float peakDb() const {
        return std::max(peakDb_, 20 * std::log10(std::max(1.e-6f, current_.peak)));
    }

private:
    struct Bucket {
        double energy = 0;
        float peak = 0;
        bool invalid = false;
    };
    std::array<Bucket, 40> buckets_{};
    Bucket current_{};
    unsigned bucketSize_ = 0, frames_ = 0, position_ = 0;
    float rmsDb_ = -120, peakDb_ = -120;
    bool ready_ = false;
};

inline Values defaults() {
    Values result{};
    for (unsigned i = 0; i < ParameterCount; ++i)
        result[i] = parameters[i].initial;
    return result;
}

inline void applyMusicalControls(Values& target) {
    const auto source = std::lround(target[SourceSelector]);
    const float intensity = target[Intensity] * (source == Master ? 0.005f : 0.01f);
    float low = target[LowTone] + (target[Body] - 0.5f) * 12.0f + (target[Tone] - 0.5f) * 4.0f;
    float high = target[HighTone] + (target[Clarity] - 0.5f) * 12.0f + (target[Tone] - 0.5f) * 4.0f;
    if (sources[source].family == Voices) {
        const auto variant = std::lround(target[VoiceVariant]);
        if (variant == 1) {
            low += 1.5f;
            high -= 0.5f;
        } else if (variant == 2) {
            low -= 0.5f;
            high += 1.0f;
        }
    }
    target[LowTone] = std::clamp(low - 1.5f * intensity, -12.0f, 12.0f);
    target[HighTone] = std::clamp(high + 3.5f * intensity, -12.0f, 12.0f);
    for (auto id : {CompressorThreshold, SaturationDrive, DistortionDrive}) {
        const float depth = id == CompressorThreshold ? -4.0f : 6.0f;
        target[id] = std::clamp(target[id] + depth * intensity, parameters[id].min, parameters[id].max);
    }
    const float space = 1.0f + 0.5f * std::min(intensity, 0.0f);
    target[DelayMix] *= space;
    target[ReverbMix] *= space;
}

inline float filterCoefficient(float hz, double rate) {
    return static_cast<float>(1.0 - std::exp(-6.283185307179586 * std::min<double>(hz, rate * 0.45) / rate));
}

class Processor {
public:
    void prepare(double rate) {
        if (!std::isfinite(rate) || rate < 8000 || rate > 384000) {
            prepared_ = false;
            return;
        }
        sampleRate_ = rate;
        const auto capacity = static_cast<std::size_t>(std::ceil(sampleRate_ * 1.1)) + 1;
        try {
            for (auto& channel : delay_)
                channel.assign(capacity, 0.0f);
            for (auto& channel : reverb_)
                for (auto& line : channel)
                    line.assign(static_cast<std::size_t>(std::ceil(sampleRate_ * 0.1)) + 1, 0.0f);
        } catch (const std::bad_alloc&) {
            prepared_ = false;
            return;
        }
        prepared_ = true;
        reset();
    }

    void reset() {
        for (auto& channel : delay_)
            std::fill(channel.begin(), channel.end(), 0.0f);
        for (auto& channel : reverb_)
            for (auto& line : channel)
                std::fill(line.begin(), line.end(), 0.0f);
        lowpass_.fill(0); highpass_.fill(0); lowTone_.fill(0); highTone_.fill(0);
        deEssLowpass_.fill(0);
        deEssEnvelope_ = 0;
        delayPosition_ = 0;
        reverbPosition_ = 0;
        envelope_ = 0;
        gateGain_ = 1;
        comparisonGain_ = 1;
        comparisonDryPower_ = comparisonWetPower_ = 0;
        inputPeak_ = outputPeak_ = correlation_ = gainReductionDb_ = 0;
        inputMeter_.reset(sampleRate_);
        firstBlock_ = true;
        smoothed_ = defaults();
    }

    void process(const float* const* inputs, float* const* outputs, unsigned frames,
                 const Values& requested) {
        process(inputs, outputs, nullptr, nullptr, frames, requested);
    }

    void process(const float* const* inputs, float* const* outputs, const float* sidechainLeft,
                 const float* sidechainRight, unsigned frames, const Values& requested) {
        invalidInput_ = false;
        if (!prepared_) {
            invalidInput_ = true;
            for (unsigned i = 0; i < frames; ++i)
                outputs[0][i] = outputs[1][i] = 0;
            return;
        }
        Values target{};
        for (unsigned i = 0; i < ParameterCount; ++i) {
            const auto& p = parameters[i];
            target[i] = std::isfinite(requested[i])
                ? std::clamp(requested[i], p.min, p.max) : p.initial;
        }
        applyMusicalControls(target);
        if (firstBlock_ && frames != 0) {
            smoothed_[InputTrim] = target[InputTrim];
            firstBlock_ = false;
        }
        const float smooth = static_cast<float>(1.0 - std::exp(-1.0 / (0.01 * sampleRate_)));
        const float envelopeAttack = coefficient(10);
        const float envelopeRelease = coefficient(100);
        float hpCoef = 0, lpCoef = 0, lowGain = 0, highGain = 0;
        float gateAttack = 0, gateRelease = 0, threshold = 0, gateThreshold = 0;
        float deEssLowCoef = 0, deEssThreshold = 0, deEssAttack = 0, deEssRelease = 0;
        float saturation = 1, distortion = 1, saturationOutput = 1, distortionOutput = 1, ceiling = 1;
        float panLeft = 1, panRight = 1;
        const float requestedCeiling = db(target[Ceiling]);
        float feedback[2][2]{};
        constexpr float times[2][2] = {{0.0297f, 0.0371f}, {0.0311f, 0.0411f}};
        const float lowCoef = frequencyCoefficient(200);
        const float highCoef = frequencyCoefficient(4000);
        float dryPower = comparisonDryPower_, wetPower = comparisonWetPower_;
        float peakIn = 0, peakOut = 0, corrNum = 0, corrLeft = 0, corrRight = 0;
        float gainReductionDb = 0;

        for (unsigned i = 0; i < frames; ++i) {
            for (unsigned p = 0; p < ParameterCount; ++p) {
                smoothed_[p] += smooth * (target[p] - smoothed_[p]);
                if (std::fabs(smoothed_[p] - target[p]) < 0.00001f)
                    smoothed_[p] = target[p];
            }
            if ((i & 31u) == 0) {
                hpCoef = frequencyCoefficient(smoothed_[HighPassFrequency]);
                lpCoef = frequencyCoefficient(smoothed_[LowPassFrequency]);
                lowGain = db(smoothed_[LowTone]) - 1.0f;
                highGain = db(smoothed_[HighTone]) - 1.0f;
                gateAttack = coefficient(smoothed_[GateAttack]);
                gateRelease = coefficient(smoothed_[GateRelease]);
                gateThreshold = db(smoothed_[GateThreshold]);
                deEssLowCoef = frequencyCoefficient(smoothed_[DeEsserFrequency]);
                deEssThreshold = db(smoothed_[DeEsserThreshold]);
                deEssAttack = coefficient(1);
                deEssRelease = coefficient(60);
                threshold = db(smoothed_[CompressorThreshold]);
                saturation = db(smoothed_[SaturationDrive]);
                distortion = db(smoothed_[DistortionDrive]);
                saturationOutput = db(smoothed_[SaturationOutput]);
                distortionOutput = db(smoothed_[DistortionOutput]);
                ceiling = db(smoothed_[Ceiling]);
                const float panAngle = (smoothed_[Pan] + 100.0f) * (stereoPanPi / 400.0f);
                panLeft = smoothed_[Pan] == 0 ? 1.0f : 1.41421356f * std::cos(panAngle);
                panRight = smoothed_[Pan] == 0 ? 1.0f : 1.41421356f * std::sin(panAngle);
                for (unsigned ch = 0; ch < 2; ++ch)
                    for (unsigned n = 0; n < 2; ++n)
                        feedback[ch][n] = std::pow(0.001f, times[ch][n] / smoothed_[ReverbTime]);
            }
            const bool valid = std::isfinite(inputs[0][i]) && std::isfinite(inputs[1][i]);
            invalidInput_ = invalidInput_ || !valid;
            float left = finite(inputs[0][i]);
            float right = finite(inputs[1][i]);
            inputMeter_.push(left, right, valid);
            invalidInput_ = invalidInput_ ||
                (sidechainLeft != nullptr && !std::isfinite(sidechainLeft[i])) ||
                (sidechainRight != nullptr && !std::isfinite(sidechainRight[i]));
            const float scL = sidechainLeft == nullptr ? 0.0f : finite(sidechainLeft[i]);
            const float scR = sidechainRight == nullptr ? scL : finite(sidechainRight[i]);
            peakIn = std::max(peakIn, std::max(std::fabs(left), std::fabs(right)));
            corrNum += left * right;
            corrLeft += left * left;
            corrRight += right * right;
            const float trim = db(smoothed_[InputTrim]);
            left *= trim;
            right *= trim;
            const float mainPeak = std::max(std::fabs(left), std::fabs(right));
            const float sideAmount = smoothed_[SidechainAmount] * 0.01f;
            const float peak = smoothed_[SidechainEnabled] > 0.5f && sidechainLeft != nullptr
                ? std::max(mainPeak * (1.0f - sideAmount), std::max(std::fabs(scL), std::fabs(scR)) * sideAmount)
                : mainPeak;
            const float envCoef = peak > envelope_ ? envelopeAttack : envelopeRelease;
            envelope_ = peak + envCoef * (envelope_ - peak);
            if (envelope_ < 1.0e-20f) envelope_ = 0;

            const float effectiveGateThreshold = gateThreshold * db((smoothed_[Control] - 0.5f) * 12.0f);
            const float gateTarget = envelope_ >= effectiveGateThreshold ? 1.0f : 0.0f;
            const float gateCoef = gateTarget > gateGain_ ? gateAttack : gateRelease;
            gateGain_ = gateTarget + gateCoef * (gateGain_ - gateTarget);
            if (gateGain_ < 1.0e-20f) gateGain_ = 0;

            const float effectiveThreshold = threshold * db((0.5f - smoothed_[Control]) * 12.0f);
            float compression = 1;
            if (envelope_ > effectiveThreshold) {
                const float ratio = std::clamp(smoothed_[CompressorRatio] + smoothed_[Glue] * 2.0f, 1.0f, 12.0f);
                const float exponent = 1.0f / ratio - 1.0f;
                compression = std::pow(envelope_ / effectiveThreshold, exponent);
            }
            compression = std::pow(compression, 1.0f + (smoothed_[Punch] - 0.5f) * 1.5f);
            const float gateReduction = blend(1.0f, gateGain_, smoothed_[GateEnabled]);
            const float compressorReduction = blend(1.0f, compression, smoothed_[CompressorEnabled]);
            const float dynamicsGain = std::max(gateReduction * compressorReduction, 0.001f);
            gainReductionDb = std::max(gainReductionDb, -20.0f * std::log10(dynamicsGain));

            float samples[2] = {left, right};
            float deEssHigh[2]{};
            float deEssPeak = 0;
            for (unsigned ch = 0; ch < 2; ++ch) {
                deEssLowpass_[ch] = zap(deEssLowpass_[ch] + deEssLowCoef * (samples[ch] - deEssLowpass_[ch]));
                deEssHigh[ch] = samples[ch] - deEssLowpass_[ch];
                deEssPeak = std::max(deEssPeak, std::fabs(deEssHigh[ch]));
            }
            const float deEssCoef = deEssPeak > deEssEnvelope_ ? deEssAttack : deEssRelease;
            deEssEnvelope_ = deEssPeak + deEssCoef * (deEssEnvelope_ - deEssPeak);
            const float deEssOver = std::clamp((deEssEnvelope_ - deEssThreshold) /
                std::max(deEssThreshold * 4.0f, 0.001f), 0.0f, 1.0f);
            const float deEssGain = 1.0f - smoothed_[DeEsserEnabled] *
                smoothed_[DeEsserAmount] * 0.0075f * deEssOver;
            for (unsigned ch = 0; ch < 2; ++ch)
                samples[ch] -= deEssHigh[ch] * (1.0f - deEssGain);

            for (unsigned ch = 0; ch < 2; ++ch) {
                float x = samples[ch];
                highpass_[ch] = zap(highpass_[ch] + hpCoef * (x - highpass_[ch]));
                x = blend(x, x - highpass_[ch], smoothed_[HighPassEnabled]);
                lowpass_[ch] = zap(lowpass_[ch] + lpCoef * (x - lowpass_[ch]));
                x = blend(x, lowpass_[ch], smoothed_[LowPassEnabled]);
                lowTone_[ch] = zap(lowTone_[ch] + lowCoef * (x - lowTone_[ch]));
                highTone_[ch] = zap(highTone_[ch] + highCoef * (x - highTone_[ch]));
                x += smoothed_[ToneEnabled] * (lowGain * lowTone_[ch] + highGain * (x - highTone_[ch]));
                x = blend(x, x * gateGain_, smoothed_[GateEnabled]);
                x = blend(x, x * compression, smoothed_[CompressorEnabled]);
                if (smoothed_[SaturationEnabled] > 0)
                    x = blend(x, std::tanh(x * saturation) / saturation * saturationOutput, smoothed_[SaturationEnabled]);
                if (smoothed_[DistortionEnabled] > 0)
                    x = blend(x, std::clamp(x * distortion, -1.0f, 1.0f) / distortion * distortionOutput, smoothed_[DistortionEnabled]);
                samples[ch] = x;
            }

            const float delaySamples = std::clamp(smoothed_[DelayTime] * static_cast<float>(sampleRate_ / 1000.0),
                                                   1.0f, static_cast<float>(delay_[0].size() - 2));
            const float readPosition = static_cast<float>(delayPosition_) - delaySamples;
            const float floorPosition = std::floor(readPosition);
            const auto read0 = static_cast<std::size_t>(floorPosition + delay_[0].size()) % delay_[0].size();
            const auto read1 = (read0 + 1) % delay_[0].size();
            const float delayFraction = readPosition - floorPosition;
            const float delayMix = smoothed_[DelayMix] * 0.01f * smoothed_[DelayEnabled];
            const float reverbMix = smoothed_[ReverbMix] * 0.01f * smoothed_[ReverbEnabled];
            for (unsigned ch = 0; ch < 2; ++ch) {
                const float delayed = delay_[ch][read0] * (1.0f - delayFraction) +
                                      delay_[ch][read1] * delayFraction;
                delay_[ch][delayPosition_] = zap(samples[ch] + delayed * 0.3f);
                samples[ch] = blend(samples[ch], delayed, delayMix);
                float wet = 0;
                for (unsigned n = 0; n < 2; ++n) {
                    auto& line = reverb_[ch][n];
                    const auto length = std::clamp(static_cast<std::size_t>(times[ch][n] * sampleRate_),
                                                   std::size_t{1}, line.size() - 1);
                    const auto read = (reverbPosition_ + line.size() - length) % line.size();
                    const float old = line[read];
                    line[reverbPosition_] = zap(samples[ch] * 0.25f + old * feedback[ch][n]);
                    wet += old;
                }
                samples[ch] = blend(samples[ch], wet, reverbMix);
            }
            delayPosition_ = (delayPosition_ + 1) % delay_[0].size();
            reverbPosition_ = (reverbPosition_ + 1) % reverb_[0][0].size();

            const float mid = (samples[0] + samples[1]) * 0.5f;
            const float side = (samples[0] - samples[1]) * 0.5f;
            const float width = 1.0f + smoothed_[WidthEnabled] * (smoothed_[Width] * 0.01f - 1.0f);
            samples[0] = mid + side * width;
            samples[1] = mid - side * width;
            const float pannedMid = (samples[0] + samples[1]) * 0.5f;
            const float pannedSide = (samples[0] - samples[1]) * 0.5f;
            samples[0] = pannedMid * panLeft + pannedSide;
            samples[1] = pannedMid * panRight - pannedSide;
            const float dry[2] = {left, right};
            const float wetUnclipped[2] = {
                finite(samples[0] * db(smoothed_[OutputGain] + smoothed_[AdaptiveGainDb])),
                finite(samples[1] * db(smoothed_[OutputGain] + smoothed_[AdaptiveGainDb]))
            };
            float wet[2] = {
                blend(wetUnclipped[0], std::clamp(wetUnclipped[0], -ceiling, ceiling), smoothed_[LimiterEnabled]),
                blend(wetUnclipped[1], std::clamp(wetUnclipped[1], -ceiling, ceiling), smoothed_[LimiterEnabled])
            };
            if (target[LimiterEnabled] >= 0.5f) {
                wet[0] = std::clamp(wet[0], -requestedCeiling, requestedCeiling);
                wet[1] = std::clamp(wet[1], -requestedCeiling, requestedCeiling);
            }
            const float powerCoefficient = static_cast<float>(1.0 - std::exp(-1.0 / (0.25 * sampleRate_)));
            dryPower += powerCoefficient * ((left * left + right * right) * 0.5f - dryPower);
            wetPower += powerCoefficient * ((wet[0] * wet[0] + wet[1] * wet[1]) * 0.5f - wetPower);
            const bool matchAvailable = dryPower > 1.0e-8f && wetPower > 1.0e-8f && peakIn < 1.0f;
            const float matchTarget = matchAvailable
                ? std::clamp(std::sqrt(wetPower / dryPower) * db(smoothed_[ComparisonTrim]), 0.25f, 4.0f)
                : db(smoothed_[ComparisonTrim]);
            comparisonGain_ += smooth * (matchTarget - comparisonGain_);
            for (unsigned ch = 0; ch < 2; ++ch) {
                const float output = finite(blend(wet[ch], dry[ch] * comparisonGain_, smoothed_[ComparisonEnabled]));
                outputs[ch][i] = output;
                peakOut = std::max(peakOut, std::fabs(output));
            }
        }
        comparisonDryPower_ = dryPower;
        comparisonWetPower_ = wetPower;
        inputPeak_ = peakIn;
        outputPeak_ = peakOut;
        gainReductionDb_ = gainReductionDb;
        correlationAvailable_ = corrLeft > 1.0e-8f && corrRight > 1.0e-8f &&
            std::fabs(corrLeft - corrRight) + std::fabs(corrNum - corrLeft) > 1.0e-6f;
        if (correlationAvailable_)
            correlation_ = std::clamp(corrNum / std::sqrt(corrLeft * corrRight), -1.0f, 1.0f);
        comparisonAvailable_ = dryPower > 1.0e-8f && wetPower > 1.0e-8f && peakIn < 1.0f;
    }

    bool invalidInput() const { return invalidInput_; }
    const InputMeter& inputMeter() const { return inputMeter_; }
    float inputPeak() const { return std::clamp(inputPeak_, 0.0f, 1.0f); }
    float outputPeak() const { return std::clamp(outputPeak_, 0.0f, 1.0f); }
    float gainReductionDb() const { return std::clamp(gainReductionDb_, 0.0f, 60.0f); }
    float correlation() const { return correlation_; }
    bool comparisonAvailable() const { return comparisonAvailable_; }
    bool stereoCorrelationAvailable() const { return correlationAvailable_; }

private:
    static float finite(float x) { return std::isfinite(x) ? std::clamp(x, -16.0f, 16.0f) : 0.0f; }
    static float zap(float x) { return std::fabs(x) < 1.0e-20f ? 0.0f : x; }
    static float db(float value) { return std::pow(10.0f, value * 0.05f); }
    static float blend(float dry, float wet, float mix) { return dry + mix * (wet - dry); }
    float coefficient(float ms) const { return static_cast<float>(std::exp(-1.0 / (sampleRate_ * ms * 0.001))); }
    float frequencyCoefficient(float hz) const {
        return filterCoefficient(hz, sampleRate_);
    }

    double sampleRate_ = 48000;
    InputMeter inputMeter_;
    bool firstBlock_ = true;
    Values smoothed_ = defaults();
    std::array<float, 2> highpass_{}, lowpass_{}, lowTone_{}, highTone_{};
    std::array<float, 2> deEssLowpass_{};
    float envelope_ = 0, gateGain_ = 1;
    float deEssEnvelope_ = 0;
    float comparisonGain_ = 1, comparisonDryPower_ = 0, comparisonWetPower_ = 0;
    float inputPeak_ = 0, outputPeak_ = 0, correlation_ = 0, gainReductionDb_ = 0;
    bool invalidInput_ = false;
    bool comparisonAvailable_ = false;
    bool correlationAvailable_ = false;
    bool prepared_ = false;
    std::array<std::vector<float>, 2> delay_;
    std::array<std::array<std::vector<float>, 2>, 2> reverb_;
    std::size_t delayPosition_ = 0, reverbPosition_ = 0;
};

} // namespace soundfoundry
