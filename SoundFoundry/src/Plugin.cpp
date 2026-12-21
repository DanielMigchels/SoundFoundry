#include "DistrhoPlugin.hpp"
#include "Presets.h"
#include "Processor.h"

#include <atomic>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <string>
#include <vector>

START_NAMESPACE_DISTRHO

class SoundFoundryPlugin final : public Plugin {
public:
    SoundFoundryPlugin() : Plugin(soundfoundry::ParameterCount, 0, 3) {
        for (unsigned i = 0; i < soundfoundry::ParameterCount; ++i)
            parameters_[i].store(soundfoundry::parameters[i].initial, std::memory_order_relaxed);
        processor_.prepare(getSampleRate());
        prepareAnalysis(getSampleRate());
        applyPreset(0, 0);
    }

protected:
    const char* getLabel() const override { return "soundfoundry"; }
    const char* getDescription() const override {
        return "SoundFoundry local mixing channel strip. Adaptive processing is an experimental preview.";
    }
    const char* getMaker() const override { return "SoundFoundry contributors"; }
    const char* getHomePage() const override { return "https://github.com/DanielMigchels/SoundFoundry"; }
    const char* getLicense() const override { return "MIT"; }
    uint32_t getVersion() const override {
        return d_version(SOUNDFOUNDRY_VERSION_MAJOR, SOUNDFOUNDRY_VERSION_MINOR, SOUNDFOUNDRY_VERSION_PATCH);
    }

    uint32_t getTailLengthSamples() const override {
        const double rate = getSampleRate();
        if (!std::isfinite(rate) || rate <= 0)
            return 0;
        const bool delayOn = parameters_[soundfoundry::DelayEnabled].load(std::memory_order_relaxed) > 0.5f &&
            parameters_[soundfoundry::DelayMix].load(std::memory_order_relaxed) > 0.0f;
        const bool reverbOn = parameters_[soundfoundry::ReverbEnabled].load(std::memory_order_relaxed) > 0.5f &&
            parameters_[soundfoundry::ReverbMix].load(std::memory_order_relaxed) > 0.0f;
        const double delayTail = delayOn
            ? parameters_[soundfoundry::DelayTime].load(std::memory_order_relaxed) * 0.007 : 0.0;
        const double reverbTail = reverbOn
            ? parameters_[soundfoundry::ReverbTime].load(std::memory_order_relaxed) : 0.0;
        return static_cast<uint32_t>(std::ceil((delayTail + reverbTail) * rate));
    }

    void initAudioPort(bool input, uint32_t index, AudioPort& port) override {
        Plugin::initAudioPort(input, index, port);
        if (input && index >= 2) {
            port.groupId = 1;
            port.hints |= kAudioPortIsSidechain;
        } else {
            port.groupId = kPortGroupStereo;
        }
    }

    void initParameter(uint32_t index, Parameter& parameter) override {
        const auto& info = soundfoundry::parameters[index];
        parameter.name = info.name;
        parameter.symbol = info.symbol;
        parameter.unit = info.unit;
        const bool output = soundfoundry::isOutputParameter(index);
        parameter.hints = output ? kParameterIsOutput : kParameterIsAutomatable;
        if (!output && info.toggle)
            parameter.hints |= kParameterIsBoolean | kParameterIsInteger;
        if (index == soundfoundry::SourceSelector || index == soundfoundry::StyleSelector ||
            index == soundfoundry::VoiceVariant ||
            index == soundfoundry::AdaptiveStatus)
            parameter.hints |= kParameterIsInteger;
        parameter.ranges.min = info.min;
        parameter.ranges.max = info.max;
        parameter.ranges.def = info.initial;
        if (index == soundfoundry::SourceSelector) {
            parameter.enumValues.count = soundfoundry::SourceCount;
            parameter.enumValues.restrictedMode = true;
            auto* values = new ParameterEnumerationValue[soundfoundry::SourceCount];
            for (unsigned i = 0; i < soundfoundry::SourceCount; ++i) {
                values[i].label = soundfoundry::sources[i].name;
                values[i].value = static_cast<int>(i);
            }
            parameter.enumValues.values = values;
        } else if (index == soundfoundry::StyleSelector || index == soundfoundry::AdaptiveStatus ||
                   index == soundfoundry::VoiceVariant) {
            static constexpr const char* styles[] = {
                "Style 1", "Style 2", "Style 3", "Style 4", "Style 5", "Style 6",
                "Style 7", "Style 8", "Style 9", "Style 10", "Style 11", "Style 12"
            };
            static_assert(std::size(styles) == soundfoundry::StyleCount);
            static const char* const states[] = {"Off", "Learning", "Insufficient input", "Settled", "Relearning", "Paused"};
            static const char* const voices[] = {"Neutral variant", "Male starting variant", "Female starting variant"};
            const bool status = index == soundfoundry::AdaptiveStatus;
            const bool voice = index == soundfoundry::VoiceVariant;
            parameter.enumValues.count = status ? 6 : voice ? 3 : soundfoundry::StyleCount;
            parameter.enumValues.restrictedMode = true;
            auto* values = new ParameterEnumerationValue[parameter.enumValues.count];
            for (uint32_t i = 0; i < parameter.enumValues.count; ++i) {
                values[i].label = status ? states[i] : voice ? voices[i] : styles[i];
                values[i].value = static_cast<int>(i);
            }
            parameter.enumValues.values = values;
        }
    }

    void initState(uint32_t index, State& state) override {
        state.hints = kStateIsHostWritable;
        if (index == 0) {
            state.key = "adaptive-lifecycle";
            state.label = "Adaptive lifecycle";
            state.defaultValue = "0";
        } else if (index == 1) {
            state.key = "adaptive-locks";
            state.label = "Adaptive manual locks";
            state.defaultValue = "0";
        } else {
            state.key = "adaptive-gain";
            state.label = "Adaptive applied gain";
            state.defaultValue = "0";
        }
    }

    float getParameterValue(uint32_t index) const override {
        return parameters_[index].load(std::memory_order_relaxed);
    }

    void setParameterValue(uint32_t index, float value) override {
        if (index >= soundfoundry::ParameterCount || !std::isfinite(value))
            return;
        if (soundfoundry::isOutputParameter(index))
            return;
        const auto& info = soundfoundry::parameters[index];
        value = std::clamp(value, info.min, info.max);
        parameters_[index].store(value, std::memory_order_relaxed);
        if (index == soundfoundry::SourceSelector || index == soundfoundry::StyleSelector) {
            const unsigned source = static_cast<unsigned>(std::lround(
                parameters_[soundfoundry::SourceSelector].load(std::memory_order_relaxed)));
            const unsigned style = static_cast<unsigned>(std::lround(
                parameters_[soundfoundry::StyleSelector].load(std::memory_order_relaxed)));
            applyPreset(source, style);
            beginLearning(false);
        } else if (index == soundfoundry::RelearnTrigger && value > 0.5f) {
            relearnRequested_.store(true, std::memory_order_release);
            parameters_[index].store(0, std::memory_order_relaxed);
        } else if (index == soundfoundry::ResetTrigger && value > 0.5f) {
            locks_.store(0, std::memory_order_relaxed);
            parameters_[index].store(0, std::memory_order_relaxed);
        } else if (index == soundfoundry::AdaptiveEnabled) {
            if (value > 0.5f && lifecycle_.load(std::memory_order_relaxed) == Off)
                beginLearning(false);
            if (value <= 0.5f)
                lifecycle_.store(Off, std::memory_order_relaxed);
        } else if (isAdaptable(index) && parameters_[soundfoundry::AdaptiveEnabled].load(std::memory_order_relaxed) > 0.5f) {
            locks_.fetch_or(uint64_t{1} << index, std::memory_order_relaxed);
        }
    }

    String getState(const char* key) const override {
        if (std::strcmp(key, "adaptive-locks") == 0)
            return String(std::to_string(locks_.load(std::memory_order_relaxed)).c_str());
        if (std::strcmp(key, "adaptive-lifecycle") == 0)
            return String(std::to_string(lifecycle_.load(std::memory_order_relaxed)).c_str());
        if (std::strcmp(key, "adaptive-gain") == 0)
            return String(std::to_string(adaptiveGainDb_.load(std::memory_order_relaxed)).c_str());
        return String("0");
    }

    void setState(const char* key, const char* value) override {
        if (std::strcmp(key, "adaptive-locks") == 0) {
            char* end = nullptr;
            errno = 0;
            const auto parsed = std::strtoull(value, &end, 10);
            if (errno == 0 && end != value && *end == '\0')
                locks_.store(parsed, std::memory_order_relaxed);
        } else if (std::strcmp(key, "adaptive-lifecycle") == 0) {
            char* end = nullptr;
            errno = 0;
            const long parsed = std::strtol(value, &end, 10);
            if (errno == 0 && end != value && *end == '\0' && parsed >= Off && parsed <= Paused)
                lifecycle_.store(parsed == Learning || parsed == Relearning ? Paused :
                                 static_cast<int>(parsed), std::memory_order_relaxed);
        } else if (std::strcmp(key, "adaptive-gain") == 0) {
            char* end = nullptr;
            errno = 0;
            const float parsed = std::strtof(value, &end);
            if (errno == 0 && end != value && *end == '\0' && std::isfinite(parsed))
                adaptiveGainDb_.store(std::clamp(parsed, -6.0f, 3.0f), std::memory_order_relaxed);
        }
    }

    void sampleRateChanged(double rate) override {
        processor_.prepare(rate);
        prepareAnalysis(rate);
    }

    void activate() override {
        processor_.reset();
        rmsSum_ = 0;
        rmsPosition_ = 0;
        rmsFilled_ = 0;
    }

    void run(const float** inputs, float** outputs, uint32_t frames) override {
        soundfoundry::Values values;
        for (unsigned i = 0; i < soundfoundry::ParameterCount; ++i)
            values[i] = parameters_[i].load(std::memory_order_relaxed);

        const auto& time = getTimePosition();
        if (!time.offline && relearnRequested_.exchange(false, std::memory_order_acq_rel))
            beginLearning(true);
        if (!time.offline && values[soundfoundry::AdaptiveEnabled] > 0.5f &&
            (lifecycle_.load(std::memory_order_relaxed) == Learning ||
             lifecycle_.load(std::memory_order_relaxed) == Relearning))
            updateLearning(inputs, frames, time.playing, values);

        values[soundfoundry::AdaptiveGainDb] = adaptiveGainDb_.load(std::memory_order_relaxed);
        processor_.process(inputs, outputs, inputs[2], inputs[3], frames, values);
        parameters_[soundfoundry::InvalidInput].store(processor_.invalidInput() ? 1.0f : 0.0f, std::memory_order_relaxed);
        parameters_[soundfoundry::AdaptiveStatus].store(static_cast<float>(lifecycle_.load(std::memory_order_relaxed)), std::memory_order_relaxed);
        parameters_[soundfoundry::AdaptiveGainDb].store(
            adaptiveGainDb_.load(std::memory_order_relaxed), std::memory_order_relaxed);
        parameters_[soundfoundry::ComparisonAvailable].store(processor_.comparisonAvailable() ? 1.0f : 0.0f, std::memory_order_relaxed);
        parameters_[soundfoundry::InputPeak].store(processor_.inputPeak(), std::memory_order_relaxed);
        parameters_[soundfoundry::InputRmsDb].store(processor_.inputMeter().rmsDb(), std::memory_order_relaxed);
        parameters_[soundfoundry::InputWindowPeakDb].store(processor_.inputMeter().peakDb(), std::memory_order_relaxed);
        parameters_[soundfoundry::OutputPeak].store(processor_.outputPeak(), std::memory_order_relaxed);
        parameters_[soundfoundry::InputClip].store(processor_.inputPeak() >= 1.0f ? 1.0f : 0.0f, std::memory_order_relaxed);
        parameters_[soundfoundry::OutputClip].store(processor_.outputPeak() >= 1.0f ? 1.0f : 0.0f, std::memory_order_relaxed);
        parameters_[soundfoundry::StereoCorrelation].store(processor_.correlation(), std::memory_order_relaxed);
        parameters_[soundfoundry::StereoCorrelationAvailable].store(processor_.stereoCorrelationAvailable() ? 1.0f : 0.0f, std::memory_order_relaxed);
        parameters_[soundfoundry::GainReductionDb].store(processor_.gainReductionDb(), std::memory_order_relaxed);
    }

private:
    enum Lifecycle : int { Off, Learning, Insufficient, Settled, Relearning, Paused };

    static bool isAdaptable(unsigned index) {
        return index == soundfoundry::OutputGain || index == soundfoundry::Punch ||
               index == soundfoundry::Body || index == soundfoundry::Clarity ||
               index == soundfoundry::Control || index == soundfoundry::Glue ||
               index == soundfoundry::Tone;
    }

    void applyPreset(unsigned source, unsigned style) {
        const auto values = soundfoundry::makePreset(source, style);
        for (unsigned i = 0; i < soundfoundry::ParameterCount; ++i) {
            if (!soundfoundry::isPresetControl(i))
                continue;
            parameters_[i].store(values[i], std::memory_order_relaxed);
        }
        parameters_[soundfoundry::SourceSelector].store(values[soundfoundry::SourceSelector], std::memory_order_relaxed);
        parameters_[soundfoundry::StyleSelector].store(values[soundfoundry::StyleSelector], std::memory_order_relaxed);
        locks_.store(0, std::memory_order_relaxed);
        adaptiveGainDb_.store(0, std::memory_order_relaxed);
    }

    void beginLearning(bool relearn) {
        if (parameters_[soundfoundry::AdaptiveEnabled].load(std::memory_order_relaxed) <= 0.5f)
            return;
        qualifyingSamples_ = playingSamples_ = 0;
        rmsSum_ = 0;
        rmsPosition_ = 0;
        rmsFilled_ = 0;
        if (relearn)
            locks_.store(0, std::memory_order_relaxed);
        lifecycle_.store(relearn ? Relearning : Learning, std::memory_order_relaxed);
    }

    void prepareAnalysis(double rate) {
        if (!std::isfinite(rate) || rate < 8000 || rate > 384000) {
            rmsWindow_.clear();
            return;
        }
        try {
            rmsWindow_.assign(static_cast<std::size_t>(rate * 0.4), 0.0f);
            sampleRate_ = rate;
        } catch (const std::bad_alloc&) {
            rmsWindow_.clear();
            lifecycle_.store(Insufficient, std::memory_order_relaxed);
        }
    }

    void updateLearning(const float** inputs, uint32_t frames, bool playing, const soundfoundry::Values& values) {
        if (!playing || rmsWindow_.empty())
            return;
        const float threshold = std::pow(10.0f, -60.0f / 20.0f);
        bool qualifiedInput = false;
        for (uint32_t i = 0; i < frames; ++i) {
            const float left = std::isfinite(inputs[0][i]) ? inputs[0][i] : 0.0f;
            const float right = std::isfinite(inputs[1][i]) ? inputs[1][i] : 0.0f;
            const float power = (left * left + right * right) * 0.5f;
            const float previous = rmsFilled_ == rmsWindow_.size() ? rmsWindow_[rmsPosition_] : 0.0f;
            rmsSum_ += power - previous;
            rmsWindow_[rmsPosition_] = power;
            rmsPosition_ = (rmsPosition_ + 1) % rmsWindow_.size();
            rmsFilled_ = std::min(rmsFilled_ + 1, rmsWindow_.size());
            ++playingSamples_;
            const float rms = std::sqrt(static_cast<float>(std::max(0.0, rmsSum_ / rmsFilled_)));
            if (rms > threshold) {
                qualifiedInput = true;
                ++qualifyingSamples_;
            }

            if (qualifyingSamples_ >= static_cast<uint64_t>(sampleRate_ * 20.0)) {
                lifecycle_.store(Settled, std::memory_order_relaxed);
                break;
            }
            if (playingSamples_ >= static_cast<uint64_t>(sampleRate_ * 60.0)) {
                lifecycle_.store(Insufficient, std::memory_order_relaxed);
                break;
            }
        }

        if (qualifiedInput &&
            (lifecycle_.load(std::memory_order_relaxed) == Learning ||
             lifecycle_.load(std::memory_order_relaxed) == Relearning)) {
            const float rms = std::sqrt(static_cast<float>(std::max(0.0, rmsSum_ / std::max<std::size_t>(rmsFilled_, 1))));
            const float measuredDb = rms > 1.0e-8f ? 20.0f * std::log10(rms) : -160.0f;
            const float desired = std::clamp(soundfoundry::inputReferenceDb - measuredDb -
                                              values[soundfoundry::InputTrim], -6.0f, 3.0f);
            const bool locked = (locks_.load(std::memory_order_relaxed) &
                                 (uint64_t{1} << soundfoundry::OutputGain)) != 0;
            if (!locked) {
                const float maxStep = static_cast<float>(frames / sampleRate_ * 0.5);
                float gain = adaptiveGainDb_.load(std::memory_order_relaxed);
                gain += std::clamp(desired - gain, -maxStep, maxStep);
                adaptiveGainDb_.store(std::clamp(gain, -6.0f, 3.0f), std::memory_order_relaxed);
            }
        }
    }

    static_assert(std::atomic<float>::is_always_lock_free, "Audio parameters must be lock-free");
    soundfoundry::Processor processor_;
    std::array<std::atomic<float>, soundfoundry::ParameterCount> parameters_{};
    std::atomic<uint64_t> locks_{0};
    std::atomic<int> lifecycle_{Off};
    std::atomic<bool> relearnRequested_{false};
    std::vector<float> rmsWindow_;
    double sampleRate_ = 48000;
    std::size_t rmsPosition_ = 0;
    std::size_t rmsFilled_ = 0;
    double rmsSum_ = 0;
    uint64_t qualifyingSamples_ = 0, playingSamples_ = 0;
    std::atomic<float> adaptiveGainDb_{0};
    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SoundFoundryPlugin)
};

Plugin* createPlugin() { return new SoundFoundryPlugin(); }

END_NAMESPACE_DISTRHO
