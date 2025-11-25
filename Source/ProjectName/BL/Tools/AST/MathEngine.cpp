#include "AST/MathEngine.h"

namespace Messerli::Tools::AST {

Result MathEngine::Evaluate(Node* root, bool withHistory)
{
    Result result;

    if (withHistory) {
        EvaluationHistory history;
        result.SetValue(root->Evaluate(history));
        result.SetHistory(history);
    } else {
        EvaluationHistory dummy;
        result.SetValue(root->Evaluate(dummy));
    }
    return result;
}

} // namespace Messerli::Tools::AST
