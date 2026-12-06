#include "oscy.h"
#include <cmath>

float oscy::nextSample(const float freq) {
    float sample = std::sin(phase);
    switch (wavefom) {
        case Square:
            sample = phase < PI ? 1.0f : -1.0f;
            break;
        case Saw:
            sample = (phase / PI) - 1.0f;
            break;
        case Sine:
            // nothing, for sine(phase) is LITERALLY THE SINE WAVEFOOORRRMMM D:<)
            // but we could add a bit of extra volume to reduce the contrast between waveforms
            sample *= 2;
        default:
            break;
    }

    const float phaseIncrement = (2.0f * PI * freq) / 44100.0f;
    phase += phaseIncrement;
    if (phase >= 2.0f * PI) phase -= 2.0f * PI;
    return sample * volume;
}
