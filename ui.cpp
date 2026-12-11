#include "ui.h"

#include <iostream>
#include <ostream>

bool ui::DrawButton(Rectangle bounds, const char *label, bool isActive, const Color color) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);
    Color bg = color;

    if (isActive || hovered)
        bg = ColorBrightness(color, 0.25f);

    DrawRectangle(bounds.x, bounds.y, bounds.width, bounds.height, bg);
    DrawText(label, bounds.x + 10, bounds.y + 10, 20, BLACK);

    return hovered && IsMouseButtonPressed(0);
}

void ui::DrawGrid(const int width, const int height, const int step, const int majorStep) {
    const Color minorCol = ColorAlpha(RAYWHITE, 0.06f);
    const Color majorCol = ColorAlpha(RAYWHITE, 0.18f);
    const Color labelCol = ColorAlpha(RAYWHITE, 0.35f);

    for (int x = 0; x <= width; x += step) {
        const bool isMajor = (x % majorStep == 0);
        DrawLine(x, 0, x, height, isMajor ? majorCol : minorCol);
        if (x > 0 && x % (majorStep * 2) == 0) {
            DrawText(TextFormat("%d", x), x + 3, 4, 10, labelCol);
        }
    }

    for (int y = 0; y <= height; y += step) {
        const bool isMajor = (y % majorStep == 0);
        DrawLine(0, y, width, y, isMajor ? majorCol : minorCol);
        if (y > 0 && y % (majorStep * 2) == 0) {
            DrawText(TextFormat("%d", y), 4, y + 3, 10, labelCol);
        }
    }
}
