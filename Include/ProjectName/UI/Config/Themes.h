#pragma once
#include "Types/Color.h"

namespace Messerli::UI::Config {
/// <summary>
/// Represents the color theme for the user interface.
/// </summary>

struct Theme {
    Messerli::UI::Types::Color borderColor;
    Messerli::UI::Types::Color textColor;
    Messerli::UI::Types::Color highlightColor;

    Theme();
};

} // namespace Messerli::UI::Config

// struct Theme {
//     std::string title;
//     std::string menu;
//     std::string select;
//     std::string status;
//     std::string reset;
// };
//
////C64-Style (blau/weiß/gelb)
// inline const Theme THEME_C64{
//     "\x1b[44;97m", // Hintergrund Blau, Text Weiß
//     "\x1b[94m",    // Menü: Hellblau
//     "\x1b[93m",    // Auswahl: Gelb
//     "\x1b[97m",    // Status: Weiß
//     "\x1b[0m"      // Reset
// };
//
// inline const Theme THEME_DOS{
//     "\x1b[40;92m", // Hintergrund Schwarz, Text Hellgrün
//     "\x1b[92m",    // Menü: Hellgrün
//     "\x1b[93m",    // Auswahl: Gelb
//     "\x1b[97m",    // Status: Weiß
//     "\x1b[0m"      // Reset
// };
//
// inline const Theme THEME_PIPBOY{
//     "\x1b[42;30m", // Hintergrund Grün, Text Schwarz
//     "\x1b[32m",    // Menü: Grün
//     "\x1b[93m",    // Auswahl: Gelb
//     "\x1b[97m",    // Status: Weiß
//     "\x1b[0m"      // Reset
// };
// inline const Theme THEME_MONO{"", "", "", "", ""};
//
// inline void EnableVTColors()
//{
// #ifdef _WIN32
//     _setmode(_fileno(stdout), _O_TEXT);
//     SetConsoleOutputCP(CP_UTF8);
//     HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
//     if (hOut != INVALID_HANDLE_VALUE) {
//         DWORD mode = 0;
//         if (GetConsoleMode(hOut, &mode)) {
//             mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING | ENABLE_PROCESSED_OUTPUT;
//             SetConsoleMode(hOut, mode);
//         }
//     }
// #endif
//
