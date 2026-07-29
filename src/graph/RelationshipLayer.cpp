#include "../../include/graph/RelationshipLayer.h"
#include "../../include/exceptions/GraphException.h"

void RelationshipLayer::insert(Edge&& edge) {
    auto source_id = edge.getSource();
    auto target_id = edge.getTarget();
    auto index = edgeCount();
    auto key = EdgeKey(source_id, target_id);

    if (!_edge_index.try_emplace(key, index).second)
        throw DuplicateEdgeException(source_id, target_id);

    try {
        _edges.push_back(std::move(edge));
    }

    catch (...) {
        _edge_index.erase(key);

        throw;
    }
}

const Edge& RelationshipLayer::get(std::size_t index) const {
    return _edges.at(index);
}

const Edge& RelationshipLayer::get(SymbolID source_id, SymbolID target_id) const {
    auto edge_it = _edge_index.find(EdgeKey(source_id, target_id));

    if (edge_it == _edge_index.end())
        throw EdgeNotFoundException(source_id, target_id);

    return get(edge_it->second);
}

StorageSize RelationshipLayer::edgeCount() const {
    return _edges.size();
}