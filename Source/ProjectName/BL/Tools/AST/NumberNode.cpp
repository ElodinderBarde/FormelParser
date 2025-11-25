#include "AST/NumberNode.h"

namespace Messerli::Tools::AST {

double NumberNode::Evaluate(EvaluationHistory& history)
{
    history.AddEntryToHistory(L"Number: " + std::to_wstring(m_value));
    return m_value;
}

} // namespace Messerli::Tools::AST