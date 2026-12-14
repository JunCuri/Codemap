#pragma once

#include <array>
#include <algorithm>
#include "SymbolStorage.h"
#include "RelationshipLayer.h"

class DependencyGraph {
    public:
        DependencyGraph() = default;

        SymbolID insertSymbol(Symbol&&);
        void insertEdge(RelationshipType layer_type, Edge&&);

        const Symbol& getSymbol(CanonicalIdentifierView canonical_identifier) const;
        const Symbol& getSymbol(SymbolID symbol_id) const;

        const Edge& getEdge(RelationshipType layer_type, SymbolID source_id, SymbolID target_id) const;
        const Edge& getEdge(RelationshipType layer_type, std::size_t index) const;

        const RelationshipLayer& getRelationshipLayer(RelationshipType relation_type) const;

        std::size_t symbolCount() const;
    private:
        SymbolStorage _symbol_storage;
        RelationshipLayers _relationship_layers;
};