#pragma once

#include "TranslationUnit.h"
#include "../parser/Parser.h"

class TranslationUnitProvider {
    public:
        TranslationUnitProvider() = default;

        void request();

        void prepare();

        TranslationUnit provide(const Parser&) const;
    private:
        TranslationUnit held_unit;
};