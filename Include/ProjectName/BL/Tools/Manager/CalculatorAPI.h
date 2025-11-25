#pragma once
#include <string>
#include "AST/Result.h"
#include "AST/Node.h"

namespace Messerli::Tools::Manager {

/// <summary>
/// Represents the result of a calculation.
/// </summary>
///
struct CalculationResult {
    bool ok = false;
    std::wstring errorMessage;
    Tools::AST::Result result;
    Tools::AST::Node* root = nullptr;
};

class CalculatorAPI {
  public:
    static std::wstring NarrowToWide(const std::string& s);

    static CalculationResult ProcessInput(const std::wstring& input);
};

} // namespace Messerli::Tools::Manager
