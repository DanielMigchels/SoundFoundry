#include "Presets.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <limits>
#include <string_view>
#include <vector>

using namespace soundfoundry;

struct Audio {
    explicit Audio(unsigned size)
        : left(size), right(size), outLeft(size), outRight(size), sideLeft(size), sideRight(size) {}
    void run(Processor& processor, const Values& values) {
        const float* in[] = {left.data(), right.data()};
        float* out[] = {outLeft.data(), outRight.data()};
        processor.process(in, out, static_cast<unsigned>(left.size()), values);
    }
    void runWithSidechain(Processor& processor, const Values& values) {
        const float* in[] = {left.data(), right.data()};
        float* out[] = {outLeft.data(), outRight.data()};
        processor.process(in, out, sideLeft.data(), sideRight.data(),
                          static_cast<unsigned>(left.size()), values);
    }
    std::vector<float> left, right, outLeft, outRight, sideLeft, sideRight;
};

int main() {
    constexpr unsigned rate = 48000;
    Processor processor;
    processor.prepare(rate);
    auto params = defaults();
    Audio audio(rate);
    std::fill(audio.left.begin(), audio.left.end(), 0.25f);
    std::fill(audio.right.begin(), audio.right.end(), -0.125f);
    audio.left[0] = std::numeric_limits<float>::quiet_NaN();
    audio.run(processor, params);
    if (audio.outLeft[0] != 0.0f || !processor.invalidInput() ||
        std::fabs(audio.outLeft.back() - 0.25f) > 0.0001f)
        return 1;

    processor.reset();
    params[WidthEnabled] = 1;
    params[Width] = 200;
    audio.left[0] = 0.25f;
    audio.run(processor, params);
    if (audio.outLeft.back() <= 0.25f ||
        std::fabs(audio.outLeft.back() + audio.outRight.back() - 0.125f) > 0.0001f)
        return 2;

    if (isPresetControl(Pan) || isOutputParameter(Pan) ||
        parameters[Pan].min != -100 || parameters[Pan].max != 100 || parameters[Pan].initial != 0)
        return 36;

    processor.reset();
    params = defaults();
    std::fill(audio.left.begin(), audio.left.end(), 0.25f);
    std::fill(audio.right.begin(), audio.right.end(), 0.25f);
    audio.run(processor, params);
    if (std::fabs(audio.outLeft.back() - 0.25f) > 0.0001f ||
        std::fabs(audio.outRight.back() - 0.25f) > 0.0001f)
        return 37;

    for (const float panValue : {-100.0f, 100.0f}) {
        processor.reset();
        params = defaults();
        params[Pan] = panValue;
        audio.run(processor, params);
        const float expected = 0.25f * 1.41421356f;
        if (std::fabs(audio.outLeft.back() - (panValue < 0 ? expected : 0.0f)) > 0.0002f ||
            std::fabs(audio.outRight.back() - (panValue < 0 ? 0.0f : expected)) > 0.0002f)
            return 38;
    }

    processor.reset();
    params = defaults();
    params[Pan] = 65;
    std::fill(audio.left.begin(), audio.left.end(), 0.25f);
    std::fill(audio.right.begin(), audio.right.end(), -0.25f);
    audio.run(processor, params);
    if (std::fabs((audio.outLeft.back() - audio.outRight.back()) - 0.5f) > 0.0002f)
        return 39;

    processor.reset();
    params = defaults();
    params[LimiterEnabled] = 1;
    params[Ceiling] = -6;
    std::fill(audio.left.begin(), audio.left.end(), 2.0f);
    std::fill(audio.right.begin(), audio.right.end(), -2.0f);
    audio.run(processor, params);
    if (*std::max_element(audio.outLeft.begin(), audio.outLeft.end()) >
        std::pow(10.0f, -6.0f / 20) + 0.0001f)
        return 3;

    processor.reset();
    params = defaults();
    params[DelayEnabled] = 1;
    params[DelayMix] = 100;
    params[DelayTime] = 10;
    std::fill(audio.left.begin(), audio.left.end(), 0.0f);
    std::fill(audio.right.begin(), audio.right.end(), 0.0f);
    audio.run(processor, params);
    audio.left[0] = 1.0f;
    audio.run(processor, params);
    if (std::fabs(audio.outLeft[480]) < 0.5f)
        return 4;

    for (unsigned index : {HighPassEnabled, LowPassEnabled, GateEnabled, CompressorEnabled,
                           SaturationEnabled, DistortionEnabled, DelayEnabled, ReverbEnabled,
                           WidthEnabled, LimiterEnabled})
        params[index] = 1;
    audio.left[0] = std::numeric_limits<float>::infinity();
    audio.run(processor, params);
    for (unsigned i = 0; i < rate; ++i)
        if (!std::isfinite(audio.outLeft[i]) || !std::isfinite(audio.outRight[i]))
            return 5;

    processor.reset();
    params = defaults();
    params[HighPassEnabled] = 1;
    params[HighPassFrequency] = 500;
    std::fill(audio.left.begin(), audio.left.end(), 0.5f);
    std::fill(audio.right.begin(), audio.right.end(), 0.5f);
    audio.run(processor, params);
    if (std::fabs(audio.outLeft.back()) > 0.001f)
        return 6;

    processor.reset();
    params = defaults();
    params[LowPassEnabled] = 1;
    params[LowPassFrequency] = 1000;
    for (unsigned i = 0; i < rate; ++i)
        audio.left[i] = audio.right[i] = i % 2 ? -0.5f : 0.5f;
    audio.run(processor, params);
    if (std::fabs(audio.outLeft.back()) > 0.1f)
        return 7;

    processor.reset();
    params = defaults();
    params[GateEnabled] = 1;
    params[GateThreshold] = -20;
    std::fill(audio.left.begin(), audio.left.end(), 0.01f);
    std::fill(audio.right.begin(), audio.right.end(), 0.01f);
    audio.run(processor, params);
    if (std::fabs(audio.outLeft.back()) > 0.0001f)
        return 8;

    processor.reset();
    params = defaults();
    params[CompressorEnabled] = 1;
    params[CompressorThreshold] = -24;
    params[CompressorRatio] = 4;
    std::fill(audio.left.begin(), audio.left.end(), 0.5f);
    std::fill(audio.right.begin(), audio.right.end(), 0.5f);
    audio.run(processor, params);
    if (!(audio.outLeft.back() > 0.0f && audio.outLeft.back() < 0.2f) ||
        processor.gainReductionDb() < 1.0f)
        return 9;

    processor.reset();
    params = defaults();
    params[CompressorEnabled] = 1;
    params[CompressorThreshold] = -24;
    params[CompressorRatio] = 4;
    params[SidechainEnabled] = 1;
    params[SidechainAmount] = 100;
    std::fill(audio.left.begin(), audio.left.end(), 0.1f);
    std::fill(audio.right.begin(), audio.right.end(), 0.1f);
    std::fill(audio.sideLeft.begin(), audio.sideLeft.end(), 0.0f);
    std::fill(audio.sideRight.begin(), audio.sideRight.end(), 0.0f);
    audio.runWithSidechain(processor, params);
    const float untriggered = audio.outLeft.back();
    processor.reset();
    std::fill(audio.sideLeft.begin(), audio.sideLeft.end(), 1.0f);
    std::fill(audio.sideRight.begin(), audio.sideRight.end(), 1.0f);
    audio.runWithSidechain(processor, params);
    if (!(audio.outLeft.back() < untriggered * 0.5f))
        return 13;

    processor.reset();
    params = defaults();
    params[LimiterEnabled] = 1;
    params[Ceiling] = -6;
    params[ComparisonEnabled] = 1;
    params[ComparisonTrim] = 6;
    std::fill(audio.left.begin(), audio.left.end(), 2.0f);
    std::fill(audio.right.begin(), audio.right.end(), 2.0f);
    audio.run(processor, params);
    if (audio.outLeft.back() < 3.9f || audio.outLeft.back() > 4.1f || processor.comparisonAvailable())
        return 14;

    processor.reset();
    params = defaults();
    params[OutputGain] = 6;
    std::fill(audio.left.begin(), audio.left.end(), 0.1f);
    std::fill(audio.right.begin(), audio.right.end(), 0.1f);
    audio.run(processor, params);
    float processedPower = 0;
    for (float sample : audio.outLeft)
        processedPower += sample * sample;
    processedPower /= rate;
    params[ComparisonEnabled] = 1;
    audio.run(processor, params);
    float comparedPower = 0;
    for (unsigned i = rate / 2; i < rate; ++i)
        comparedPower += audio.outLeft[i] * audio.outLeft[i];
    comparedPower /= rate / 2;
    const float matchDifferenceDb = std::fabs(10.0f * std::log10(comparedPower / processedPower));
    if (!processor.comparisonAvailable() || matchDifferenceDb > 0.5f)
        return 20;

    std::fill(audio.left.begin(), audio.left.end(), 0.5f);
    std::fill(audio.right.begin(), audio.right.end(), 0.5f);
    for (unsigned effect : {SaturationEnabled, DistortionEnabled}) {
        processor.reset();
        params = defaults();
        params[effect] = 1;
        audio.run(processor, params);
        if (std::fabs(audio.outLeft.back() - 0.5f) < 0.01f)
            return 10;
    }

    processor.reset();
    params = defaults();
    for (unsigned i = 0; i < rate; ++i) {
        audio.left[i] = audio.right[i] =
            0.5f * std::sin(6.28318530718f * 8000.0f * static_cast<float>(i) / rate);
    }
    audio.run(processor, params);
    float untreatedPower = 0;
    for (float sample : audio.outLeft)
        untreatedPower += sample * sample;
    processor.reset();
    params[DeEsserEnabled] = 1;
    params[DeEsserThreshold] = -40;
    params[DeEsserFrequency] = 5000;
    params[DeEsserAmount] = 100;
    audio.run(processor, params);
    float treatedPower = 0;
    for (float sample : audio.outLeft)
        treatedPower += sample * sample;
    if (!(treatedPower < untreatedPower * 0.5f))
        return 19;

    processor.reset();
    params = defaults();
    params[ReverbEnabled] = 1;
    params[ReverbMix] = 100;
    std::fill(audio.left.begin(), audio.left.end(), 0.0f);
    std::fill(audio.right.begin(), audio.right.end(), 0.0f);
    audio.run(processor, params);
    audio.left[0] = 1.0f;
    audio.run(processor, params);
    if (std::fabs(audio.outLeft[1425]) < 0.1f)
        return 11;

    processor.reset();
    params = defaults();
    params[SourceSelector] = Vocals;
    std::fill(audio.left.begin(), audio.left.end(), 0.5f);
    std::fill(audio.right.begin(), audio.right.end(), 0.5f);
    audio.run(processor, params);
    const float neutralVoice = audio.outLeft.back();
    processor.reset();
    params[VoiceVariant] = 2;
    audio.run(processor, params);
    if (std::fabs(audio.outLeft.back() - neutralVoice) < 0.02f)
        return 18;

    for (unsigned source : {LeadVocals, BackingVocals, Organ, Keys}) {
        auto voice = makePreset(source, 0);
        auto variant = voice;
        variant[VoiceVariant] = 1;
        applyMusicalControls(voice);
        applyMusicalControls(variant);
        const bool changed = variant[LowTone] > voice[LowTone] && variant[HighTone] < voice[HighTone];
        if (changed != (source == LeadVocals || source == BackingVocals))
            return 21;
    }

    for (unsigned i = 0; i < rate; ++i)
        audio.left[i] = audio.right[i] = i % 2 ? -.1f : .1f;
    params = defaults();
    auto trebleLevel = [&](float intensity) {
        processor.reset();
        params[Intensity] = intensity;
        audio.run(processor, params);
        return std::fabs(audio.outLeft.back());
    };
    const float soft = trebleLevel(-100);
    const float neutral = trebleLevel(0);
    const float harsh = trebleLevel(100);
    if (!(soft < neutral && neutral < harsh) || std::fabs(neutral - .1f) > .0001f)
        return 22;
    params[ToneEnabled] = 0;
    const float bypassed = trebleLevel(-100);
    if (std::fabs(bypassed - trebleLevel(100)) > .0001f)
        return 23;

    params = defaults();
    processor.reset();
    auto measure = [&] {
        audio.run(processor, params);
        params[InputRmsDb] = processor.inputMeter().rmsDb();
        params[InputWindowPeakDb] = processor.inputMeter().peakDb();
        return checkInputLevel(params);
    };
    for (float db : {-30.f, -9.f}) {
        const float level = std::pow(10.f, db / 20);
        std::fill(audio.left.begin(), audio.left.end(), level);
        std::fill(audio.right.begin(), audio.right.end(), -level);
        params[InputTrim] = 0;
        const auto before = measure();
        if (before.status != (db < -18 ? LevelCheck::Low : LevelCheck::High) ||
            std::fabs(before.suggestedTrim + db + 18) > .001f)
            return 26;
        params[InputTrim] = before.suggestedTrim;
        const auto after = measure();
        if (after.status != LevelCheck::InRange || std::fabs(after.suggestedTrim - params[InputTrim]) > .001f ||
            std::fabs(processor.inputPeak() - level) > .0001f ||
            std::fabs(audio.outLeft.back() - .12589254f) > .0001f ||
            std::fabs(audio.outRight.back() + .12589254f) > .0001f)
            return 27;
    }
    params[InputTrim] = 0;
    std::fill(audio.left.begin(), audio.left.end(), 0.f);
    std::fill(audio.right.begin(), audio.right.end(), 0.f);
    if (measure().status != LevelCheck::NoSignal)
        return 28;
    audio.right.back() = 1.f;
    const auto transient = measure();
    if (transient.status != LevelCheck::PeakHigh || std::fabs(transient.suggestedTrim + 3) > .001f)
        return 29;
    params[InputTrim] = transient.suggestedTrim;
    if (checkInputLevel(params).status != LevelCheck::PeakLimited)
        return 30;

    InputMeter meter;
    meter.reset(44100);
    for (int i = 0; i < 17639; ++i)
        meter.push(.1f, 0, true);
    if (meter.rmsDb() > -60)
        return 31;
    meter.push(.1f, 0, true);
    if (std::fabs(meter.rmsDb() + 23.0103f) > .001f)
        return 32;
    meter.push(0, 0, false);
    if (meter.rmsDb() > -60)
        return 33;

    params = defaults();
    params[CompressorEnabled] = 1;
    params[CompressorThreshold] = -12;
    std::fill(audio.left.begin(), audio.left.end(), .1f);
    std::fill(audio.right.begin(), audio.right.end(), .1f);
    processor.reset();
    audio.run(processor, params);
    params[InputTrim] = 12;
    audio.run(processor, params);
    if (processor.gainReductionDb() < 2 || std::fabs(audio.outLeft.front() - .1f) > .001f)
        return 34;
    params[InputTrim] = -12;
    processor.reset();
    audio.run(processor, params);
    if (std::fabs(audio.outLeft.front() - .02511886f) > .0001f)
        return 35;

    Audio probe(4096);
    for (unsigned i = 0; i < probe.left.size(); ++i) {
        probe.left[i] = .35f * std::sin(i * .024f) + .12f * std::sin(i * .97f);
        probe.right[i] = .3f * std::sin(i * .041f) - .1f * std::sin(i * .77f);
    }
    for (unsigned source = 0; source < SourceCount; ++source) {
        std::array<std::vector<float>, StyleCount> renders;
        for (unsigned style = 0; style < StyleCount; ++style) {
            const auto& entry = styles::banks[source][style];
            if (!sources[source].name || !entry.name || !entry.name[0])
                return 15;
            const auto preset = makePreset(source, style);
            if (preset[SourceSelector] != static_cast<float>(source) ||
                preset[StyleSelector] != static_cast<float>(style) ||
                preset[Intensity] != 0 || preset[SidechainEnabled] != 0)
                return 16;
            for (unsigned parameter = 0; parameter < ParameterCount; ++parameter) {
                if (!std::isfinite(preset[parameter]) ||
                    preset[parameter] < parameters[parameter].min ||
                    preset[parameter] > parameters[parameter].max)
                    return 17;
            }
            processor.reset();
            probe.run(processor, preset);
            const auto finite = [](float v) { return std::isfinite(v); };
            if (processor.invalidInput() ||
                !std::all_of(probe.outLeft.begin(), probe.outLeft.end(), finite) ||
                !std::all_of(probe.outRight.begin(), probe.outRight.end(), finite))
                return 24;
            for (unsigned previous = 0; previous < style; ++previous) {
                if (std::string_view(entry.name) == styles::banks[source][previous].name ||
                    probe.outLeft == renders[previous]) {
                    std::fprintf(stderr, "%s: duplicate name or render for %s and %s\n",
                                 sources[source].name, entry.name, styles::banks[source][previous].name);
                    return 25;
                }
            }
            renders[style] = probe.outLeft;
        }
    }

    processor.prepare(1000000);
    std::fill(audio.left.begin(), audio.left.end(), 0.5f);
    audio.run(processor, params);
    if (!processor.invalidInput() || audio.outLeft.back() != 0.0f)
        return 12;

    return 0;
}
