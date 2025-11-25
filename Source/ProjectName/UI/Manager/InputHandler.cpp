#include "Manager/InputHandler.h"

#include <conio.h>
#include <corecrt_io.h>
#include <fcntl.h>
#include <iostream>

namespace Messerli::UI {

Key InputHandler::ReadKey()
{
    if (!_kbhit()) {
        return Key::None;
    }

    int c = _getch();

    if (GetAsyncKeyState(VK_UP) & 0x8000 || c == 72)
        return Key::Up;

    if (GetAsyncKeyState(VK_DOWN) & 0x8000 || c == 80)
        return Key::Down;

    if (GetAsyncKeyState(VK_LEFT) & 0x8000 || c == 75)
        return Key::Left;

    if (GetAsyncKeyState(VK_RIGHT) & 0x8000 || c == 77)
        return Key::Right;

    if (GetAsyncKeyState(VK_RETURN) & 0x8000 || c == 13)
        return Key::Enter;

    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000 || c == 27)
        return Key::Escape;

    return Key::None;
}
Key InputHandler::ReadNavigationKey()
{
    while (true) {
        Key k = ReadKey();
        if (k != Key::None)
            return k;
        Sleep(5);
    }
}

std::wstring InputHandler::ReadLineBlocking()
{
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
    _setmode(_fileno(stdin), _O_WTEXT);
    _setmode(_fileno(stdout), _O_WTEXT);
    std::wstring line;
    std::getline(std::wcin, line);
    return line;
}
std::wstring InputHandler::NormalizeOperators(const std::wstring& input)
{
    std::wstring out;
    out.reserve(input.size());

    for (wchar_t c : input) {
        switch (c) {
            case L'×': out += L'*'; break;
            case L'÷': out += L'/'; break;
            case L',': out += L'.'; break;
            default:
                out += c;
                break;
        }
    }

    return out;
}
} // namespace Messerli::UI
