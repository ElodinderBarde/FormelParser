#pragma once

#include "UiState.h"
#include "Config/UiConfig.h"
#include "Manager/MenuManager.h"
#include "Manager/RenderManager.h"

namespace Messerli::UI::Types {
/// <summary>
/// Provides the main menu functionality.
/// </summary>
class Menu {
  public:
    void MenuMain();

  private:
    Messerli::UI::Config::UiConfig uiConfig;
    Types::UiState state;

    Messerli::UI::Manager::MenuManager menuManager{uiConfig};
    Messerli::UI::RenderManager renderer{uiConfig};
};

} // namespace Messerli::UI::Types
