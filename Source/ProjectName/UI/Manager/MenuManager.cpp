#include "UI/Manager/MenuManager.h"

#include <codecvt>

#include "Render/RenderUtils.h"
#include "UI/Manager/InputHandler.h"

#include "AST/Visualizer.h"
#include "Parser/Tokenizer.h"

#include <iostream>
#include <sstream>

#include "Manager/CalculatorAPI.h"

namespace Messerli::UI::Manager {

static const std::vector<std::wstring> MENU_ITEMS = {
    L"Rechner",
    L"Settings",
    L"Exit"};

Manager::MenuManager::MenuManager(const Config::UiConfig& cfg) :
    uiConfig(cfg)
{
}

void Manager::MenuManager::BuildMenuText(Types::UiFrameState& frame)
{
    std::wstringstream ss;

    for (size_t i = 0; i < MENU_ITEMS.size(); ++i) {
        ss << (frame.menuSelection == i ? L"> " : L"  ");
        ss << MENU_ITEMS[i] << L"\n";
    }

    frame.menuText = ss.str();
}

std::wstring MenuManager::ReadFormulaInput()
{
    std::wstring input;
    std::getline(std::wcin, input);
    RenderUtils::HideCursor();
    return input;
}

void MenuManager::HandleMenuPage(Types::UiState& state,
    Types::UiFrameState& frame,
    Types::DirtyFlags& dirty)
{
    Key key = InputHandler::ReadKey();

    if (key == Key::Up && frame.menuSelection > 0) {
        --frame.menuSelection;
        BuildMenuText(frame);
        dirty.menu = true;
    } else if (key == Key::Down && frame.menuSelection < MENU_ITEMS.size() - 1) {
        ++frame.menuSelection;
        BuildMenuText(frame);
        dirty.menu = true;
    }

    if (key == Key::Enter) {
        switch (frame.menuSelection) {
            case 0:
                state.currentPage = Types::MenuPage::Calculator;
                dirty.header = true;
                return;
            case 1:
                state.currentPage = Types::MenuPage::Settings;
                dirty.header = true;
                return;
            case 2: state.running = false; return;
            default:;
        }
    }
}

void MenuManager::HandleCalculatorPage(
    Types::UiState& state,
    Types::UiFrameState& frame,
    Types::DirtyFlags& dirty) const
{
    Key key = InputHandler::ReadKey();

    if (state.inputMode == Types::InputMode::MenuSelect) {
        state.inputMode = Types::InputMode::EnterFormula;
        frame.headerText = L"Bitte Formel eingeben:";
        dirty.header = true;

        if (key == Key::Escape) {
            state.currentPage = Types::MenuPage::Welcome;
            dirty.menu = true;
            return;
        }

        return;
    }

    if (state.inputMode == Types::InputMode::EnterFormula) {
        std::wstring formula = InputHandler::ReadLineBlocking();
        frame.inputText = formula;
        state.inputMode = Types::InputMode::MenuSelect;

        auto calc = Tools::Manager::CalculatorAPI::ProcessInput(formula);

        if (!calc.ok) {
            frame.historyText = L"Fehler: " + calc.errorMessage;
            frame.solutionText = L"Result: n/a";
            dirty.history = true;
            dirty.solution = true;
            return;
        }

        // Erfolgspfad
        const auto& result = calc.result;

        std::wstringstream ss;
        for (auto& h : result.GetHistory().GetEntries()) {
            ss << h << L"\n";
        }
        frame.historyText = ss.str();
        dirty.history = true;

        double value = result.GetValue();
        if (value > 2.0e18) {
            frame.solutionText =
                L"Result: " + Tools::AST::Result::FormatScientific(value);
        } else {
            frame.solutionText = L"Result: " + std::to_wstring(value);
        }
        dirty.solution = true;

        if (calc.root) {
            auto treeWidth = uiConfig.layout.treeRect.width;
            auto rawTree = Tools::AST::Visualizer::ToAsciiTree(calc.root);
            frame.treeText = RenderUtils::WrapText(rawTree, treeWidth - 2);
            dirty.tree = true;

            delete calc.root;        }

        if (key == Key::Escape) {
            state.currentPage = Types::MenuPage::Welcome;
            dirty.menu = true;
            return;
        }

        return;
    }
}
void MenuManager::HandleSettingsPage(
    Types::UiState& state,
    Types::UiFrameState& frame,
    Types::DirtyFlags& dirty)
{
    frame.headerText = L"Settings";
    frame.menuText = L"Hier kommen Einstellungen hin.\nDrücke ESC.";
    dirty.header = true;
    dirty.menu = true;

    if (InputHandler::ReadKey() == Key::Escape) {
        state.currentPage = Types::MenuPage::Welcome;
        dirty.menu = true;
    }
}

} // namespace Messerli::UI::Manager
