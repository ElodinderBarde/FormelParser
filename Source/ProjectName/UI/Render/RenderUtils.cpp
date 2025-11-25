#include "UI/Render/RenderUtils.h"
#include <windows.h>
#include <iostream>
#include <sstream>

#include "UI/Types/Rect.h"

namespace Messerli::UI::RenderUtils {

void SetColor(int fg, int bg)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, static_cast<WORD>(fg | (bg << 4)));
}
void ResetColor()
{
    SetColor(7, 0); // weiss auf schwarz
}

void HideCursor()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);

    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

void ShowCursor()
{
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);

    cursorInfo.bVisible = TRUE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}
void EnableUtf8()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

void DrawBorder(const Rect& rect, const Settings& settings)
{
    // einfache ASCII-Rahmen
    for (int y = 0; y < rect.height; y++) {
        COORD pos{static_cast<SHORT>(rect.x), static_cast<SHORT>(rect.y + y)};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

        for (int x = 0; x < rect.width; x++) {
            bool isEdge = (y == 0 || y == rect.height - 1 || x == 0 || x == rect.width - 1);
            std::wcout << (isEdge ? L"*" : L" ");
        }
    }
}

void Messerli::UI::RenderUtils::DrawTextParser(
    const Messerli::UI::Rect& rect,
    const std::wstring& text)

{
    int x = rect.x + 1;
    int y = rect.y + 1;

    COORD pos;
    pos.X = static_cast<SHORT>(x);
    pos.Y = static_cast<SHORT>(y);

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);

    for (wchar_t c : text) {
        if (c == L'\n') {
            y++;
            pos.Y = static_cast<SHORT>(y);
            SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        } else {
            std::wcout << c;
        }
    }
}

std::wstring WrapText(const std::wstring& text, const int width)

{
    std::wstring result;
    auto col = 0;

    for (wchar_t c : text) {
        // Zeilenumbruch erzwingen
        if (c == L'\n') {
            result += L'\n';
            col = 0;
            continue;
        }

        if (col >= width) {
            result += L'\n';
            col = 0;
        }

        result += c;
        col++;
    }

    return result;
}

} // namespace Messerli::UI::RenderUtils
