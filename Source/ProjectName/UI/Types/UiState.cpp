#include "Types/UiState.h"
namespace Messerli::UI::Types {

void UiState::SwitchInputMode()
{
    if (inputMode == InputMode::MenuSelect)
        inputMode = InputMode::EnterFormula;
    else
        inputMode = InputMode::MenuSelect;
}





} // namespace Messerli::UI
