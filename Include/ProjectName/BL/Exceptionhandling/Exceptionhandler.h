#pragma once
#include <string>

#include "AST/Node.h"

namespace Messerli::Exceptions {
/// <summary>
/// Represents the result of a parsing operation.
/// </summary>
struct ParseResult {
    Tools::AST::Node* node;
    bool ok;
    std::wstring error;
};
/// <summary>
/// Handles exceptions that occur during parsing.
/// </summary>
class Exceptionhandler {
  public:
    static std::wstring ProcessInput(const std::wstring& input);
};
} // namespace Messerli::Exceptions
