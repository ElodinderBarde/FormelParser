#include "Parser/Tokenizer.h"

#include <iostream>

#include "Exceptionhandling/wstring_runtime_error.h"
#include "Manager/InputHandler.h"

namespace Messerli::Tools::Parser {

bool Tokenizer::IsDigit(wchar_t inputChar)
{
    return inputChar >= L'0' && inputChar <= L'9';
}

bool Tokenizer::IsOperator(wchar_t inputChar)
{
    switch (inputChar) {
        case L'+':
        case L'-':
        case L'×':
        case L'∗':
        case L'∙':
        case L'*':
        case L'÷':
        case L':':
        case L'/':
        case L'^':
        case L'%':
        case L'!': return true;
        default:
            return false;
    }
}

Token Tokenizer::ParseNumber(const std::wstring& input, size_t& index)
{
    std::wstring numberString;
    bool hasDecimal = false;

    while (index < input.size()) {
        wchar_t c = input[index];

        if (IsDigit(c)) {
            numberString += c;
        } else if (c == L'.' && !hasDecimal) {
            numberString += c;
            hasDecimal = true;
        } else {
            break;
        }
        index++;
    }

    return {TokenType::Number, numberString};
}

std::vector<Token> Tokenizer::Tokenize(const std::wstring& input)
{
    std::vector<Token> tokens;
    size_t i = 0;

    // std::wcout << L"DEBUG INPUT BYTES: "; // input debug
    /*  for (auto c : input) {
          std::wcout << std::hex << std::uppercase << static_cast<int>(c) << L' ';
      }*/
    std::wcout << std::dec << std::endl;

    while (i < input.size()) {
        wchar_t currentChar = input[i];

        if (currentChar == L' ') {
            i++;
            continue;
        }

        if (IsDigit(currentChar) || currentChar == L'.') {
            tokens.push_back(ParseNumber(input, i));
            continue;
        }

        if (currentChar == L'(') {
            if (!tokens.empty()) {
                const Token& last = tokens.back();
                if (last.m_type == TokenType::Number || last.m_type == TokenType::RightParen || last.m_type == TokenType::PostfixOperator) {
                    tokens.emplace_back(TokenType::BinaryOperator, L"*");
                }
            }

            tokens.emplace_back(TokenType::LeftParen, L"(");
            i++;
            continue;
        }

        if (currentChar == L')') {
            tokens.emplace_back(TokenType::RightParen, L")");
            i++;

            // Implizite Multiplikation: ")2" oder ")("
            if (i < input.size()) {
                wchar_t n = input[i];
                if (IsDigit(n) || n == L'(') {
                    tokens.emplace_back(TokenType::BinaryOperator, L"*");
                }
            }
            continue;
        }

        if (IsOperator(currentChar)) {
            const Token* last = tokens.empty() ? nullptr : &tokens.back();

            bool prevIsEndOfPrimary = last
                                      && (last->m_type == TokenType::Number
                                          || last->m_type == TokenType::RightParen
                                          || last->m_type == TokenType::PostfixOperator);

            bool unary = !prevIsEndOfPrimary;
            std::wstring op(1, currentChar);

            if (currentChar == L'+' || currentChar == L'-') {
                if (unary) {
                    tokens.emplace_back(TokenType::UnaryOperator, op);
                } else {
                    tokens.emplace_back(TokenType::BinaryOperator, op);
                }
            } else if (currentChar == L'!') {
                if (prevIsEndOfPrimary) {
                    tokens.emplace_back(TokenType::PostfixOperator, op);
                } else {
                    throw Exception::wstring_runtime_error(
                        std::wstring(L"Unexpected postfix '!' at this position."));
                }
            } else {
                tokens.emplace_back(TokenType::BinaryOperator, op);
            }
            i++;
            continue;
        }

        throw Exception::wstring_runtime_error(
            std::wstring(L"Unknown character encountered during tokenization: ")
            + static_cast<wchar_t>(currentChar));
    }

    return tokens;
}
} // namespace Messerli::Tools::Parser
