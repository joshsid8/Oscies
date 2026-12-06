#include <array>
#include <iostream>
#include <atomic>
#include "oscy.h"
#include "raylib.h"

oscy oscie;
std::atomic isPlaying = false;

constexpr std::array windowSize = { 800, 600 };

AudioStream streem;
std::array<float, 512> buffa;
float phase = 0;

// Keynotes
struct KeyNote {
    int key;
    float freq;
};

constexpr std::array<KeyNote, 13> keyboard = {{
    {KEY_A, 261.63f}, // C4
    {KEY_W, 277.18f}, // C#4
    {KEY_S, 293.66f}, // D4
    {KEY_E, 311.13f}, // D#4
    {KEY_D, 329.63f}, // E4
    {KEY_F, 349.23f}, // F4
    {KEY_T, 369.99f}, // F#4
    {KEY_G, 392.00f}, // G4
    {KEY_Y, 415.30f}, // G#4
    {KEY_H, 440.00f}, // A4
    {KEY_U, 466.16f}, // A#4
    {KEY_J, 493.88f}, // B4
    {KEY_K, 523.25f}  // C5
}};
std::array Keys = {"C4", "C#4", "D4", "D#4", "E4", "F4", "F#4", "G4", "G#4", "A4", "A#4", "B4", "C5"};
std::atomic activeFreq{0.0f};

void drawScope(const std::array<float, 512>& samples) {
    for (int i = 0; i < samples.size() - 1; ++i) {
        float xStep = 800.0f / (samples.size() - 1);
        int x1 = static_cast<int>(i * xStep);
        int x2 = static_cast<int>((i + 1) * xStep);

        int y1 = 300 - static_cast<int>(samples[i] * 500.0f);
        int y2 = 300 - static_cast<int>(samples[i + 1] * 500.0f);

        DrawLine(x1, y1, x2, y2, RAYWHITE);
    }
}

static void AudioCb(void* bufferData, const unsigned int frames) {
    auto* samples = static_cast<float*>(bufferData);
    for (unsigned int i = 0; i < frames; i++) {
        samples[i] = isPlaying ? oscie.nextSample(activeFreq) : 0.0f;
        if (i < buffa.size()) buffa[i] = samples[i];
    }
}

static void Update() {
    BeginDrawing();
    ClearBackground(DARKGRAY);
    DrawText("Audio Visualiser", 20, 20, 20, RAYWHITE);
    std::string wfText = "";
    switch (oscie.wavefom) {
        case oscy::Sine:
            wfText = "Sine";
            break;
        case oscy::Square:
            wfText = "Square";
            break;
        case oscy::Saw:
            wfText = "Saw";
            break;

    }
    DrawText(("Current Waveform = " + wfText + " (Press 1-3 to swap)").c_str(), 20, 40, 20, RAYWHITE);
    DrawText("Press Buttons A-K on your keyboard to play sum notes", 20, 60, 20, RAYWHITE);
    isPlaying = false;
    activeFreq = 0;

    // Waveform stuffs
    if (IsKeyPressed(KEY_ONE)) oscie.wavefom = oscy::Sine;
    else if (IsKeyPressed(KEY_TWO)) oscie.wavefom = oscy::Square;
    else if (IsKeyPressed(KEY_THREE)) oscie.wavefom = oscy::Saw;

    // Key note stuffs
    bool foundKey = false;
    float nextFreq = 0.0f;
    int activeKey = 0;
    for (const auto& note : keyboard) {
        if (!IsKeyDown(note.key)) {
            activeKey++;
            continue;
        }
        foundKey = true;
        nextFreq = note.freq;
        break;
    }
    isPlaying = foundKey;
    activeFreq = nextFreq;

    if (isPlaying) DrawText(Keys[activeKey], 350, 80, 20, RAYWHITE);
    drawScope(buffa);
    EndDrawing();
}

int main() {
    // initialise window

    InitWindow(windowSize[0], windowSize[1], "WindowTest!");
    SetTargetFPS(60);

    // audio stuffs
    InitAudioDevice();
    SetAudioStreamBufferSizeDefault(512);
    streem = LoadAudioStream(44100, 32, 1);
    SetAudioStreamCallback(streem, AudioCb);
    PlayAudioStream(streem);

    // Unity's Update Function haha!
    while (!WindowShouldClose()) Update();

    // if update is broken, then we clean up audio settings and exit the window
    UnloadAudioStream(streem);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
