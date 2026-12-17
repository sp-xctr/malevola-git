#pragma once
#include "raylib.h"
#include <functional>
#include <string>

class Button {
public:
    Button(std::string& t, const Rectangle& pos, const std::function<void()>& f, int fontsize) : text(t), pos(pos), f(f), fontsize(fontsize) {}

    std::string text = "default";
    Rectangle pos = {(float)GetScreenWidth() / 2.0f, (float)GetScreenHeight() / 2.0f, 123, 123};
    std::function<void()> f = nullptr;
    int fontsize = 10;

    void Draw();
    void Update();
};