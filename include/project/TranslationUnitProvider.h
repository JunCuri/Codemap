#pragma once

#include "TranslationUnit.h"

class TranslationUnitProvider {
    public:
        TranslationUnitProvider() = default;

        TranslationUnit provide(std::filesystem::path source, std::filesystem::path working_dir, std::vector<std::string> arguments) const;
    private:
};