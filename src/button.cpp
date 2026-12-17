#include "button.h"

void Button::Draw() {
    DrawText(text.c_str(), pos.x, pos.y, fontsize, WHITE);
}

void Button::Update() {
    Vector2 ms = GetMousePosition();

    if (CheckCollisionPointRec(ms, pos) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        f();
    }
}
