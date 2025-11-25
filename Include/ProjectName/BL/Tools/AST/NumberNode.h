#pragma once
#include "Node.h"

namespace Messerli::Tools::AST {
/// <summary>
/// A concrete node representing a numeric value in the expression tree.
///     it holds a double value and implements evaluation by returning this value.
/// </summary>
class NumberNode : public Node {
  public:
    double Evaluate(EvaluationHistory& history) override;

    explicit NumberNode(const double value) :
        m_value(value) {}

    [[nodiscard]] bool IsNumber() const override { return true; }

    [[nodiscard]] std::wstring ToString() const override
    {
        return std::to_wstring(m_value);
    }

    [[nodiscard]] double GetValue() const { return m_value; }

  private:
    double m_value;
};
} // namespace Messerli::Tools::AST
