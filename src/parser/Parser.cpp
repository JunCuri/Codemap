#include "../../include/parser/Parser.h"

#include "clang/Tooling/CompilationDatabase.h"
#include "clang/Tooling/Tooling.h"
#include <vector>
#include <string>
#include <type_traits>

#include "../../include/parser/CodemapFrontendActionFactory.h"
#include "../../include/parser/CodemapDiagnosticConsumer.h"
#include "../../include/exceptions/ParsingException.h"

std::variant<std::monostate, Symbol, EdgeInformation> Parser::produce()
{
    auto extracted { _visitor.Consume() };
    std::variant<std::monostate, Symbol, EdgeInformation> result;

    if (auto symbol_info = dynamic_cast<SymbolInformation*>(extracted.get()))
    {
        result = constructSymbol(symbol_info->_identifier);
    }

    else if (auto edge_info = dynamic_cast<EdgeInformation*>(extracted.get()))
    {
        result = EdgeInformation { edge_info->_source, edge_info->_target };
    }

    return result;
}

Symbol Parser::constructSymbol(std::string_view symbol_info) const
{
    SymbolType type;

    switch (symbol_info.at(0))
    {
    case 'F':
        type = SymbolType::FUNCTION;
        break;
    case 'C':
    case 'S':
    case 'U':
        type = SymbolType::CLASS;
        break;
    }

    return Symbol { type, symbol_info };
}

void Parser::accept(TranslationUnit&& unit) {
    _current_unit = std::make_unique<TranslationUnit>(
        std::move(unit)
    );

    clang::tooling::FixedCompilationDatabase database(
        _current_unit->getWorkingDir().string(),
        _current_unit->getArguments()
    );

    std::vector<std::string> source_paths =
        { _current_unit->getSourcePath().string() };

    CodemapDiagnosticConsumer diagnostic_consumer {};

    clang::tooling::ClangTool tool(
        database, source_paths
    );

    CodemapFrontendActionFactory factory(_visitor);

    tool.setDiagnosticConsumer(&diagnostic_consumer);

    int result = tool.run(&factory);

    if (result) {
        if (diagnostic_consumer.getMessages().empty())
            throw ParsingException("Clang execution failed without diagnostics.", _current_unit->getSourcePath());
        
        throw ParsingException(diagnostic_consumer.getMessages(), _current_unit->getSourcePath());
    }
}