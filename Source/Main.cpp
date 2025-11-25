#include "Manager/OutputManager.h"
#include "Types/Menu.h"

using namespace Messerli::Tools;
using namespace Messerli::Tools::AST;

int main()
{
    Messerli::UI::Types::Menu menu;
    // std::cout << "test";
    menu.MenuMain();
    // std::cout << "test2";
    return 0;
}

// int main()
//{
//     Messerli::UI::RenderUtils::EnableUtf8();
//
//     Messerli::UI::Rect boxHeader(2, 2, 110, 5);
//     Messerli::UI::Rect boxMenu(2, 6, 30, 20);
//     Messerli::UI::Rect boxHistory(31, 6, 81, 20);
//     Messerli::UI::Rect BoxTree(2, 25, 110, 20);
//     Messerli::UI::Settings settings;
//     Messerli::UI::RenderUtils::DrawBorder(boxHeader, settings);
//     Messerli::UI::RenderUtils::DrawText(boxHeader, "Formelparser\n\n     Formel wird hier eingetragen, wenn menue aktiv: ");
//     Messerli::UI::RenderUtils::DrawBorder(boxHistory, settings);
//     Messerli::UI::RenderUtils::DrawBorder(boxMenu, settings);
//     Messerli::UI::RenderUtils::DrawBorder(BoxTree, settings);
//
//     Messerli::UI::Types::UiState state;
//     auto& s = state;
//
//     std::vector<std::string> items = {"Rechner", "Settings", "Exit"};
//
//     while (state.running) {
//         // 1. Input lesen
//         Messerli::UI::Key key = Messerli::UI::InputHandler::ReadKey();
//
//         if (key == Messerli::UI::Key::Up && s.selectedIndex > 0)
//             s.selectedIndex--;
//
//         if (key == Messerli::UI::Key::Down && s.selectedIndex < (int)items.size() - 1)
//             s.selectedIndex++;
//
//         if (key == Messerli::UI::Key::Enter) {
//             switch (s.selectedIndex) {
//                 case 0: s.currentPage = Messerli::UI::Types::MenuPage::Calculator; break;
//                 case 1: s.currentPage = Messerli::UI::Types::MenuPage::Settings; break;
//                 case 2: s.running = false; break;
//             }
//         }
//
//         // 2. Rendering
//         system("cls");
//         Messerli::UI::RenderUtils::DrawBorder(boxMenu, settings);
//         Messerli::UI::RenderUtils::DrawMenuList(boxMenu, items, s.selectedIndex, settings);
//         Messerli::UI::RenderUtils::DrawBorder(boxHeader, settings);
//         Messerli::UI::RenderUtils::DrawText(boxHeader, "Formelparser\n\n     Formel wird hier eingetragen, wenn menue aktiv: ");
//         Messerli::UI::RenderUtils::DrawBorder(boxHistory, settings);
//         Messerli::UI::RenderUtils::DrawBorder(BoxTree, settings);
//
//         Sleep(5); // kleine Delay, sonst zu sensitiv
//     }
// }

// int main()
//{
//     SetConsoleOutputCP(16);
//     SetConsoleCP(16);
//     //  Messerli::UI::MenuStartUp();
//
//     std::string input;
//
//     std::cout << "Formel eingeben: ";
//     std::getline(std::cin, input);
//
//     try {
//         // 1. Tokenize
//         Parser::Tokenizer tokenizer;
//         std::vector<Parser::Token> tokens = tokenizer.Tokenize(input);
//
//         // 2. Parse
//         Parser::Parser parser;
//         AST::Node* astRoot = parser.Parse(tokens);
//
//         // 3. Evaluate
//         AST::MathEngine engine;
//         AST::Result result = engine.Evaluate(astRoot, true);
//
//         // 4. Output
//
//         Manager::OutputManager output;
//         output.DisplayResult(result);
//         output.DisplayHistory(result.GetHistory());
//
//         delete astRoot;
//     } catch (const std::exception& ex) {
//         std::cerr << "Fehler: " << ex.what() << std::endl;
//     }
//     return 0;
// }

// # Test-Aufgaben:
//((-3.5 + (2.25 * (-7.125 / 1.5)) - 0.3333) * (4.0 - (-2.5 + 6.75/3.0)) + ((1.2 - (-0.6)) / (0.5 + 1.25) * (-8.4 + (2.05*3.3))) - ((-12.0 / 2.5) + (3.1415 * (-0.25 + 0.75)) - 0.007) + ((5.5 - (-4.4 / 2.2)) * ((0.3333 + 0.6667) - (-1.1)) / 2.0) + (-0.125 * ((9.0 + (-3.0)) / 1.5) + (7.77 / (-0.99))) * (1.1 + (-2.2 + (3.3 - (-4.4 / 0.55))) / 4.0) - ((0.875 + (-0.175)) * (2.5/(-0.5) + 1.25)) + ((-6.66 + 2.22) * ((1.01 + 0.99) / (-0.5 + 2.5))))
//
//
//((-3.5 + (2.25 * (-7.125 / 1.5)) - 0.3333) * (4.0 - (-2.5 + 6.75/3.0)))
//
//
//((1.2 - (-0.6)) / (0.5 + 1.25) * (-8.4 + (2.05*3.3)))
//
//
//((-12.0 / 2.5) + (3.1415 * (-0.25 + 0.75)) - 0.007)
//
//
//((5.5 - (-4.4 / 2.2)) * ((0.3333 + 0.6667) - (-1.1)) / 2.0)
//
//
//(-0.125 * ((9.0 + (-3.0)) / 1.5) + (7.77 / (-0.99)))
//
//
//(1.1 + (-2.2 + (3.3 - (-4.4 / 0.55))) / 4.0)
//
//
//((0.875 + (-0.175)) * (2.5/(-0.5) + 1.25))
//
//
//((-6.66 + 2.22) * ((1.01 + 0.99) / (-0.5 + 2.5)))
//
//
//
//(-5.5 * (2.2 + (-3.3/1.1)) + (0.125 / -0.25))
//
//
//
//(((-3.5 + (2.25 * (-7.125 / 1.5)) - 0.3333) * (4.0 - (-2.5 + 6.75/3.0)) + ((1.2 - (-0.6)) / (0.5 + 1.25) * (-8.4 + (2.05*3.3))) - ((-12.0 / 2.5) + (3.1415 * (-0.25 + 0.75)) - 0.007) + ((5.5 - (-4.4 / 2.2)) * ((0.3333 + 0.6667) - (-1.1)) / 2.0) + (-0.125 * ((9.0 + (-3.0)) / 1.5) + (7.77 / (-0.99))) * (1.1 + (-2.2 + (3.3 - (-4.4 / 0.55))) / 4.0) - ((0.875 + (-0.175)) * (2.5/(-0.5) + 1.25)) + ((-6.66 + 2.22) * ((1.01 + 0.99) / (-0.5 + 2.5)))) + ((-1.2345 + (6.789 * (-0.1234 / 0.9876)) - 0.0001) / (0.001 + 1.999) * (3.14159 - (2.71828 - (-1.4142 / 0.7071))) - ((12.34 / -2.46) + (0.5772 * (-0.3333 + 0.6667)) - 0.0005) + ((7.77 - (-8.88 / 3.33)) * ((0.1111 + 0.8889) - (-0.55)) / 3.1416) + (-0.03125 * ((1.0 + (-0.5)) / 0.25) + (9.81 / (-3.27))) * (2.2 + (-1.1 + (4.4 - (-2.2 / 0.11))) / 5.0) - ((0.5 + (-0.125)) * (1.25/(-0.25) + 0.75)) + ((-0.666 + 0.222) * ((1.005 + 0.995) / (-1.5 + 3.5)))) + ((0.314159 * (2.71828 / -1.35914) - 0.271828) + ((-9.9 / 3.3) * (0.1234 + (-0.1234))) + ((5.0 - (-5.0)) / (2.5 + 2.5)) * ((-0.7071 + 0.7071)) - ((1.4142 * 0.0) + (-3.1415 + 3.1415)) + ((8.888 - (-7.777 / 1.111)) * ((0.25 + 0.75) - (-0.125)) / 6.28))) * (12345.6789 - 12345.6789) * 0.0 + 123.456789
//
//
//(((-3.1415 + (2.71828 * (-1.4142 / 0.7071)) - 0.000123)* (6.28318 - (-2.5 + 12.345 / 3.21))+ ((1.2345 - (-0.5678)) / (0.125 + 1.375) * (-9.876 + (2.05 * 3.3333)))- ((-123.4567 / 7.89) + (0.57721 * (-0.3333 + 0.6667)) - 0.0054321)+ ((5.4321 - (-4.321 / 2.1)) * ((0.3333 + 0.6667) - (-1.234)) / 2.5)+ ((-0.0625 * ((9.9 + (-3.3)) / 1.1)) + (7.777 / (-3.21)))* (1.618 + (-0.809 + (3.236 - (-1.618 / 0.809))) / 7.0)- ((0.875 + (-0.175)) * (2.5 / (-0.5) + 1.25))+ ((-6.66 + 2.22) * ((1.01 + 0.99) / (-0.5 + 2.5))))* ((-3.1415 + (2.71828 * (-1.4142 / 0.7071)) - 0.000123)* (6.28318 - (-2.5 + 12.345 / 3.21))+ ((1.2345 - (-0.5678)) / (0.125 + 1.375) * (-9.876 + (2.05 * 3.3333)))- ((-123.4567 / 7.89) + (0.57721 * (-0.3333 + 0.6667)) - 0.0054321)+ ((5.4321 - (-4.321 / 2.1)) * ((0.3333 + 0.6667) - (-1.234)) / 2.5)+ ((-0.0625 * ((9.9 + (-3.3)) / 1.1)) + (7.777 / (-3.21)))* (1.618 + (-0.809 + (3.236 - (-1.618 / 0.809))) / 7.0)- ((0.875 + (-0.175)) * (2.5 / (-0.5) + 1.25))+ ((-6.66 + 2.22) * ((1.01 + 0.99) / (-0.5 + 2.5))))- ((-3.1415 + (2.71828 * (-1.4142 / 0.7071)) - 0.000123)* (6.28318 - (-2.5 + 12.345 / 3.21))+ ((1.2345 - (-0.5678)) / (0.125 + 1.375) * (-9.876 + (2.05 * 3.3333)))- ((-123.4567 / 7.89) + (0.57721 * (-0.3333 + 0.6667)) - 0.0054321)+ ((5.4321 - (-4.321 / 2.1)) * ((0.3333 + 0.6667) - (-1.234)) / 2.5)+ ((-0.0625 * ((9.9 + (-3.3)) / 1.1)) + (7.777 / (-3.21)))* (1.618 + (-0.809 + (3.236 - (-1.618 / 0.809))) / 7.0)- ((0.875 + (-0.175)) * (2.5 / (-0.5) + 1.25))+ ((-6.66 + 2.22) * ((1.01 + 0.99) / (-0.5 + 2.5)))))* 0.0+ 2025.2025
//
//
// # Loesungen:
// 1) -82.2748577922078
// 2) -61.7134
// 3) -1.6815714285714286
// 4) -3.23625
// 5) 7.875
// 6) -8.348484848484849
// 7) 3.375
// 8) -2.625
// 9) -4.44
// 10) 3.9
// 11.)123.456789
// 12) 2025.2025
//