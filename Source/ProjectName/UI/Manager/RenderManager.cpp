#include "UI/Manager/RenderManager.h"
#include "UI/Render/RenderUtils.h"
#include "UI/Types/UiFrameState.h"
#include <iostream>

namespace Messerli::UI {

RenderManager::RenderManager(const Config::UiConfig& cfg) :
    config(cfg)
{
    // Windows-Konsole UTF8
    RenderUtils::EnableUtf8();
}

void RenderManager::Render(const Types::UiFrameState& frame,
    const Types::DirtyFlags& dirty) const
{
    using namespace RenderUtils;

    if (dirty.header) {
        RenderUtils::SetColor(2, 0);
        DrawBorder(config.layout.inputBox, frame.settings);
        DrawTextParser(config.layout.inputBox, frame.headerText);
    }

    if (dirty.menu) {
        RenderUtils::SetColor(2, 0);

        DrawBorder(config.layout.menuRect, frame.settings);
        DrawTextParser(config.layout.menuRect, frame.menuText);
    }

    if (dirty.history) {
        RenderUtils::SetColor(2, 0);

        DrawBorder(config.layout.historyRect, frame.settings);
        DrawTextParser(config.layout.historyRect, frame.historyText);
    }

    if (dirty.solution) {
        RenderUtils::SetColor(2, 0);

        DrawBorder(config.layout.solutionRect, frame.settings);
        DrawTextParser(config.layout.solutionRect, frame.solutionText);
    }
    if (dirty.tree) {
        RenderUtils::SetColor(4, 0);

        DrawBorder(config.layout.treeRect, frame.settings);
        DrawTextParser(config.layout.treeRect, frame.treeText);
    }
}


void RenderManager::RenderInputBox(const Types::UiFrameState& frame) const
{
    const auto& rect = config.layout.inputBox;
    RenderUtils::DrawBorder(rect, config.settings);
    RenderUtils::DrawTextParser(rect, frame.inputText);
}

void RenderManager::RenderMenuBox(const Types::UiFrameState& frame) const
{
    const auto& rect = config.layout.menuRect;
    RenderUtils::DrawBorder(rect, config.settings);

    int y = rect.y + 1;
    for (size_t i = 0; i < frame.menuItems.size(); ++i) {
        std::wstring prefix = (frame.menuSelection == i) ? L"> " : L"  ";
        RenderUtils::DrawTextParser({rect.x + 1, y++, rect.width, 1}, prefix + frame.menuItems[i]);
    }
}

void RenderManager::RenderHistoryBox(const Types::UiFrameState& frame) const
{
    const auto& rect = config.layout.historyRect;
    RenderUtils::DrawBorder(rect, config.settings);

    int y = rect.y + 1;
    for (const auto& line : frame.historyLines) {
        RenderUtils::DrawTextParser({rect.x + 1, y++, rect.width, 1}, line);
        if (y >= rect.y + rect.height - 1)
            break;
    }
}

void RenderManager::RenderTreeBox(const Types::UiFrameState& frame) const
{
    const auto& rect = config.layout.treeRect;
    RenderUtils::DrawBorder(rect, config.settings);

    int y = rect.y + 1;
    for (const auto& line : frame.treeLines) {
        RenderUtils::DrawTextParser({rect.x + 1, y++, rect.width, 1}, line);
        if (y >= rect.y + rect.height - 1)
            break;
    }
}
void RenderManager::RenderSolutionBox(const Types::UiFrameState& frame) const
{
    const auto& rect = config.layout.solutionRect;
    RenderUtils::DrawBorder(rect, config.settings);

    int y = rect.y + 1;
    for (const auto& line : frame.solutionLines) {
        RenderUtils::DrawTextParser({rect.x + 1, y++, rect.width, 1}, line);
        if (y >= rect.y + rect.height - 1)
            break;
    }
}
} // namespace Messerli::UI
