#pragma once
#include "EvaluationHistory.h"

namespace Messerli::Tools::AST {

///< summary>
/// Represents the result of evaluating an expression node, including the computed value and the history of evaluation
///   </summary>
class Result {
  public:
    Result() = default;

    Result(double value, EvaluationHistory history);
    double GetValue() const;
    const EvaluationHistory& GetHistory() const;
    void SetValue(double value);
    void SetHistory(const EvaluationHistory& history);
    static std::wstring FormatScientific(double value);

  private:
    double m_value{0.0};
    EvaluationHistory m_history;
};

} // namespace Messerli::Tools::AST
