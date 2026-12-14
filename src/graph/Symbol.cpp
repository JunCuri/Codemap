#include "../../include/graph/Symbol.h"

SymbolType Symbol::getSymbolType() const {
    return _symbol_type;
}

CanonicalIdentifierView Symbol::getIdentifier() const {
    return _canon_identifier;
}