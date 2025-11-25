#include "UI/Config/Themes.h"

namespace Messerli::UI::Config {

Theme::Theme()
{
    borderColor = Messerli::UI::Types::Color(255, 255, 255);
    textColor = Messerli::UI::Types::Color(200, 200, 200);
    highlightColor = Messerli::UI::Types::Color(255, 255, 0);
}

} // namespace Messerli::UI::Config
