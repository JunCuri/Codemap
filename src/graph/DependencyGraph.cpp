#include "../../include/graph/DependencyGraph.h"
#include "../../include/exceptions/GraphException.h"

SymbolID DependencyGraph::insertSymbol(Symbol&& new_symbol) {
    return _symbol_storage.insert(std::move(new_symbol));
}

void DependencyGraph::insertEdge(RelationshipType layer_type, Edge&& new_edge) {

    try {
        _symbol_storage.get(new_edge.getSource());
        _symbol_storage.get(new_edge.getTarget());
    }

    catch (SymbolNotFoundException& e) {
        throw EdgeWithInvalidSymbolException(new_edge.getSource(), new_edge.getTarget());
    }

    return _relationship_layers.at(
        static_cast<std::size_t>(layer_type)
    ).insert(std::move(new_edge));
}

const Symbol& DependencyGraph::getSymbol(CanonicalIdentifierView canonical_identifier) const {
    return _symbol_storage.get(canonical_identifier);
}

const Symbol& DependencyGraph::getSymbol(SymbolID symbol_id) const {
    return _symbol_storage.get(symbol_id);
}

const Edge& DependencyGraph::getEdge(RelationshipType layer_type, SymbolID source_id, SymbolID target_id) const {
    return getRelationshipLayer(layer_type).get(source_id, target_id);
}

const Edge& DependencyGraph::getEdge(RelationshipType layer_type, std::size_t edge_index) const {
    return getRelationshipLayer(layer_type).get(edge_index);
}

const RelationshipLayer& DependencyGraph::getRelationshipLayer(RelationshipType relation_type) const {
    auto layer_index = static_cast<std::size_t>(relation_type);

    return _relationship_layers.at(layer_index);
}

std::size_t DependencyGraph::symbolCount() const {
    return _symbol_storage.symbolCount();
}