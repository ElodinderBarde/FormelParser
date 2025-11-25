#include "Render/MenuRenderer.h"

#include "UI/Render/RenderUtils.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <windows.h>

namespace Messerli::UI::RenderUtils {
void MenuRenderer::BuildMenuText(Types::UiFrameState& frame,
    const std::vector<std::wstring>& items)
{
    std::wstringstream ss;

    for (size_t i = 0; i < items.size(); ++i) {
        ss << (frame.menuSelection == static_cast<size_t>(i) ? "> " : "  ");
        ss << items[i] << "\n";
    }

    frame.menuText = ss.str();
}

void MenuRenderer::DrawMenuList(const Rect& rect,
    const std::vector<std::wstring>& items,
    int selectedIndex,
    const Settings& settings)
{
    int y = rect.y + 1;

    for (auto i = 0; i < items.size(); ++i) {
        COORD pos;
        pos.X = rect.x + 2;
        pos.Y = y++;

        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

        if (i == selectedIndex) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14); // gelb
        } else {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7); // weiss
        }

        std::wcout << items[i];
    }

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}

} // namespace Messerli::UI::RenderUtils
