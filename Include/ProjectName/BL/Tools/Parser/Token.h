#pragma once
#include <string>

#include "Tools/Parser/TokenType.h"

namespace Messerli::Tools::Parser {

/// <summary>
/// Represents a token in the parser.
///  It holds the token type and its associated value.
///  It can represent various elements like numbers, operators, and parentheses.
/// </summary>
class Token {
  public:
    TokenType m_type;
    std::wstring m_value;
    Token(const TokenType t, std::wstring v) :
        m_type(t), m_value(std::move(v)) {}
};
} // namespace Messerli::Tools::Parser
