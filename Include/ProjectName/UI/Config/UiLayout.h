#pragma once
#include "Types/Rect.h"

namespace Messerli::UI::Config {
/// <summary>
/// Represents the layout configuration for the user interface.
/// </summary>
struct UiLayout {
    Rect inputBox;
    Rect menuRect;
    Rect historyRect;
    Rect treeRect;
    Rect solutionRect;
    UiLayout();
};

} // namespace Messerli::UI::Config
