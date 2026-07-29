#pragma once

#include <vector>
#include <unordered_map>
#include "Symbol.h"
#include "../types/StorageSize.h"
#include "../types/SymbolID.h"
#include "../types/Identifiers.h"


class SymbolStorage {
    public:
        SymbolStorage() = default;

        SymbolID insert(Symbol&&);
        
        const Symbol& get(SymbolID) const;
        const Symbol& get(CanonicalIdentifierView) const;

        SymbolID getID(CanonicalIdentifierView) const;

        StorageSize symbolCount() const;

    private:
        std::unordered_map<CanonicalIdentifier, SymbolID> _canonical_index;
        std::vector<Symbol> _symbols;
};