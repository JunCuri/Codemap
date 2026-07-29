#pragma once

#include <stdexcept>
#include <string>
#include <format>
#include "../types/SymbolID.h"

class GraphException : public std::runtime_error {
    public:
        explicit GraphException(const std::string& error_message)
        : std::runtime_error(error_message) {}
};

class DuplicateSymbolException : public GraphException {
    public:
        explicit DuplicateSymbolException(const std::string& identifier)
        : GraphException("Duplicate symbol. Identifier: " + identifier) {}
};

class SymbolNotFoundException : public GraphException {
    public:
        explicit SymbolNotFoundException(const std::string& identifier)
        : GraphException("Symbol not found. Identifier: " + identifier) {}
};

class DuplicateEdgeException : public GraphException {
    public:
        explicit DuplicateEdgeException(SymbolID source_id, SymbolID target_id)
        : GraphException(std::format("Duplicate symbol. Edge pair: ({}, {})", source_id, target_id)) {}
};

class EdgeNotFoundException : public GraphException {
    public:
        explicit EdgeNotFoundException(SymbolID source_id, SymbolID target_id)
        : GraphException(std::format("Symbol not found. Edge pair: ({}, {})", source_id, target_id)) {}
};

class EdgeWithInvalidSymbolException : public GraphException {
    public:
        explicit EdgeWithInvalidSymbolException(SymbolID source_id, SymbolID target_id)
        : GraphException(std::format("Edge links to Symbol(s) that do not exist. Edge pair: ({}, {})", source_id, target_id)) {}
};