#pragma once

namespace Messerli::Tools::Parser {
/// <summary>
/// Represents the different types of tokens in the parser.
/// </summary>
enum class TokenType {
    Number,
    BinaryOperator,
    UnaryOperator,
    LeftParen,
    RightParen,
    EndOfFile,
    PostfixOperator
};
}; // namespace Messerli::Tools::Parser
