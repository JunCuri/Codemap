#pragma once

#include <unordered_map>
#include <vector>
#include "Edge.h"
#include "../types/RelationshipTypes.h"
#include "../types/EdgeKey.h"
#include "../types/StorageSize.h"

class RelationshipLayer {
    public:
        RelationshipLayer() = default;

        void insert(Edge&&);

        const Edge& get(std::size_t) const;
        const Edge& get(SymbolID, SymbolID) const;

        StorageSize edgeCount() const;

    private:
        std::vector<Edge> _edges;
        std::unordered_map<EdgeKey, std::size_t> _edge_index;
};

using RelationshipLayers = std::array<RelationshipLayer, static_cast<std::size_t>(RelationshipType::Count)>;