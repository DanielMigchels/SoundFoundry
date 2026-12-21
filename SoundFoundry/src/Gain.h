#pragma once

#include <algorithm>
#include <cmath>

class Gain {
public:
    void setSampleRate(double sampleRate) {
        coefficient_ = sampleRate > 0.0 && std::isfinite(sampleRate)
            ? static_cast<float>(std::exp(-1.0 / (0.01 * sampleRate)))
            : 0.0f;
    }

    void setTarget(float value) {
        if (std::isfinite(value)) {
            target_ = std::clamp(value, 0.0f, 1.0f);
            if (target_ < 0.000001f)
                target_ = 0.0f;
        }
    }

    float next() {
        if (std::fabs(current_ - target_) < 0.000001f)
            current_ = target_;
        else
            current_ = target_ + coefficient_ * (current_ - target_);
        return current_;
    }

    static float process(float sample, float gain) {
        return std::isfinite(sample) ? sample * gain : 0.0f;
    }

private:
    float coefficient_ = 0.0f;
    float current_ = 1.0f;
    float target_ = 1.0f;
};
