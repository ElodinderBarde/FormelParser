#include "AST/Visualizer.h"

#include <sstream>

#include "AST/NumberNode.h"
#include "AST/OperatorNode.h"

namespace Messerli::Tools::AST {

std::wstring Visualizer::ToAsciiTree(const Node* root)
{
    std::wstring out = L"AST-Struktur:\n";
    BuildAscii(root, out, L"", false, 0);
    return out;
}

void Visualizer::BuildAscii(
    const Node* node,
    std::wstring& out,
    const std::wstring& prefix,
    bool isLeft,
    int depth)
{
    if (!node) {
        out += prefix + L"(null)\n";
        return;
    }

    std::wstring levelColor =
        depth == 0 ? Color::Blue0 : depth == 1 ? Color::Blue1
                                : depth != 2   ? Color::Blue2
                                               : Color::Blue2;

    // Kopfzeile
    std::wstring connector = isLeft ? L" ) ====== " : L"X====== ";
    out += prefix + connector;
    std::wstring nodeColor = Color::Grey;

    if (node->IsNumber()) {
        nodeColor = Color::Grey;

        const auto* num = dynamic_cast<const NumberNode*>(node);
        out += levelColor + connector + nodeColor + std::to_wstring(num->GetValue()) + Color::Reset + L"\n";
        return;
    }

    else if (node->IsOperator()) {
        auto op = dynamic_cast<const OperatorNode*>(node);
        wchar_t symbol = op->GetOperator();
        out += L"\n";

        switch (symbol) {
            case '*': nodeColor = Color::Red; break;
            case '/': nodeColor = Color::LightRed; break;
            case '+': nodeColor = Color::Green; break;
            case '-': nodeColor = Color::LightGreen; break;
            default:;
        }

        out += levelColor + connector + nodeColor + symbol + Color::Reset + L"\n";

        // naechste Praefixe
        std::wstring newPrefixLeft = prefix + (isLeft ? L"     " : L"|    \n|    ");
        std::wstring newPrefixRight = prefix + (isLeft ? L"     " : L"|    \n|    ");

        BuildAscii(op->GetLeft(), out, newPrefixLeft, true, depth);
        BuildAscii(op->GetRight(), out, newPrefixRight, false, depth);
    }
}

} // namespace Messerli::Tools::AST
