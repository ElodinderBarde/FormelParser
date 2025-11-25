#pragma once

#include "Types/UiState.h"
#include "Types/UiFrameState.h"
#include "Types/DirtyFlags.h"
#include "Config/UiConfig.h"

namespace Messerli::UI::Manager {
/// <summary>
/// Manages the different menu pages in the user interface.
/// </summary>
///
///
class MenuManager {
  public:
    explicit MenuManager(const Config::UiConfig& cfg);

    static void HandleMenuPage(
        Types::UiState& state,
        Types::UiFrameState& frame,
        Types::DirtyFlags& dirty);

    void HandleCalculatorPage(
        Types::UiState& state,
        Types::UiFrameState& frame,
        Types::DirtyFlags& dirty) const;

    static void HandleSettingsPage(
        Types::UiState& state,
        Types::UiFrameState& frame,
        Types::DirtyFlags& dirty);

  private:
    const Config::UiConfig& uiConfig;

    static std::wstring ReadFormulaInput();

    static void BuildMenuText(Types::UiFrameState& frame);
};

} // namespace Messerli::UI::Manager
