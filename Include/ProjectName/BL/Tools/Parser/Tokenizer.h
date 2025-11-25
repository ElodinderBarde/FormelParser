#pragma once
#include <string>
#include <vector>

#include "Token.h"

namespace Messerli::Tools::Parser {
/// <summary>
/// Tokenizes the input string into a list of tokens.
/// </summary>
/// <param name="input">The input string to tokenize.</param>
/// <returns>A vector of tokens.</returns>
class Tokenizer {
  public:
    static std::vector<Token> Tokenize(const std::wstring& input);

  private:
    static bool IsDigit(wchar_t inputChar);

    static bool IsOperator(wchar_t inputChar);

    static Token ParseNumber(const std::wstring& input, size_t& index);
};

} // namespace Messerli::Tools::Parser
