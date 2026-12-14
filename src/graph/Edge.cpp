#include "../../include/graph/Edge.h"

SymbolID Edge::getSource() const {
    return _source_id;
}

SymbolID Edge::getTarget() const {
    return _target_id;
}