#pragma once
#include <vector>

#include "NodeFactory.h"
#include "Token.h"

namespace Messerli::Tools::Parser {
/// <summary>
/// Parses a sequence of tokens into an abstract syntax tree (AST).
/// It implements a recursive descent parser to handle expressions, terms, factors, and exponentiation.
/// </summary>
class Parser {
  public:
    AST::Node* Parse(const std::vector<Token>& tokens);

  private:
    AST::Node* ParseExpression();

    AST::Node* ParseTerm();

    AST::Node* ParseExponent();

    AST::Node* ParseFactor();
    AST::Node* ParseFakultaet(AST::Node* node);

    const Token& GetCurrentToken() const;
    bool IsAtEnd() const;
    void Advance();

    std::vector<Token> m_tokens;
    std::size_t m_position{0};
};
} // namespace Messerli::Tools::Parser
