#include "AST/EvaluationHistory.h"

namespace Messerli::Tools::AST {
void EvaluationHistory::AddEntryToHistory(const std::wstring& entry)
{
    m_entries.emplace_back(entry);
}

const std::vector<std::wstring>& EvaluationHistory::GetEntries() const
{
    return m_entries;
}

} // namespace Messerli::Tools::AST
