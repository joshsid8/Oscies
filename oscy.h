#ifndef CPP_SYNTH_OCSY_H
#define CPP_SYNTH_OCSY_H
#pragma once
#include <array>
#include <atomic>

#include "raylib.h"

class oscy {
public:
    float nextSample(float frequency);
    enum waveform {Sine, Square, Saw };
    std::atomic<waveform> wavefom = Sine;
    float volume = 0.2f;
    //std::array<float, 2048> buffa;
    //AudioStream streem;
private:
    float phase = 0;
};


#endif //CPP_SYNTH_OCSY_H
