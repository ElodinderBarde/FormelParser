#include "UI/Config/UiLayout.h"

namespace Messerli::UI::Config {

UiLayout::UiLayout() :
    inputBox(31, 2, 81, 5),
    menuRect(2, 2, 30, 20),
    historyRect(31, 6, 81, 20),
    treeRect(2, 25, 110, 30),
    solutionRect(2, 21, 30, 5)
{
}

} // namespace Messerli::UI::Config
