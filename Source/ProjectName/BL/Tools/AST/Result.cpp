#include "AST/Result.h"

#include <iomanip>
#include <string>
#include <sstream>
#include <cmath>

namespace Messerli::Tools::AST {

Result::Result(const double value, EvaluationHistory history) :
    m_value(value), m_history(std::move(history))
{
}

double Result::GetValue() const
{
    return m_value;
}
const EvaluationHistory& Result::GetHistory() const
{
    return m_history;
}

void Result::SetValue(double value)
{
    m_value = value;
}
void Result::SetHistory(const EvaluationHistory& history)
{
    m_history = history;
}

std::wstring Result::FormatScientific(double value)
{
    if (std::isnan(value))
        return L"NaN";
    if (std::isinf(value))
        return value > 0 ? L"Infinity" : L"-Infinity";

    std::wstringstream ss;

    if (std::fabs(value) >= 1e6 || (std::fabs(value) > 0 && std::fabs(value) < 1e-4)) {
        ss << std::scientific << std::setprecision(12) << value;

        std::wstring out = ss.str();

        size_t pos = out.find(L'e');
        if (pos != std::wstring::npos) {
            while (pos > 2 && out[pos - 1] == L'0')
                out.erase(pos - 1, 1);

            if (out[pos - 1] == L'.')
                out.erase(pos - 1, 1);
        }

        return out;
    }

    ss << std::fixed << std::setprecision(12) << value;

    std::wstring out = ss.str();
    while (out.size() > 1 && out.back() == L'0')
        out.pop_back();
    if (out.back() == L'.')
        out.pop_back();

    return out;
}

}; // namespace Messerli::Tools::AST
