#pragma once
#include <string>

namespace Messerli::UI {
/// <summary>
/// Represents the settings for the user interface.
/// Isn't extended yet.
/// </summary>
struct Settings {
    bool borders = true;
    std::wstring textColor = L"white";
    std::wstring borderColor = L"white";
};
} // namespace Messerli::UI
