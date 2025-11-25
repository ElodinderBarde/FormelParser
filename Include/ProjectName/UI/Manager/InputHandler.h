#pragma once

#include <windows.h>
#include <xstring>
#include "RenderManager.h"

namespace Messerli::UI {
/// <summary>
/// Represents the different keys that can be used in the user interface.
/// </summary>
enum class Key {
    None,
    Up,
    Down,
    Left,
    Right,
    Enter,
    Escape
};

/// <summary>
/// Handles user input and provides methods to read and normalize it.
/// </summary>
class InputHandler {
  public:
    static Key ReadKey();
    static Key ReadNavigationKey();
    static std::wstring ReadLineBlocking();

    static std::wstring NormalizeOperators(const std::wstring& input);
};
} // namespace Messerli::UI