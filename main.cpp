#include <algorithm>
#include <array>
#include <iostream>
#include <atomic>
#include "oscy.h"
#include "raylib.h"
#include "voyss.h"
#include "ui.h"
static std::array<voyss, 8> voysses;
// remove the singular oscillator variable and use the voices class
//oscy oscie;
static std::atomic isPlaying = false;

constexpr std::array windowSize = { 800, 600 };

static AudioStream streem;
static std::array<float, 512> buffa;
static oscy::waveform mainWaveform = oscy::Sine;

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
//std::atomic activeFreq{0.0f};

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
        float mix = 0.0f;
        for (auto & v : voysses) mix += v.nextSample();
        samples[i] = std::clamp(mix * 0.25f, -1.0f, 1.0f);
        if (i < buffa.size()) buffa[i] = samples[i];
    }
}

static std::array<float, 4> test = {400, 300, 10, 10};
static bool showGrid = false;
static void Update() {
    if (IsKeyPressed(KEY_TAB)) showGrid = !showGrid;

    BeginDrawing();
    ClearBackground(DARKGRAY);
    DrawText("Audio Visualiser", 20, 20, 20, RAYWHITE);
    std::string wfText;
    switch (mainWaveform) {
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

    if (IsKeyPressed(KEY_RIGHT)) test[0] += 10; else if (IsKeyPressed(KEY_LEFT)) test[0] -= 10;
    else if (IsKeyPressed(KEY_DOWN)) test[1] += 10; else if (IsKeyPressed(KEY_UP)) test[1] -= 10;
    else if (IsKeyPressed(KEY_KP_6)) test[2] += 10; else if (IsKeyPressed(KEY_KP_4)) test[2] -= 10;
    else if (IsKeyPressed(KEY_KP_2)) test[3] += 10; else if (IsKeyPressed(KEY_KP_8)) test[3] -= 10;

    if (IsKeyPressed(KEY_ENTER)) {
        std::cout << "Coords:" << std::endl;
        for (const float t: test) std::cout << t << ", ";
        std::cout << std::endl;
    }
    ui::DrawButton({test[0], test[1], test[2], test[3]}, "Butun", false, GRAY);
    isPlaying = false;
    //activeFreq = 0;

    // Waveform stuffs
    if (IsKeyPressed(KEY_ONE)) mainWaveform = oscy::Sine;
    else if (IsKeyPressed(KEY_TWO)) mainWaveform = oscy::Square;
    else if (IsKeyPressed(KEY_THREE)) mainWaveform = oscy::Saw;

    for (auto& v: voysses) v.osc.wavefom = mainWaveform;

    for (const auto& note : keyboard) {
        if (IsKeyReleased(note.key)) {
            for (voyss& v : voysses) {
                if (v.currentKey == note.key && v.envStaet != voyss::Release && v.envStaet != voyss::Idle)
                    v.noteOff();
            }
            continue;
        }
        if (IsKeyPressed(note.key)) {
            for (voyss& v : voysses) {
                if (v.envStaet != voyss::Idle) continue;
                v.noteOn(note.key, note.freq);
                break;
            }
        }
    }

    //if (isPlaying) DrawText("", 350, 80, 20, RAYWHITE);
    drawScope(buffa);
    if (showGrid) ui::DrawGrid(windowSize[0], windowSize[1]);
    EndDrawing();
}

int main() {
    // initialise window

    InitWindow(windowSize[0], windowSize[1], "Oscies!");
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
