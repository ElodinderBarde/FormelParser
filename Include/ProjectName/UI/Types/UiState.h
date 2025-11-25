#pragma once

namespace Messerli::UI::Types {
/// <summary>
/// Represents the different pages in the menu.
/// </summary>
enum class MenuPage {
    Welcome,
    Calculator,
    Settings,
    Exit
};
/// <summary>
/// Represents the input modes for the user interface.
/// Used to differentiate between menu navigation and formula entry.
/// </summary>
enum class InputMode {
    MenuSelect,
    EnterFormula
};

/// <summary>
/// Represents the state of the user interface.
/// uses current page, selected index, running status, and input mode.
/// </summary>
struct UiState {
    MenuPage currentPage = MenuPage::Welcome;
    int selectedIndex = 0;
    bool running = true;
    InputMode inputMode = InputMode::MenuSelect;
    void SwitchInputMode();
};
} // namespace Messerli::UI::Types
