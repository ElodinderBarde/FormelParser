#pragma once
#include <vector>
#include <string>
#include "Types/Rect.h"
#include "Types/Settings.h"
#include "Types/UiFrameState.h"

namespace Messerli::UI::RenderUtils {
/// <summary>
/// Utility class for rendering menu in the user interface.
/// </summary>
class MenuRenderer {
  public:
    static void BuildMenuText(
        Messerli::UI::Types::UiFrameState& frame,
        const std::vector<std::wstring>& items);

    static void DrawMenuList(const Rect& rect,
        const std::vector<std::wstring>& items,
        int selectedIndex,
        const Settings& settings);
};
} // namespace Messerli::UI::RenderUtils
