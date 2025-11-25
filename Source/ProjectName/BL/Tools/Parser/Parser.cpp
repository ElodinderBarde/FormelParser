#include "Parser/Parser.h"
#include "AST/Node.h"
#include <stdexcept>

namespace Messerli::Tools::Parser {

AST::Node* Parser::Parse(const std::vector<Token>& tokens)
{
    m_tokens = tokens;
    m_position = 0;

    AST::Node* root = ParseExpression();

    if (!IsAtEnd()) {
        throw std::runtime_error("Unexpected token after parsing complete expression.");
    }
    return root;
}

AST::Node* Parser::ParseExpression()
{
    AST::Node* left = ParseTerm();

    while (!IsAtEnd()) {
        if (const Token& token = GetCurrentToken();
            token.m_type == TokenType::BinaryOperator && (token.m_value == L"+" || token.m_value == L"-")) {
            const wchar_t op = token.m_value[0];
            Advance();
            AST::Node* right = ParseTerm();
            left = Messerli::Tools::Parser::NodeFactory::CreateOperator(op, left, right);

            //  AST::Visualizer::DisplayAst(left);
        } else {
            break;
        }
    }
    return left;
}

AST::Node* Parser::ParseTerm()
{
    AST::Node* left = ParseExponent();

    while (!IsAtEnd()) {
        const Token& token = GetCurrentToken();

        if (const wchar_t op = token.m_value[0];
            token.m_type == TokenType::BinaryOperator && (op == L'*' || op == L'/' || op == L'÷' || op == L'×' || op == L'∗' || op == L'∙' || op == L'%')) {
            Advance();
            AST::Node* right = ParseExponent();
            left = Messerli::Tools::Parser::NodeFactory::CreateOperator(op, left, right);
        } else {
            break;
        }
    }

    return left;
}

AST::Node* Parser::ParseExponent()
{
    AST::Node* left = ParseFactor();

    while (!IsAtEnd()) {
        const Token& token = GetCurrentToken();

        if (token.m_type == TokenType::BinaryOperator && token.m_value == L"^") {
            Advance();
            AST::Node* right = ParseExponent();
            left = Messerli::Tools::Parser::NodeFactory::CreateOperator(L'^', left, right);
        } else {
            break;
        }
    }

    return left;
}
// Verarbeitet Klammern, Zahlen  und negative Zahlen sowie Fakultät
AST::Node* Parser::ParseFactor()
{
    if (IsAtEnd())
        throw std::runtime_error("Unexpected end of input while parsing factor.");

    AST::Node* node = nullptr;

    if (const Token& token = GetCurrentToken(); token.m_type == TokenType::Number) {
        node = Messerli::Tools::Parser::NodeFactory::CreateNumber(token.m_value);
        Advance();
    } else if (token.m_type == TokenType::LeftParen) {
        Advance();
        node = ParseExpression();

        if (IsAtEnd() || GetCurrentToken().m_type != TokenType::RightParen)
            throw std::runtime_error("Missing closing parenthesis ')'.");

        Advance();
    } else if (token.m_type == TokenType::UnaryOperator && (token.m_value == L"+" || token.m_value == L"-")) {
        wchar_t op = token.m_value[0];
        Advance();

        AST::Node* inner = ParseFactor();

        if (op == L'+') {
            node = inner;
        } else {
            AST::Node* zero = Messerli::Tools::Parser::NodeFactory::CreateNumber(L"0");
            node = Messerli::Tools::Parser::NodeFactory::CreateOperator(L'-', zero, inner);
        }
    } else {
        throw std::runtime_error("Unexpected token in factor");
    }

    return ParseFakultaet(node);
}

AST::Node* Parser::ParseFakultaet(AST::Node* node)
{
    while (!IsAtEnd()) {
        if (const Token& t = GetCurrentToken();
            t.m_type == TokenType::PostfixOperator && t.m_value.size() == 1 && t.m_value[0] == L'!') {
            Advance();
            node = Messerli::Tools::Parser::NodeFactory::CreateOperator(L'!', node, nullptr);
            continue;
        }

        break;
    }
    return node;
}
const Token& Parser::GetCurrentToken() const
{
    if (IsAtEnd()) {
        static Token dummy(TokenType::EndOfFile, L"");
        return dummy;
    }
    return m_tokens[m_position];
}

bool Parser::IsAtEnd() const
{
    return m_position >= m_tokens.size();
}

void Parser::Advance()
{
    if (!IsAtEnd()) {
        ++m_position;
    }
}

} // namespace Messerli::Tools::Parser
