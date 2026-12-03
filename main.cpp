#include <array>
#include <iostream>
#include <cmath>
using namespace std;
#include "raylib.h"

float phase = 0;
AudioStream streem;
array<float, 512> buffa;

static void Update() {
    BeginDrawing();
    ClearBackground(DARKGRAY);
    DrawText("Audio Visualiser", 20, 20, 20, RAYWHITE);
    if (IsKeyDown(KEY_SPACE)) DrawText("Saund!", 20, 80, 20, RAYWHITE);
    EndDrawing();

    if (IsAudioStreamProcessed(streem)) {
        // 1. Fill your std::array<float, 512> buffer here
        for (int i = 0; i < 512; i++) {
            //streem[i] = buffa[i];
        }
        // 2. Send it to Raylib using UpdateAudioStream(stream, buffer.data(), 512);

    }
}

int main() {
    InitWindow(800, 600, "WindowTest!");
    SetTargetFPS(60);
    InitAudioDevice();
    SetAudioStreamBufferSizeDefault(512);
    streem = LoadAudioStream(44100, 32, 1);
    PlayAudioStream(streem);
    // Unity's Update Function haha!
    while (!WindowShouldClose()) Update();

    UnloadAudioStream(streem);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
