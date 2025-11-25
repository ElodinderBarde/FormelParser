#include "Types/Menu.h"
#include "Render/MenuRenderer.h"
#include "UI/Manager/InputHandler.h"
#include "Render/RenderUtils.h"

namespace Messerli::UI::Types {

void Menu::MenuMain()
{
    static const std::vector<std::wstring> MENU_ITEMS = {
        L"Rechner",
        L"Settings",
        L"Exit"};

    UiFrameState frame{};
    DirtyFlags dirty{};
    RenderUtils::HideCursor();

    state.running = true;
    state.currentPage = MenuPage::Welcome;

    frame.menuSelection = 0;
    RenderUtils::MenuRenderer::BuildMenuText(frame, MENU_ITEMS);

    dirty.header = dirty.menu = dirty.history = dirty.solution = dirty.tree = true;

    while (state.running) {
        switch (state.currentPage) {
            case MenuPage::Welcome:
                menuManager.HandleMenuPage(state, frame, dirty);
                break;

            case MenuPage::Calculator:
                menuManager.HandleCalculatorPage(state, frame, dirty);
                break;

            case MenuPage::Settings:
                menuManager.HandleSettingsPage(state, frame, dirty);
                break;
            case MenuPage::Exit: break;
            default:;
        }

        renderer.Render(frame, dirty);
        dirty = {};
        Sleep(25);
    }
}

} // namespace Messerli::UI::Types
