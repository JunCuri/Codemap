#pragma once

#include "../types/SymbolID.h"

class Edge {
    public:
        Edge(SymbolID source, SymbolID target)
        : _source_id(source)
        , _target_id(target)
        {}

        SymbolID getSource() const;
        SymbolID getTarget() const;

    private:
        SymbolID _source_id;
        SymbolID _target_id;
};