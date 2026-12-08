//
// Created by josh on 06/12/2026.
//

#ifndef CPP_SYNTH_VOYSS_H
#define CPP_SYNTH_VOYSS_H
#pragma once
#include <string>

#include "oscy.h"
class voyss {
public:
    oscy osc;
    enum envState {Idle, Attack, Decay, Sustain, Release};
    std::atomic<envState> envStaet = Idle;
    float envLevel = 0.0f;
    int currentKey = -1;
    std::atomic<float> freq = 0.0f;
    void noteOn(int key, float freq);
    void noteOff();
    float nextSample();
};


#endif //CPP_SYNTH_VOYSS_H
