#pragma once

#include <string>

enum class SymbolType {
    FUNCTION, CLASS
};

inline std::string string(SymbolType type) {
    switch(type) {
        case SymbolType::FUNCTION:
            return "FUNCTION";
        case SymbolType::CLASS:
            return "CLASS";
    }

    return "";
}