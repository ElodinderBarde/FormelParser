#pragma once

namespace Messerli::UI {
/// <summary>
/// Represents a rectangular area in the user interface.
/// Used for defining positions and sizes of UI elements.
/// </summary>
struct Rect {
    int x;
    int y;
    int width;
    int height;

    Rect() :
        x(0), y(0), width(0), height(0) {}
    Rect(int x, int y, int w, int h) :
        x(x), y(y), width(w), height(h) {}
};
} // namespace Messerli::UI
