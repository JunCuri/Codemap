#include "../../include/graph/SymbolStorage.h"
#include "../../include/exceptions/GraphException.h"

SymbolID SymbolStorage::insert(Symbol&& symbol) {
    auto new_canonical_identifier = CanonicalIdentifier {symbol.getIdentifier()};
    auto new_id = symbolCount();

    if(!_canonical_index.try_emplace(new_canonical_identifier, new_id).second)
        throw DuplicateSymbolException(new_canonical_identifier);

    try {
        _symbols.push_back(std::move(symbol));
    }

    catch(...) {
        _canonical_index.erase(new_canonical_identifier);

        throw;
    }
    
    return new_id;
}
        
const Symbol& SymbolStorage::get(SymbolID symbol_id) const {
    return _symbols.at(symbol_id);
}

const Symbol& SymbolStorage::get(CanonicalIdentifierView canonical_identifier) const {
    return get(getID(canonical_identifier));
}

SymbolID SymbolStorage::getID(CanonicalIdentifierView canonical_identifier) const {
    auto identifier = std::string {canonical_identifier};
    auto symbol_it = _canonical_index.find(identifier);
    
    if (symbol_it == _canonical_index.end())
        throw SymbolNotFoundException(identifier);

    return symbol_it->second;
}

StorageSize SymbolStorage::symbolCount() const {
    return _symbols.size();
}