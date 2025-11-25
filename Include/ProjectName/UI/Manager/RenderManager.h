#pragma once

#include "Config/UiConfig.h"
#include "Types/UiFrameState.h"

namespace Messerli::UI {
/// <summary>
/// Responsible for rendering individual UI components based on the current frame state and dirty flags.
/// </summary>
class RenderManager {
  public:
    RenderManager(const Config::UiConfig& cfg);

    void Render(const Types::UiFrameState& frame,
        const Types::DirtyFlags& dirty) const;

    const Config::UiConfig& config;

  private:
    void RenderInputBox(const Types::UiFrameState& frame) const;
    void RenderMenuBox(const Types::UiFrameState& frame) const;
    void RenderHistoryBox(const Types::UiFrameState& frame) const;
    void RenderTreeBox(const Types::UiFrameState& frame) const;
    void RenderSolutionBox(const Types::UiFrameState& frame) const;
};

} // namespace Messerli::UI
