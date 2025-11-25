#include "Manager/OutputManager.h"
#include <iostream>

namespace Messerli::Tools::Manager {

void OutputManager::DisplayResult(const AST::Result& result)
{
    std::wcout << FormatResult(result) << std::endl;
}

void OutputManager::DisplayHistory(const AST::EvaluationHistory& history)
{
    std::wcout << FormatHistory(history) << std::endl;
}

std::wstring OutputManager::FormatResult(const AST::Result& result)
{
    if (result.GetValue() > 2) {
        return L"Result: " + AST::Result::FormatScientific(result.GetValue());
    }

    return L"Result: " + std::to_wstring(result.GetValue());
}

std::wstring OutputManager::FormatHistory(const AST::EvaluationHistory& history)
{
    std::wstring formattedHistory = L"Evaluation History:\n";
    for (const auto& entry : history.GetEntries()) {
        formattedHistory += entry + L"\n";
    }
    return formattedHistory;
}
} // namespace Messerli::Tools::Manager