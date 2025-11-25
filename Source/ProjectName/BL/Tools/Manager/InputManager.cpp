#include "Manager/InputManager.h"

#include <iostream>

namespace Messerli::Tools::Manager {

std::wstring InputManager::GetInput()
{
    std::wstring input;
    std::wcout << L"Enter your Mathproblem: ";
    std::getline(std::wcin, input);

    return input;
}

} // namespace Messerli::Tools::Manager
