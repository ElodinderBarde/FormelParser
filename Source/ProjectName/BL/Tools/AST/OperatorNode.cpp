#include "AST/OperatorNode.h"

#include <cmath>
#include <numbers>
#include <stdexcept>

#include "AST/Result.h"

namespace Messerli::Tools::AST {

double OperatorNode::Evaluate(EvaluationHistory& history)
{
    const double leftValue = (m_left ? m_left->Evaluate(history) : 0.0);
    const double rightValue = (m_right ? m_right->Evaluate(history) : 0.0);

    auto result = 0.0;

    switch (m_symbol) {
        case L'+':
            result = leftValue + rightValue;
            break;

        case L'-':
            result = leftValue - rightValue;
            break;

        case L'*':
        case L'×':
        case L'∗':
        case L'∙':
            result = leftValue * rightValue;
            break;

        case L'/':
        case L':':
        case L'÷':
            if (rightValue == 0.0)
                throw std::runtime_error("Division by zero");
            result = leftValue / rightValue;
            break;

        case L'^':
            result = std::pow(leftValue, rightValue);
            break;

        case L'%':
        {
            int a = static_cast<int>(std::trunc(leftValue));
            int b = static_cast<int>(std::trunc(rightValue));

            if (b == 0)
                throw std::runtime_error("Modulo by zero");

            result = a % b;
            break;
        }

        case L'!':
        {
            if (m_right != nullptr)
                throw std::runtime_error("Internal error: factorial must not have a right operand.");

            long double n = leftValue;
            if (n > 170) // double overflow Bereich
                return std::numeric_limits<double>::infinity();

            if (n < 0)
                throw std::runtime_error("Factorial undefined for negative values.");

            if (n <= 20) {
                long double f = 1.0L;
                for (int i = 1; i <= n; ++i)
                    f *= i;
                result = static_cast<double>(f);
                break;
            }

            constexpr long double PI = std::numbers::pi_v<long double>;
            long double ln_fact =
                0.5L * logl(2.0L * PI * n) + n * (logl(n) - 1.0L);

            long double approx = expl(ln_fact);
            result = static_cast<double>(approx);
            break;
        }

        default:
            throw std::runtime_error("Unknown operator");
    }

    history.AddEntryToHistory(
        L"Evaluated: " + std::to_wstring(leftValue) + L" " + std::wstring(1, m_symbol) + L" " + std::to_wstring(rightValue) + L" = " + std::to_wstring(result));

    return result;
}

} // namespace Messerli::Tools::AST