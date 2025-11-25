#pragma once
#include <string>

#include "UI/Types/Rect.h"
#include "UI/Types/Settings.h"

namespace Messerli::UI::RenderUtils {

void HideCursor();
void ShowCursor();
void EnableUtf8();

void DrawBorder(const Messerli::UI::Rect& rect,
    const Messerli::UI::Settings& settings);
void SetColor(int fg, int bg);
void ResetColor();
void DrawTextParser(
    const Messerli::UI::Rect& rect,
    const std::wstring& text);
std::wstring WrapText(const std::wstring& text, int width);
} // namespace Messerli::UI::RenderUtils
