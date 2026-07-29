#pragma once

#include "../types/SymbolType.h"
#include "../types/Identifiers.h"
#include "../types/Paths.h"


class Symbol {
    public:
        Symbol(SymbolType type, RelativePathView path, CanonicalIdentifierView identifier)
        : _symbol_type(type)
        , _relative_path(path)
        , _canon_identifier(identifier)
        {}

        SymbolType getSymbolType() const;
        RelativePathView getRelativePath() const;
        CanonicalIdentifierView getIdentifier() const;

    private:
        SymbolType _symbol_type;
        RelativePath _relative_path;
        CanonicalIdentifier _canon_identifier;
};