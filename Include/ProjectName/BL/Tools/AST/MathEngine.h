#pragma once
#include "Node.h"
#include "Result.h"

namespace Messerli::Tools::AST {
/// <summary>
/// Provides mathematical evaluation functions for AST nodes.
/// </summary>

class MathEngine {
  public:
    static Result Evaluate(Node* root, bool withHistory);
};
} // namespace Messerli::Tools::AST
