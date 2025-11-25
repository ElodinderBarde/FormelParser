#include "Manager/CalculatorAPI.h"

#include "UI/Manager/InputHandler.h"
#include "Parser/Tokenizer.h"
#include "Parser/Parser.h"
#include "AST/MathEngine.h"
#include "Exceptionhandling/wexception.h"

namespace Messerli::Tools::Manager {

std::wstring CalculatorAPI::NarrowToWide(const std::string& s)
{
    return {s.begin(), s.end()};
}

CalculationResult CalculatorAPI::ProcessInput(const std::wstring& rawInput)
{
    CalculationResult out;

    Tools::AST::Node* root = nullptr;

    try {
        Tools::AST::MathEngine engine;
        Tools::Parser::Parser parser;
        Tools::Parser::Tokenizer tokenizer;
        const std::wstring& normalized = UI::InputHandler::NormalizeOperators(rawInput);

        auto tokens = tokenizer.Tokenize(normalized);

        root = parser.Parse(tokens);

        Tools::AST::Result result = engine.Evaluate(root, true);

        out.ok = true;
        out.result = std::move(result);
        out.root = root;

        return out;
    } catch (const Messerli::Exceptions::wexception& ex) {
        out.ok = false;
        out.errorMessage = ex.wwhat();
    } catch (const std::exception& ex) {
        out.ok = false;
        out.errorMessage = NarrowToWide(ex.what());
    } catch (...) {
        out.ok = false;
        out.errorMessage = L"Unbekannter Fehler.";
    }

    if (root) {
        delete root;
        out.root = nullptr;
    }

    return out;
}

} // namespace Messerli::Tools::Manager
