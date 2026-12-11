#ifndef CPP_SYNTH_UI_H
#define CPP_SYNTH_UI_H
#pragma once
#include "raylib.h"

class ui {
public:
    static bool DrawButton(Rectangle bounds, const char *label, bool isActive, Color color);
    static void DrawGrid(int width, int height, int step = 10, int majorStep = 50);
};


#endif //CPP_SYNTH_UI_H
