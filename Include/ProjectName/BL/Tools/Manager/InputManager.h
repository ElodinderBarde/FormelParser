#pragma once
#include <string>

namespace Messerli::Tools::Manager {

/// <summary>
/// Manages user input for the calculator.
/// Is used for inputs outside the UI context.
/// </summary>
class InputManager {
  public:
    static std::wstring GetInput();
};
} // namespace Messerli::Tools::Manager
