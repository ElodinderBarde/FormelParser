#include "Exceptionhandling/Exceptionhandler.h"

#include "Parser/Tokenizer.h"
#include "Parser/Parser.h"
#include "AST/MathEngine.h"
#include "Manager/OutputManager.h"

#include "UI/Manager/InputHandler.h"

#include <string>
#include <exception>

namespace Messerli::Exceptions {

std::wstring Exceptionhandler::ProcessInput(const std::wstring& input)
{
    try {
        const std::wstring& normalized = input;

        Messerli::Tools::Parser::Tokenizer tokenizer;

        const auto tokens = tokenizer.Tokenize(normalized);

        Messerli::Tools::Parser::Parser parser;
        const auto ast = parser.Parse(tokens);

        Messerli::Tools::AST::MathEngine evaluator;
        const Tools::AST::Result result = evaluator.Evaluate(ast, true);

        Messerli::Tools::Manager::OutputManager out;
        return out.FormatResult(result);
    } catch (const std::exception& ex) {
        return L"Fehler: " + std::wstring(ex.what(), ex.what() + strlen(ex.what()));
    } catch (...) {
        return L"Fehler: Unbekannter Fehler.";
    }
}

} // namespace Messerli::Exceptions
