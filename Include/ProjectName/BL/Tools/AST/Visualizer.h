#pragma once
#include <iostream>
#include "Node.h"
#include "NumberNode.h"
#include "OperatorNode.h"

namespace Messerli::Tools::AST {

/// <summary>
/// Visualizes the abstract syntax tree (AST) by printing its structure.
/// </summary>
class Visualizer {
  public:
    static void PrintNode(const Node* node, const std::wstring& indent, bool isLast)
    {
        if (!node) {
            std::wcout << indent << (isLast ? L"(====  " : L"+====  ") << L"(null)\n";
            return;
        }

        std::wstring prefix = indent + (isLast ? L"(====  " : L"+====  ");

        if (node->IsNumber()) {
            auto* num = dynamic_cast<const NumberNode*>(node);
            std::wcout << prefix << num->GetValue() << L"\n";
        } else if (node->IsOperator()) {
            auto* op = dynamic_cast<const OperatorNode*>(node);
            std::wcout << prefix << op->GetOperator() << L"\n";

            PrintNode(op->GetLeft(), indent + (isLast ? L"    " : L"|   "), false);
            PrintNode(op->GetRight(), indent + (isLast ? L"    " : L"|   "), true);
        }
    }

    static void DisplayAst(const Node* root)
    {
        std::wcout << L"\nAST-Struktur:\n";
        PrintNode(root, L"", true);
    }

    static std::wstring ToAsciiTree(const Node* root);

  private:
    static void BuildAscii(
        const Node* node,
        std::wstring& out,
        const std::wstring& prefix,
        bool isLeft,
        int depth);
};

namespace Color {
const std::wstring Reset = L"\x1B[0m";

const std::wstring Blue0 = L"\x1B[34m";
const std::wstring Blue1 = L"\x1B[94m";
const std::wstring Blue2 = L"\x1B[96m";

const std::wstring Red = L"\x1B[31m";
const std::wstring LightRed = L"\x1B[91m";
const std::wstring Green = L"\x1B[32m";
const std::wstring LightGreen = L"\x1B[92m";
const std::wstring Magenta = L"\x1B[35m";
const std::wstring Grey = L"\x1B[37m";
} // namespace Color

}; // namespace Messerli::Tools::AST
