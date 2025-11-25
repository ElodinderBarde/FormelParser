#pragma once
#include "Manager/RenderManager.h"
#include "Types/Rect.h"

namespace Messerli::UI::Render {
void TextBox(RenderManager& renderer, const Rect& rect, const std::wstring& text);

void Frame(RenderManager& renderer, const Rect& rect);
} // namespace Messerli::UI::Render
