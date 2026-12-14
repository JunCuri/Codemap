#pragma once

#include "../types/SymbolType.h"
#include "../types/Identifiers.h"
#include "../types/Paths.h"


class Symbol {
    public:
        Symbol(SymbolType type, CanonicalIdentifierView identifier)
        : _symbol_type(type)
        , _canon_identifier(identifier)
        {}

        SymbolType getSymbolType() const;
        CanonicalIdentifierView getIdentifier() const;

    private:
        SymbolType _symbol_type;
        CanonicalIdentifier _canon_identifier;
};