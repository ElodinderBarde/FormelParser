#pragma once
#include "Node.h"

namespace Messerli::Tools::AST {
/// <summary>
///  A concrete node representing a binary operator in the expression tree.
///   it holds an operator symbol and pointers to left and right child nodes.
///   Assigns evaluation by performing the operation on the evaluated results of its children.
/// </summary>
class OperatorNode : public Node {
  public:
    double Evaluate(EvaluationHistory& history) override;
    OperatorNode(const wchar_t symbol, Node* left, Node* right) :
        m_symbol(symbol), m_left(left), m_right(right) {}

    [[nodiscard]] bool IsOperator() const override { return true; }
    [[nodiscard]] wchar_t GetOperator() const { return m_symbol; }
    [[nodiscard]] Node* GetLeft() const { return m_left; }
    [[nodiscard]] Node* GetRight() const { return m_right; }

    [[nodiscard]] std::wstring ToString() const override
    {
        return {1, m_symbol};
    }

  private:
    wchar_t m_symbol;
    Node* m_left;
    Node* m_right;
};
} // namespace Messerli::Tools::AST
