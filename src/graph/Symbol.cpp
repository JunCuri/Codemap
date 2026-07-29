#include "../../include/graph/symbol.h"

SymbolType Symbol::getSymbolType() const {
    return _symbol_type;
}

RelativePathView Symbol::getRelativePath() const {
    return _relative_path;
}

CanonicalIdentifierView Symbol::getIdentifier() const {
    return _canon_identifier;
}