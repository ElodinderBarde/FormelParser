#pragma once
#include "EvaluationHistory.h"

namespace Messerli::Tools::AST {
/// <summary>
/// Abstract base class that represents a node in an expression tree. Provides an interface for evaluation, type queries, and string representation.
/// </summary>
class Node {
  public:
    virtual ~Node() = default;
    virtual double Evaluate(EvaluationHistory& history) = 0;
    virtual bool IsNumber() const
    {
        return false;
    }
    virtual bool IsOperator() const
    {
        return false;
    }

    virtual std::wstring ToString() const = 0;
};
} // namespace Messerli::Tools::AST
