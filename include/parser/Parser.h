#pragma once

#include <variant>

#include "../project/TranslationUnit.h"
#include "CodemapVisitor.h"
#include "../graph/Edge.h"
#include "../graph/Symbol.h"
#include <string_view>

class Parser {
public:
    Parser() = default;

    std::variant<std::monostate, Symbol, EdgeInformation> produce();
    void accept(TranslationUnit&&);
private:
    CodemapVisitor _visitor;
    std::unique_ptr<TranslationUnit> _current_unit;

    Symbol constructSymbol(std::string_view) const;
};