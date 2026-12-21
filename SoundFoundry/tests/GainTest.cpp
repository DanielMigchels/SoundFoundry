#include "Gain.h"

#include <cmath>
#include <limits>

int main() {
    Gain gain;
    gain.setSampleRate(48000);
    if (gain.next() != 1.0f || Gain::process(0.5f, 1.0f) != 0.5f)
        return 1;
    if (Gain::process(std::numeric_limits<float>::infinity(), 1.0f) != 0.0f)
        return 2;
    gain.setTarget(0.0f);
    const float first = gain.next();
    if (!(first > 0.0f && first < 1.0f))
        return 3;
    for (int i = 0; i < 48000; ++i)
        gain.next();
    if (gain.next() > 0.001f)
        return 4;
    gain.setTarget(std::numeric_limits<float>::quiet_NaN());
    if (!std::isfinite(gain.next()))
        return 5;
    return 0;
}
