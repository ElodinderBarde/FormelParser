#include "Parser/NodeFactory.h"
#include "AST/Node.h"
#include "AST/NumberNode.h"
#include "AST/OperatorNode.h"

namespace Messerli::Tools::Parser {

AST::Node* NodeFactory::CreateNumber(const std::wstring& value)
{
    double numberValue = std::stod(value);
    return new AST::NumberNode(numberValue);
}

AST::Node* NodeFactory::CreateOperator(const wchar_t symbol, AST::Node* left, AST::Node* right)
{
    return new AST::OperatorNode(symbol, left, right);
}
} // namespace Messerli::Tools::Parser