//
// Created by josh on 06/12/2026.
//

#include "voyss.h"

void voyss::noteOn(int key, float freq) {
    currentKey = key;
    this->freq = freq;
    envStaet = Attack;
    envLevel = 0.0f;
}

void voyss::noteOff() {
    envStaet = Release;
}

float voyss::nextSample() {
    if (envStaet == Idle) return 0.0f;

    const float attackStep = 1.0f / (0.01f * 44100.0f); // 10ms fade-in
    const float decayStep  = 1.0f / (0.1f  * 44100.0f); // 100ms decay
    const float sustainLevel = 0.7f;
    const float releaseStep  = 1.0f / (0.01f * 44100.0f); // 10ms fade-out

    switch (envStaet) {
        case Attack:
            envLevel += attackStep;
            if (envLevel >= 1.0f) {
                envLevel = 1.0f;
                envStaet = Decay;
            }
            break;
        case Decay:
            envLevel -= decayStep;
            if (envLevel <= sustainLevel) {
                envLevel = sustainLevel;
                envStaet = Sustain;
            }
            break;
        case Sustain:
            envLevel = sustainLevel;
            break;
        case Release:
            envLevel -= releaseStep;
            if (envLevel <= 0.0f) {
                envLevel = 0.0f;
                envStaet = Idle;
                currentKey = -1;
            }
            break;
        case Idle:
        default: return 0.0f;
    }
    return osc.nextSample(freq) * envLevel;
}