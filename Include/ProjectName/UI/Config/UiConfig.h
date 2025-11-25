#pragma once
#include "Config/UiLayout.h"
#include "Types/Settings.h"

namespace Messerli::UI::Config {
/// <summary>
/// Represents the configuration settings for the user interface.
/// </summary>

struct UiConfig {
    UiLayout layout;
    Messerli::UI::Settings settings;

    UiConfig();
};

} // namespace Messerli::UI::Config
