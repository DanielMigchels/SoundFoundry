#include "DistrhoUI.hpp"
#include "Presets.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstdio>
#include <iterator>
#include <utility>

START_NAMESPACE_DISTRHO

using namespace soundfoundry;

namespace {
using Ink = DGL_NAMESPACE::Color;
const Ink ivory(246, 239, 220), silver(188, 199, 201), amber(255, 185, 85);
const Ink mint(111, 228, 188), red(255, 99, 76), black(10, 13, 15);
constexpr float pi = 3.14159265f;
constexpr float width = DISTRHO_UI_DEFAULT_WIDTH, height = DISTRHO_UI_DEFAULT_HEIGHT;
constexpr float sliderLeft = 286, sliderLength = 256;

struct Dial {
    ParameterId id;
    const char* label;
};

struct Module {
    const char* name;
    ParameterId power;
    Dial dials[6];

    unsigned count() const {
        unsigned n = 0;
        while (n < std::size(dials) && dials[n].label)
            ++n;
        return n;
    }
};

struct Page {
    const char* name;
    Module modules[4];
    const char* hint;
};

constexpr Page pages[] = {
    {"MUSICAL", {
        {"Musical controls", ParameterCount, {{Punch, "PUNCH"}, {Body, "BODY"}, {Clarity, "CLARITY"},
            {Control, "CONTROL"}, {Glue, "GLUE"}, {Tone, "TONE"}}}
    }, "Presets are starting points. Drag vertically or scroll to adjust. Hold Shift for fine control."},
    {"EQ & FILTERS", {
        {"High-pass", HighPassEnabled, {{HighPassFrequency, "CUTOFF"}}},
        {"Low-pass", LowPassEnabled, {{LowPassFrequency, "CUTOFF"}}},
        {"Tone EQ", ToneEnabled, {{LowTone, "LOW GAIN"}, {HighTone, "HIGH GAIN"}}}
    }, "The EQ display includes the musical controls and the selected vocal variant."},
    {"DYNAMICS", {
        {"Noise gate", GateEnabled, {{GateThreshold, "THRESHOLD"}, {GateAttack, "ATTACK"}, {GateRelease, "RELEASE"}}},
        {"Compressor", CompressorEnabled, {{CompressorThreshold, "THRESHOLD"}, {CompressorRatio, "RATIO"}}}
    }, "Gain reduction shows the combined gate and compressor attenuation."},
    {"CHARACTER", {
        {"Saturation", SaturationEnabled, {{SaturationDrive, "DRIVE"}, {SaturationOutput, "OUTPUT"}}},
        {"Distortion", DistortionEnabled, {{DistortionDrive, "DRIVE"}, {DistortionOutput, "OUTPUT"}}}
    }, "Shape an existing recording. Use each output trim to compensate for changes in level."},
    {"SPACE", {
        {"Delay", DelayEnabled, {{DelayTime, "TIME"}, {DelayMix, "MIX"}}},
        {"Reverb", ReverbEnabled, {{ReverbTime, "DECAY"}, {ReverbMix, "MIX"}}},
        {"Stereo", WidthEnabled, {{Width, "WIDTH"}}},
        {"Pan", ParameterCount, {{Pan, "PAN"}}}
    }, "Center leaves the image unchanged. Pan shifts it while preserving the stereo side signal."},
    {"VOICE", {
        {"De-esser", DeEsserEnabled, {{DeEsserFrequency, "FREQUENCY"}, {DeEsserThreshold, "THRESHOLD"}, {DeEsserAmount, "AMOUNT"}}}
    }, "Reduce sibilance above the selected frequency. Vocal variants are optional tone starting points."},
    {"MASTER", {
        {"Limiter", LimiterEnabled, {{Ceiling, "CEILING"}}},
        {"Output", ParameterCount, {{OutputGain, "GAIN"}}},
        {"Comparison", ComparisonEnabled, {{ComparisonTrim, "DRY TRIM"}}},
        {"Sidechain", SidechainEnabled, {{SidechainAmount, "AMOUNT"}}}
    }, "The ceiling limits wet sample peaks. A kick send can trigger bass ducking; routing stays in REAPER."}
};

float normalized(ParameterId id, float v) {
    const auto& p = parameters[id];
    if (id == HighPassFrequency || id == LowPassFrequency || id == DelayTime)
        return std::log(v / p.min) / std::log(p.max / p.min);
    return (v - p.min) / (p.max - p.min);
}

float dialValue(ParameterId id, float amount) {
    const auto& p = parameters[id];
    amount = std::clamp(amount, 0.0f, 1.0f);
    if (id == HighPassFrequency || id == LowPassFrequency || id == DelayTime)
        return p.min * std::pow(p.max / p.min, amount);
    return p.min + amount * (p.max - p.min);
}

enum class Action { None, Tab, Dial, Slider, Switch, Reset, Source, Style, Select, Confirm, Cancel, Variant,
                    SetLevel, Unity };
enum class Dialog { None, Preset, Reset, Sidechain };

struct Hit {
    Action action = Action::None;
    unsigned id = 0;
    float x = 0, y = 0, w = 0, h = 0;
};
} // namespace

class SoundFoundryUI final : public UI {
public:
    SoundFoundryUI() : UI(DISTRHO_UI_DEFAULT_WIDTH, DISTRHO_UI_DEFAULT_HEIGHT) {
        const bool fontLoaded = loadSharedResources();
        DISTRHO_SAFE_ASSERT(fontLoaded);
        setGeometryConstraints(864, 528, true, false);
    }

protected:
    void parameterChanged(uint32_t index, float value) override {
        if (index >= ParameterCount || !std::isfinite(value))
            return;
        const auto& p = parameters[index];
        value = std::clamp(value, p.min, p.max);
        if (values_[index] != value) {
            values_[index] = value;
            repaint();
        }
    }

    void onNanoDisplay() override {
        save();
        scale(getWidth() / width, getHeight() / height);
        fontFace(NANOVG_DEJAVU_SANS_TTF);
        hitCount_ = 0;
        panel(0, 0, width, height, 0, Ink(52, 58, 63), Ink(26, 30, 34));
        drawHeader();
        drawMeters();
        drawRack();
        drawFooter();
        for (float x : {15.f, width - 15})
            for (float y : {16.f, height - 16})
                screw(x, y);
        if (menu_ != Action::None || dialog_ != Dialog::None) {
            hitCount_ = 0;
            if (menu_ != Action::None)
                drawMenu();
            else
                drawDialog();
        }
        restore();
    }

    bool onMouse(const MouseEvent& e) override {
        if (!e.press) {
            if (e.button != DGL_NAMESPACE::kMouseButtonLeft || drag_ == ParameterCount)
                return false;
            endDrag();
            return true;
        }
        if (e.button == DGL_NAMESPACE::kMouseButtonRight)
            return cancel();
        if (e.button != DGL_NAMESPACE::kMouseButtonLeft || drag_ != ParameterCount)
            return false;
        const auto hit = hitAt(e.pos);
        const auto id = static_cast<ParameterId>(hit.id);
        switch (hit.action) {
        case Action::SetLevel: {
            const auto check = checkInputLevel(values_);
            if (check.status != LevelCheck::NoSignal)
                send(InputTrim, check.suggestedTrim);
            break;
        }
        case Action::Unity: send(InputTrim, 0); break;
        case Action::Tab: page_ = hit.id; break;
        case Action::Source:
        case Action::Style: menu_ = hit.action; break;
        case Action::Select: {
            pendingSource_ = menu_ == Action::Source ? hit.id : source();
            pendingStyle_ = menu_ == Action::Style ? hit.id : 0;
            const bool same = menu_ == Action::Source ? hit.id == source() : hit.id == style();
            menu_ = Action::None;
            if (!same) {
                if (hasEdits())
                    dialog_ = Dialog::Preset;
                else
                    selectPreset();
            }
            break;
        }
        case Action::Dial:
            drag_ = id;
            lastPosition_ = e.pos.getY() * height / getHeight();
            editParameter(id, true);
            break;
        case Action::Slider:
            drag_ = id;
            lastPosition_ = e.pos.getX() * width / getWidth();
            sliderPosition_ = normalized(id, values_[id]);
            editParameter(id, true);
            if (!(e.mod & DGL_NAMESPACE::kModifierShift))
                setSlider((lastPosition_ - sliderLeft) / sliderLength, false);
            break;
        case Action::Switch:
            if (id == SidechainEnabled && !on(id))
                dialog_ = Dialog::Sidechain;
            else
                send(id, on(id) ? 0.f : 1.f);
            break;
        case Action::Variant:
            send(VoiceVariant, static_cast<float>((std::lround(values_[VoiceVariant]) + 1) % 3));
            break;
        case Action::Reset:
            resetIndex_ = hit.id;
            dialog_ = Dialog::Reset;
            break;
        case Action::Confirm:
            if (dialog_ == Dialog::Preset)
                selectPreset();
            else if (dialog_ == Dialog::Sidechain)
                send(SidechainEnabled, 1);
            else if (dialog_ == Dialog::Reset)
                resetModule();
            dialog_ = Dialog::None;
            break;
        case Action::Cancel: return cancel();
        case Action::None:
            if (menu_ != Action::None)
                return cancel();
            return dialog_ != Dialog::None;
        }
        hover_ = {};
        hitCount_ = 0;
        repaint();
        return true;
    }

    bool onMotion(const MotionEvent& e) override {
        if (drag_ == ParameterCount) {
            const auto hit = hitAt(e.pos);
            if (hit.action != hover_.action || hit.id != hover_.id) {
                hover_ = hit;
                repaint();
            }
            return hit.action != Action::None;
        }
        const bool fine = e.mod & DGL_NAMESPACE::kModifierShift;
        if (drag_ == Intensity) {
            const float x = e.pos.getX() * width / getWidth();
            setSlider(sliderPosition_ + (x - lastPosition_) / (fine ? 10 * sliderLength : sliderLength), fine);
            lastPosition_ = x;
        } else {
            const float y = e.pos.getY() * height / getHeight();
            adjust(drag_, (lastPosition_ - y) / (fine ? 1800.f : 180.f));
            lastPosition_ = y;
        }
        return true;
    }

    bool onScroll(const ScrollEvent& e) override {
        const auto hit = hitAt(e.pos);
        if (drag_ != ParameterCount || (hit.action != Action::Dial && hit.action != Action::Slider)
            || e.delta.getY() == 0)
            return false;
        const auto id = static_cast<ParameterId>(hit.id);
        editParameter(id, true);
        adjust(id, e.delta.getY() * (e.mod & DGL_NAMESPACE::kModifierShift ? 0.001f : 0.01f));
        editParameter(id, false);
        return true;
    }

    bool onKeyboard(const KeyboardEvent& e) override {
        return e.press && e.key == DGL_NAMESPACE::kKeyEscape && cancel();
    }

    void uiFocus(bool focus, DGL_NAMESPACE::CrossingMode mode) override {
        if (!focus) {
            hover_ = {};
            if (drag_ != ParameterCount)
                endDrag();
            repaint();
        }
        UI::uiFocus(focus, mode);
    }

private:
    Values values_ = makePreset(Master, 0);
    unsigned page_ = 0, pendingSource_ = 0, pendingStyle_ = 0, resetIndex_ = 0;
    ParameterId drag_ = ParameterCount;
    float lastPosition_ = 0, sliderPosition_ = 0;
    Action menu_ = Action::None;
    Dialog dialog_ = Dialog::None;
    Hit hover_{};
    std::array<Hit, SourceCount> hits_{};
    unsigned hitCount_ = 0;

    unsigned source() const { return std::lround(values_[SourceSelector]); }
    unsigned style() const { return std::lround(values_[StyleSelector]); }
    bool on(ParameterId id) const { return values_[id] > 0.5f; }

    bool hasEdits() const {
        const auto preset = makePreset(source(), style());
        for (unsigned i = 0; i < ParameterCount; ++i)
            if (isPresetControl(i) && std::fabs(values_[i] - preset[i]) > 0.0001f)
                return true;
        return false;
    }

    bool hovered(Action action, unsigned id) const {
        return hover_.action == action && hover_.id == id;
    }

    void region(Action action, unsigned id, float x, float y, float w, float h) {
        DISTRHO_SAFE_ASSERT_RETURN(hitCount_ < hits_.size(),);
        hits_[hitCount_++] = {action, id, x, y, w, h};
    }

    Hit hitAt(const DGL_NAMESPACE::Point<double>& pos) const {
        const float x = pos.getX() * width / getWidth(), y = pos.getY() * height / getHeight();
        for (unsigned i = 0; i < hitCount_; ++i) {
            const auto& r = hits_[i];
            if (x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h)
                return r;
        }
        return {};
    }

    bool cancel() {
        if (menu_ == Action::None && dialog_ == Dialog::None)
            return false;
        menu_ = Action::None;
        dialog_ = Dialog::None;
        hover_ = {};
        hitCount_ = 0;
        repaint();
        return true;
    }

    void endDrag() {
        editParameter(drag_, false);
        drag_ = ParameterCount;
        repaint();
    }

    void setSlider(float position, bool fine) {
        sliderPosition_ = std::clamp(position, 0.f, 1.f);
        const bool centered = !fine && std::fabs(sliderPosition_ - .5f) < .015f;
        setControl(Intensity, centered ? 0.f : dialValue(Intensity, sliderPosition_));
    }

    void adjust(ParameterId id, float delta) {
        setControl(id, dialValue(id, normalized(id, values_[id]) + delta));
    }

    void setControl(ParameterId id, float v) {
        parameterChanged(id, v);
        setParameterValue(id, v);
    }

    void send(ParameterId id, float v) {
        editParameter(id, true);
        setControl(id, v);
        if (id == ResetTrigger || id == RelearnTrigger) {
            setControl(id, 0);
        }
        editParameter(id, false);
    }

    void selectPreset() {
        const auto preset = makePreset(pendingSource_, pendingStyle_);
        send(SourceSelector, preset[SourceSelector]);
        send(StyleSelector, preset[StyleSelector]);
        for (unsigned i = 0; i < ParameterCount; ++i)
            if (isPresetControl(i))
                send(static_cast<ParameterId>(i), preset[i]);
        send(ResetTrigger, 1);
    }

    void resetModule() {
        const auto& module = pages[page_].modules[resetIndex_];
        const auto preset = makePreset(source(), style());
        if (page_ == 0)
            send(Intensity, preset[Intensity]);
        if (module.power != ParameterCount)
            send(module.power, preset[module.power]);
        for (const auto& dial : module.dials)
            if (dial.label)
                send(dial.id, preset[dial.id]);
    }

    void label(float x, float y, const char* s, float size, Ink color, int align = ALIGN_LEFT, float spacing = 0) {
        fontSize(size);
        textLetterSpacing(spacing);
        textAlign(align | ALIGN_MIDDLE);
        fillColor(color);
        text(x, y, s, nullptr);
    }

    void box(float x, float y, float w, float h, float r, Ink color) {
        beginPath(); roundedRect(x, y, w, h, r); fillColor(color); fill();
    }

    void panel(float x, float y, float w, float h, float r, Ink top, Ink bottom) {
        beginPath(); roundedRect(x, y, w, h, r);
        fillPaint(linearGradient(x, y, x, y + h, top, bottom)); fill();
    }

    void line(float x, float y, float x2, float y2, float weight, Ink color) {
        beginPath(); moveTo(x, y); lineTo(x2, y2);
        strokeColor(color); strokeWidth(weight); stroke();
    }

    void disc(float x, float y, float r, Ink top, Ink bottom) {
        beginPath(); circle(x, y, r);
        fillPaint(linearGradient(x, y - r, x, y + r, top, bottom)); fill();
    }

    void screw(float x, float y) {
        disc(x, y, 7, black, Ink(91, 98, 101));
        disc(x, y, 5, Ink(126, 133, 134), Ink(41, 45, 49));
        line(x - 3, y + 2, x + 3, y - 2, 2, black);
    }

    void lamp(float x, float y, Ink color, bool lit) {
        disc(x, y, 6, black, Ink(95, 98, 95));
        if (lit) {
            beginPath(); circle(x, y, 15);
            fillPaint(radialGradient(x, y, 2, 15, color.withAlpha(.42f), color.withAlpha(0))); fill();
        }
        disc(x, y, 4, lit ? ivory : Ink(49, 54, 56), lit ? color : black);
    }

    void key(float x, float y, float w, float h, const char* name, Action action, unsigned id, bool active = false) {
        region(action, id, x, y, w, h);
        box(x, y, w, h, 5, hovered(action, id) ? ivory : black);
        panel(x + 1, y + 1, w - 2, h - 2, 4, active ? Ink(45, 39, 29) : Ink(78, 85, 90), Ink(29, 33, 36));
        panel(x + 2, y + 2, w - 4, h - 5, 3, active ? Ink(254, 200, 117) : Ink(62, 69, 74),
              active ? Ink(225, 147, 48) : Ink(40, 45, 49));
        label(x + w / 2, y + h / 2, name, h >= 36 ? 15 : 13, active ? black : ivory, ALIGN_CENTER, .65f);
    }

    void selector(float x, float w, const char* title, const char* name, Action action) {
        region(action, 0, x, 15, w, 57);
        panel(x, 15, w, 57, 6, hovered(action, 0) ? amber : black, Ink(84, 90, 94));
        panel(x + 2, 17, w - 4, 53, 4, Ink(12, 17, 18), Ink(26, 33, 34));
        label(x + 17, 30, title, 12, silver, ALIGN_LEFT, 2);
        label(x + 17, 52, name, 20, amber);
        line(x + w - 44, 25, x + w - 44, 62, 1, silver.withAlpha(.2f));
        line(x + w - 29, 41, x + w - 23, 47, 2, ivory);
        line(x + w - 23, 47, x + w - 17, 41, 2, ivory);
    }

    void drawHeader() {
        panel(0, 0, width, 87, 0, Ink(59, 65, 70), Ink(34, 38, 42));
        constexpr float bars[] = {14, 29, 44, 23, 35, 16};
        for (unsigned i = 0; i < 6; ++i)
            box(38 + i * 8, 43 - bars[i] / 2, 5, bars[i], 2, amber);
        label(99, 34, "SOUNDFOUNDRY", 26, ivory, ALIGN_LEFT, 1.25f);
        label(101, 59, "STEREO CHANNEL STRIP", 12, silver, ALIGN_LEFT, 2.7f);
        selector(363, 342, "SOURCE", sources[source()].name, Action::Source);
        char title[32];
        std::snprintf(title, sizeof(title), "STYLE %02u%s", style() + 1, hasEdits() ? "  /  EDITED" : "");
        selector(719, 325, title, styles::banks[source()][style()].name, Action::Style);
    }

    void drawMeters() {
        panel(0, 87, width, 181, 0, Ink(14, 17, 19), Ink(34, 39, 43));
        line(0, 87, width, 87, 2, black);
        for (const auto& frame : {std::pair<float, float>{34, 282}, {328, 224}, {564, 252}, {828, 218}}) {
            panel(frame.first, 99, frame.second, 157, 8, black, Ink(82, 88, 91));
            box(frame.first + 2, 101, frame.second - 4, 153, 6, black);
        }
        drawInputCheck();
        label(341, 120, "PEAK LEVEL", 13, silver, ALIGN_LEFT, 1.4f);
        label(539, 120, "dBFS", 13, silver, ALIGN_RIGHT);
        for (int i = 0; i <= 4; ++i) {
            constexpr const char* marks[] = {"-48", "-36", "-24", "-12", "0"};
            label(378 + 28 * i, 137, marks[i], 11, silver, ALIGN_CENTER);
        }
        drawLevel(155, "IN", values_[InputPeak], on(InputClip));
        drawLevel(183, "OUT", values_[OutputPeak], on(OutputClip));
        line(341, 202, 539, 202, 1, silver.withAlpha(.24f));
        label(341, 220, "INPUT CORR", 12, silver, ALIGN_LEFT, .7f);
        if (on(StereoCorrelationAvailable)) {
            const float corr = values_[StereoCorrelation];
            line(341, 239, 539, 239, 4, Ink(55, 65, 67));
            line(440, 232, 440, 246, 1, silver);
            line(440, 239, 440 + 99 * corr, 239, 4, corr < 0 ? red : mint);
            char value[16];
            std::snprintf(value, sizeof(value), "%+.2f", corr);
            label(539, 220, value, 15, corr < 0 ? red : mint, ALIGN_RIGHT);
        } else {
            label(539, 220, "Unavailable", 14, silver, ALIGN_RIGHT);
        }
        save();
        translate(530, 0);
        drawReduction();
        restore();
        drawEQ();
    }

    void drawInputCheck() {
        const bool editing = drag_ == InputTrim || hovered(Action::Dial, InputTrim);
        const auto check = checkInputLevel(values_);
        const bool available = check.status != LevelCheck::NoSignal;
        const Ink accent = editing ? mint : amber;
        label(88, 120, "INPUT TRIM", 13, editing ? mint : silver, ALIGN_CENTER, .6f);
        region(Action::Dial, InputTrim, 39, 104, 98, 145);
        save();
        translate(88, 178);
        scale(.78f, .78f);
        drawKnob(0, 0, normalized(InputTrim, values_[InputTrim]), accent);
        restore();
        char value[32];
        std::snprintf(value, sizeof(value), "%+.1f dB", values_[InputTrim]);
        label(88, 233, value, 16, accent, ALIGN_CENTER);
        line(140, 111, 140, 244, 1, silver.withAlpha(.2f));

        const char* status[] = {"NO SIGNAL", "LOW", "IN RANGE", "HIGH", "PEAK HIGH", "PEAK LIMIT"};
        const Ink color = !available ? silver : check.status == LevelCheck::InRange ? mint
            : check.status == LevelCheck::High || check.status == LevelCheck::PeakHigh ? red : amber;
        label(227, 120, "LEVEL CHECK", 13, silver, ALIGN_CENTER, 1.4f);
        constexpr float mid = 227, y = 154, pixelsPerDb = 4;
        constexpr float band = inputToleranceDb * pixelsPerDb;
        label(155, 138, "-36", 11, silver);
        label(mid, 138, "-18", 12, mint, ALIGN_CENTER);
        label(299, 138, "0", 11, silver, ALIGN_RIGHT);
        line(155, y, mid - band, y, 7, amber.withAlpha(.55f));
        line(mid - band, y, mid + band, y, 7, mint);
        line(mid + band, y, 299, y, 7, red.withAlpha(.65f));
        if (available) {
            const float x = mid + pixelsPerDb * std::clamp(check.rmsDb - inputReferenceDb, -18.f, 18.f);
            line(x, y - 8, x, y + 8, 7, black);
            line(x, y - 8, x, y + 8, 3, ivory);
            std::snprintf(value, sizeof(value), "%.1f dBFS RMS", check.rmsDb);
        }
        label(mid, 177, available ? value : "Play audio", 15, ivory, ALIGN_CENTER);
        label(mid, 199, status[check.status], 14, color, ALIGN_CENTER, 1);
        if (available)
            key(149, 217, 100, 28, "SET LEVEL", Action::SetLevel, 0);
        else
            label(199, 231, "SET LEVEL", 13, silver.withAlpha(.45f), ALIGN_CENTER, .65f);
        key(254, 217, 52, 28, "0 dB", Action::Unity, 0);
    }

    void drawReduction() {
        const Ink scaleInk(55, 41, 27), hot(151, 45, 22);
        beginPath(); roundedRect(41, 106, 238, 143, 4);
        fillPaint(radialGradient(160, 166, 25, 157, Ink(255, 241, 193), Ink(187, 130, 64))); fill();
        panel(41, 106, 238, 19, 4, black.withAlpha(.28f), black.withAlpha(0));
        constexpr float x = 160, y = 220;
        const auto angle = [](float db) { return -1.07f + 2.14f * std::sqrt(db / 24.f); };
        for (int db = 0; db <= 24; ++db) {
            const float a = angle(db);
            const bool major = db == 0 || db == 1 || db == 3 || db == 6 || db == 12 || db == 18 || db == 24;
            const Ink ink = db >= 12 ? hot : scaleInk;
            const float r = major ? 84 : 79;
            line(x + 73 * std::sin(a), y - 73 * std::cos(a), x + r * std::sin(a), y - r * std::cos(a), major ? 2 : 1, ink);
            if (major) {
                char mark[8];
                std::snprintf(mark, sizeof(mark), "%d", db);
                label(x + 95 * std::sin(a), y - 95 * std::cos(a), mark, 14, ink, ALIGN_CENTER);
            }
        }
        beginPath(); arc(x, y, 73, angle(0) - pi / 2, angle(24) - pi / 2, CW);
        strokeWidth(1.5f); strokeColor(scaleInk); stroke();
        beginPath(); arc(x, y, 75, angle(12) - pi / 2, angle(24) - pi / 2, CW);
        strokeWidth(4); strokeColor(hot); stroke();
        const float db = values_[GainReductionDb];
        char value[24];
        std::snprintf(value, sizeof(value), "%.1f dB", db);
        const float a = angle(std::min(db, 24.f)), tipX = x + 86 * std::sin(a), tipY = y - 86 * std::cos(a);
        line(x + 2, y, tipX + 3, tipY + 2, 3, black.withAlpha(.23f));
        line(x, y, tipX, tipY, 2.3f, hot);
        disc(x, y, 8, Ink(81, 67, 51), black);
        disc(x, y, 4, ivory, Ink(141, 99, 58));
        panel(41, 220, 238, 29, 3, Ink(53, 43, 32), Ink(29, 26, 23));
        label(52, 235, "GAIN REDUCTION", 13, ivory, ALIGN_LEFT, 1);
        label(267, 235, value, 16, amber, ALIGN_RIGHT);
    }

    void drawLevel(float y, const char* channel, float peak, bool clipped) {
        const float db = 20 * std::log10(std::max(peak, 1.e-6f));
        label(341, y, channel, 13, ivory);
        for (int i = 0; i < 24; ++i) {
            const Ink color = i >= 22 ? red : i >= 18 ? amber : mint;
            box(378 + i * 4.7f, y - 7, 3.5f, 14, 1, color.withAlpha(db > -48 + i * 2 ? 1.f : .14f));
        }
        char value[16];
        std::snprintf(value, sizeof(value), "%.1f", db);
        label(540, y, clipped ? "CLIP" : peak > .000001f ? value : "-inf", 13, clipped ? red : ivory, ALIGN_RIGHT);
    }

    void drawEQ() {
        label(842, 120, "EQ RESPONSE", 13, silver, ALIGN_LEFT, 1.4f);
        label(1027, 120, "dB", 13, silver, ALIGN_RIGHT);
        const float rate = getSampleRate();
        if (!std::isfinite(rate) || rate < 8000) {
            label(937, 182, "Unavailable", 15, silver, ALIGN_CENTER);
            return;
        }
        constexpr float x = 849, w = 143, center = 182;
        for (int i = -1; i <= 1; ++i) {
            const float y = center + i * 42;
            line(x, y, x + w, y, 1, silver.withAlpha(i == 0 ? .4f : .17f));
            label(1027, y, i == 0 ? "0" : i < 0 ? "+12" : "-12", 12, silver, ALIGN_RIGHT);
        }
        constexpr float marks[] = {20, 100, 1000, 20000};
        constexpr const char* names[] = {"20", "100", "1k", "20k"};
        for (unsigned i = 0; i < std::size(marks); ++i) {
            const float xx = x + w * std::log10(marks[i] / 20) / 3;
            line(xx, 140, xx, 224, 1, silver.withAlpha(.17f));
            label(xx, 239, names[i], 12, silver, ALIGN_CENTER);
        }
        label(1027, 239, "Hz", 12, silver, ALIGN_RIGHT);
        auto eq = values_;
        applyMusicalControls(eq);
        const float low = std::pow(10.f, eq[LowTone] / 20) - 1, high = std::pow(10.f, eq[HighTone] / 20) - 1;
        const float hp = filterCoefficient(eq[HighPassFrequency], rate), lp = filterCoefficient(eq[LowPassFrequency], rate);
        const float bass = filterCoefficient(200, rate), treble = filterCoefficient(4000, rate);
        beginPath();
        for (unsigned i = 0; i <= 128; ++i) {
            const float t = i / 128.f, hz = 20 * std::pow(1000.f, t);
            if (hz > rate * .5f) break;
            // Evaluate the same one-pole filters and parallel shelves as the audio path.
            const auto z = std::polar(1.f, -2 * pi * hz / rate);
            const auto pole = [z](float c) { return c / (1.f - (1.f - c) * z); };
            std::complex<float> response(1);
            if (on(HighPassEnabled)) response *= 1.f - pole(hp);
            if (on(LowPassEnabled)) response *= pole(lp);
            if (on(ToneEnabled)) response *= 1.f + low * pole(bass) + high * (1.f - pole(treble));
            const float db = 20 * std::log10(std::max(.001f, std::abs(response)));
            const float yy = center - 3.5f * std::clamp(db, -12.f, 12.f);
            if (i == 0) moveTo(x, yy); else lineTo(x + w * t, yy);
        }
        strokeColor(mint); strokeWidth(2.2f); stroke();
    }

    void drawRack() {
        panel(0, 268, width, 57, 0, Ink(34, 38, 41), black);
        for (unsigned i = 0; i < std::size(pages); ++i)
            key(34 + 145 * i, 276, 142, 40, pages[i].name, Action::Tab, i, i == page_);
        panel(0, 325, width, 230, 0, Ink(64, 71, 76), Ink(38, 43, 47));
        line(0, 326, width, 326, 1, silver.withAlpha(.45f));
        const auto& modules = pages[page_].modules;
        unsigned count = 0;
        for (const auto& module : modules)
            count += module.count();
        const float step = 1014.f / count;
        float x = 33;
        unsigned index = 0;
        for (const auto& module : modules) {
            if (!module.name) break;
            const float w = step * module.count();
            const bool powered = module.power == ParameterCount || on(module.power);
            if (index != 0) {
                line(x, 337, x, 542, 2, black.withAlpha(.6f));
                line(x + 1, 337, x + 1, 542, 1, silver.withAlpha(.24f));
            }
            label(x + 12, 351, module.name, 17, ivory);
            if (module.power != ParameterCount)
                key(x + w - 134, 337, 56, 28, powered ? "ON" : "OFF", Action::Switch, module.power, powered);
            if (page_ == 0)
                drawIntensity();
            if (sources[source()].family == Voices && (page_ == 0 || module.power == DeEsserEnabled)) {
                constexpr const char* voices[] = {"VARIANT: NEUTRAL", "VARIANT: MALE", "VARIANT: FEMALE"};
                key(x + w - 335, 337, 190, 28, voices[std::lround(values_[VoiceVariant])], Action::Variant, 0);
            }
            key(x + w - 72, 337, 61, 28, "RESET", Action::Reset, index);
            line(x + 12, 375, x + w - 12, 375, 1, silver.withAlpha(.25f));
            for (const auto& dial : module.dials) {
                if (!dial.label) break;
                drawDial(x + step / 2, dial, powered);
                x += step;
            }
            ++index;
        }
    }

    void drawIntensity() {
        constexpr float y = 351, mid = sliderLeft + sliderLength / 2;
        const float value = values_[Intensity];
        const float x = sliderLeft + normalized(Intensity, value) * sliderLength;
        const Ink accent = value < 0 ? mint : amber;
        const bool active = drag_ == Intensity || hovered(Action::Slider, Intensity);
        region(Action::Slider, Intensity, sliderLeft - 10, y - 18, sliderLength + 20, 36);
        label(sliderLeft - 17, y, "INTIMATE", 13, value < 0 ? mint : silver, ALIGN_RIGHT, 1);
        label(sliderLeft + sliderLength + 17, y, "HARSH", 13, value > 0 ? amber : silver, ALIGN_LEFT, 1);
        for (int i = 0; i <= 10; ++i) {
            const float tick = sliderLeft + i * sliderLength / 10;
            const float h = i % 5 == 0 ? 11 : 7;
            line(tick, y - h, tick, y + h, 1, i == 5 ? ivory : silver.withAlpha(.48f));
        }
        box(sliderLeft - 3, y - 4, sliderLength + 6, 8, 4, black);
        if (value != 0)
            line(mid, y, x, y, 3, accent);
        box(x - 9, y - 14, 18, 28, 4, active ? ivory : black);
        panel(x - 7, y - 12, 14, 24, 2, Ink(124, 132, 135), Ink(31, 34, 37));
        line(x, y - 8, x, y + 8, 3, value == 0 ? ivory : accent);
        char readout[20];
        std::snprintf(readout, sizeof(readout), "%+.1f%%", value);
        box(622, y - 13, 78, 26, 4, black.withAlpha(.7f));
        label(661, y, value == 0 ? "Neutral" : readout, 14, value == 0 ? ivory : accent, ALIGN_CENTER);
    }

    void drawKnob(float x, float y, float amount, Ink accent) {
        constexpr float start = .75f * pi, travel = 1.5f * pi;
        const float angle = start + travel * amount;
        for (int i = 0; i <= 30; ++i) {
            const float a = start + travel * i / 30, c = std::cos(a), s = std::sin(a);
            const float r = i % 5 == 0 ? 55 : 52;
            line(x + 48 * c, y + 48 * s, x + r * c, y + r * s, i % 5 == 0 ? 2 : 1, silver);
        }
        beginPath(); arc(x, y, 44, start, start + travel, CW);
        strokeWidth(4); strokeColor(black); stroke();
        if (angle > start) {
            beginPath(); arc(x, y, 44, start, angle, CW);
            strokeWidth(3); strokeColor(accent); stroke();
        }
        beginPath(); circle(x, y + 5, 49);
        fillPaint(radialGradient(x, y + 6, 32, 49, black.withAlpha(.9f), black.withAlpha(0))); fill();
        disc(x, y, 39, Ink(12, 14, 15), Ink(21, 22, 24));
        for (int i = 0; i < 48; ++i) {
            const float a = i * pi / 24, c = std::cos(a), s = std::sin(a);
            line(x + 34 * c, y + 34 * s, x + 38 * c, y + 38 * s, 2, Ink(62, 66, 68));
        }
        disc(x, y, 34, Ink(227, 228, 219), Ink(78, 82, 82));
        disc(x, y, 32, Ink(109, 116, 119), Ink(215, 218, 207));
        disc(x, y, 30, Ink(71, 78, 82), Ink(26, 29, 32));
        beginPath(); circle(x, y, 27);
        fillPaint(radialGradient(x - 17, y - 24, 1, 54, Ink(89, 95, 99), Ink(31, 35, 38))); fill();
        const float c = std::cos(angle), s = std::sin(angle);
        line(x + 12 * c, y + 12 * s, x + 33 * c, y + 33 * s, 6, black);
        line(x + 12 * c, y + 12 * s, x + 33 * c, y + 33 * s, 3.5f, ivory);
    }

    void drawDial(float x, const Dial& dial, bool powered) {
        const auto id = dial.id;
        const float v = values_[id];
        const bool editing = id == drag_ || hovered(Action::Dial, id);
        const Ink accent = editing ? mint : powered ? amber : silver;
        region(Action::Dial, id, x - 67, 380, 134, 165);
        label(x, 395, dial.label, 15, editing ? mint : ivory, ALIGN_CENTER, 1.4f);
        drawKnob(x, 462, normalized(id, v), accent);
        char value[32];
        if (id >= Punch && id <= Tone)
            std::snprintf(value, sizeof(value), "%.1f %%", v * 100);
        else if (id == CompressorRatio)
            std::snprintf(value, sizeof(value), "%.2f : 1", v);
        else if (id == ReverbTime)
            std::snprintf(value, sizeof(value), "%.2f s", v);
        else if ((id == HighPassFrequency || id == LowPassFrequency || id == DeEsserFrequency) && v >= 1000)
            std::snprintf(value, sizeof(value), "%.2f kHz", v / 1000);
        else
            std::snprintf(value, sizeof(value), "%.1f %s", v, parameters[id].unit);
        box(x - 59, 513, 118, 29, 4, black.withAlpha(.72f));
        label(x, 527, value, 17, accent, ALIGN_CENTER);
    }

    void drawFooter() {
        panel(0, 555, width, 105, 0, Ink(28, 33, 36), Ink(17, 20, 22));
        line(0, 555, width, 555, 2, black);
        key(34, 570, 138, 39, on(ComparisonEnabled) ? "DRY" : "COMPARE", Action::Switch, ComparisonEnabled, on(ComparisonEnabled));
        const bool matched = on(ComparisonAvailable);
        lamp(191, 590, mint, matched);
        label(205, 590, matched ? "Match ready" : "No match", 15, matched ? mint : silver);
        line(330, 567, 330, 612, 1, silver.withAlpha(.25f));
        key(352, 570, 138, 39, "ADAPTIVE", Action::Switch, AdaptiveEnabled, on(AdaptiveEnabled));
        constexpr const char* states[] = {"Off", "Learning", "Insufficient input", "Settled", "Relearning", "Paused"};
        char state[72];
        std::snprintf(state, sizeof(state), "%s   /   Trim %+.1f dB", states[std::lround(values_[AdaptiveStatus])], values_[AdaptiveGainDb]);
        label(510, 590, state, 16, on(AdaptiveEnabled) ? amber : silver);
        key(772, 570, 120, 39, "RELEARN", Action::Switch, RelearnTrigger);
        key(900, 570, 145, 39, "RESET LOCKS", Action::Switch, ResetTrigger);
        line(34, 620, 1046, 620, 1, silver.withAlpha(.18f));
        const char* hint = pages[page_].hint;
        if (on(AdaptiveEnabled))
            hint = "Adaptive preview: 400 ms input RMS toward -18 dBFS. Trim limited to -6 / +3 dB at 0.5 dB/s.";
        if (hovered(Action::Switch, ResetTrigger))
            hint = "Clear manual locks without changing the selected preset or its controls.";
        if (hovered(Action::Switch, RelearnTrigger))
            hint = "With Adaptive on, relearn from this section and clear manual locks. Current settings are the starting point.";
        if (hovered(Action::Switch, ComparisonEnabled))
            hint = "Compare the dry input with the processed signal. Adjust dry trim on the Master page.";
        if (drag_ != ParameterCount || hover_.action == Action::Dial)
            hint = "Drag vertically or scroll to adjust. Hold Shift for fine control.";
        if (drag_ == Intensity || hover_.action == Action::Slider)
            hint = "Drag left for warmth and less space, right for bite and drive. Click the center for neutral. Shift for fine control.";
        if (drag_ == InputTrim || hovered(Action::Dial, InputTrim))
            hint = "Set input before effects. Aim for -18 dBFS RMS in the green zone. IN shows the original peak before trim.";
        if (hover_.action == Action::SetLevel)
            hint = "Set trim once from the last 400 ms, aiming for -18 dBFS RMS with 3 dB of peak headroom. Play a loud section first.";
        if (hover_.action == Action::Unity)
            hint = "Return input trim to 0 dB without changing the preset.";
        if (on(InvalidInput))
            hint = "Processing fault: check the input signal and sample rate.";
        label(35, 639, hint, 14, on(InvalidInput) ? red : silver);
    }

    void menuItem(unsigned id, float x, float y, float w, const char* name, bool selected) {
        box(x, y, w, 35, 3, hovered(Action::Select, id) ? Ink(69, 79, 85)
            : selected ? Ink(79, 62, 39) : Ink(38, 44, 48));
        label(x + 10, y + 18, name, menu_ == Action::Source ? 15 : 17, selected ? amber : ivory);
        region(Action::Select, id, x, y, w, 35);
    }

    void drawMenu() {
        box(0, 74, width, height - 74, 0, black.withAlpha(.65f));
        if (menu_ == Action::Style) {
            box(719, 74, 325, 8 + 36 * StyleCount, 6, black);
            for (unsigned i = 0; i < StyleCount; ++i) {
                const float y = 78 + 36 * i;
                menuItem(i, 723, y, 317, styles::banks[source()][i].name, i == style());
                char slot[8];
                std::snprintf(slot, sizeof(slot), "%02u", i + 1);
                label(1025, y + 18, slot, 13, i == style() ? amber : silver, ALIGN_RIGHT);
            }
            return;
        }
        constexpr const char* groups[] = {"VOCALS", "KEYS & SYNTHS", "DRUMS", "GUITARS & BASS", "MIX & ENSEMBLE"};
        static_assert(std::size(groups) == FamilyCount);
        constexpr float column = (width - 40) / FamilyCount;
        box(14, 74, width - 28, 441, 7, black);
        for (unsigned i = 0; i < FamilyCount; ++i) {
            const float x = 20 + column * i;
            label(x + 13, 100, groups[i], 14, mint, ALIGN_LEFT, 1.4f);
            line(x + 4, 118, x + column - 4, 118, 1, silver.withAlpha(.28f));
        }
        unsigned rows[FamilyCount]{};
        for (unsigned i = 0; i < SourceCount; ++i) {
            const auto family = sources[i].family;
            menuItem(i, 23 + column * family, 126 + 38 * rows[family]++, column - 6,
                     sources[i].name, i == source());
        }
    }

    void drawDialog() {
        box(0, 0, width, height, 0, black.withAlpha(.75f));
        box(238, 222, 604, 216, 9, black);
        panel(240, 224, 600, 212, 8, Ink(57, 64, 69), Ink(31, 36, 40));
        const bool side = dialog_ == Dialog::Sidechain, reset = dialog_ == Dialog::Reset;
        char title[120];
        if (side)
            std::snprintf(title, sizeof(title), "Enable external sidechain?");
        else if (reset)
            std::snprintf(title, sizeof(title), "Reset %s?", pages[page_].modules[resetIndex_].name);
        else
            std::snprintf(title, sizeof(title), "Load %s / %s?", sources[pendingSource_].name,
                          styles::banks[pendingSource_][pendingStyle_].name);
        label(268, 262, title, 21, amber);
        if (side) {
            label(268, 304, "In REAPER, send the trigger track (e.g. kick) from 1/2 to 3/4", 16, ivory);
            label(268, 330, "on this track. Check the plugin pins and enable compression.", 16, ivory);
            label(268, 356, "Only the detector changes. Routing stays in REAPER.", 15, silver);
        } else {
            label(268, 311, reset ? "Restore this module's controls to the selected preset?"
                                  : "This replaces your edits and clears adaptive locks.", 17, ivory);
            label(268, 341, "Cancel to keep your current settings.", 15, silver);
        }
        key(520, 378, 136, 38, "CANCEL", Action::Cancel, 0);
        key(668, 378, 144, 38, side ? "ENABLE" : reset ? "RESET" : "LOAD", Action::Confirm, 0, true);
    }
};

UI* createUI() { return new SoundFoundryUI(); }

END_NAMESPACE_DISTRHO
