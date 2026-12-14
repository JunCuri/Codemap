#pragma once

#include "SymbolID.h"
#include <cstddef>
#include <functional>

struct EdgeKey {
    EdgeKey(SymbolID source_id, SymbolID target_id)
    : _source_id(source_id)
    , _target_id(target_id) {}

    SymbolID _source_id;
    SymbolID _target_id;

    bool operator==(const EdgeKey& other) const {
        return this->_source_id == other._source_id
            && this->_target_id == other._target_id;
    }
};

namespace std {
    template <>
    struct hash<EdgeKey> {
        std::size_t operator()(const EdgeKey&  key) const noexcept {
            std::size_t h1 = std::hash<std::size_t>{}(key._source_id);
            std::size_t h2 = std::hash<std::size_t>{}(key._target_id);

            h1 ^= h2 + 0x9e3779b97f4a7c15 + (h1 << 6) + (h1 >> 2);
            h1 = (h1 ^ (h1 >> 30)) * 0xbf58476d1ce4e5b9;
            h1 = (h1 ^ (h1 >> 27)) * 0x94d049bb133111eb;
            return h1 ^ (h1 >> 31);
        }
    };
}