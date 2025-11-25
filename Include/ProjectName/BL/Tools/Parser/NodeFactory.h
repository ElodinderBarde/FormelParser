#pragma once
#include <string>

#include "AST/Node.h"

namespace Messerli::Tools::Parser {
/// <summary>
/// Factory class for creating AST nodes.
/// Provides static methods to create number and operator nodes.
/// </summary>
class NodeFactory {
  public:
    static AST::Node* CreateNumber(const std::wstring& value);

    static AST::Node* CreateOperator(wchar_t symbol, AST::Node* left, AST::Node* right);
};
} // namespace Messerli::Tools::Parser
