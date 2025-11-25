#pragma once
#include <string>
#include <vector>
#include "Types/Settings.h"
#include "Types/DirtyFlags.h"

namespace Messerli::UI::Types {
/// <summary>
/// Represents the state of a UI frame.
/// Uses various strings and vectors to hold the current state of different UI components,
/// <\summary>
///
struct UiFrameState {
    Settings settings;
    std::wstring inputText;

    std::wstring headerText;
    std::wstring menuText;
    std::wstring historyText;
    std::wstring treeText;
    std::wstring solutionText;

    std::vector<std::wstring> history;

    std::vector<std::wstring> menuItems;
    size_t menuSelection = 0;

    std::vector<std::wstring> historyLines;
    std::vector<std::wstring> treeLines;
    std::vector<std::wstring> solutionLines;

    DirtyFlags dirty;
};

} // namespace Messerli::UI::Types
