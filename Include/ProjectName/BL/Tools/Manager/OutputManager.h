#pragma once
#include "AST/EvaluationHistory.h"
#include "AST/Result.h"
#include <string>

namespace Messerli::Tools::Manager {
/// <summary>
/// Handles the output of results and evaluation history.
/// </summary>
class OutputManager {
  public:
    static void DisplayResult(const AST::Result& result);

    static void DisplayHistory(const AST::EvaluationHistory& history);

    static std::wstring FormatResult(const AST::Result& result);

  private:
    static std::wstring FormatHistory(const AST::EvaluationHistory& history);
};

} // namespace Messerli::Tools::Manager
