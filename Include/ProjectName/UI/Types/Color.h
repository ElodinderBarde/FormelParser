#pragma once
#include <cstdint>

namespace Messerli::UI::Types {
/// <summary>
/// Represents an RGB color.
/// </summary>
///
struct Color {
    uint8_t r;
    uint8_t g;
    uint8_t b;

    Color() :
        r(255), g(255), b(255) {}

    Color(uint8_t red, uint8_t green, uint8_t blue) :
        r(red), g(green), b(blue) {}
};

} // namespace Messerli::UI::Types
