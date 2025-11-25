#pragma once
#include <string>
#include <vector>
namespace Messerli::Tools::AST {
/// <summary>
/// Tracks the history of evaluations.
/// </summary>
class EvaluationHistory {
  public:
    void AddEntryToHistory(const std::wstring& entry);
    const std::vector<std::wstring>& GetEntries() const;

  private:
    std::vector<std::wstring> m_entries;
};
} // namespace Messerli::Tools::AST
