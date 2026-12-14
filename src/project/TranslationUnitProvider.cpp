#include "../../include/project/TranslationUnitProvider.h"

TranslationUnit TranslationUnitProvider::provide(
    std::filesystem::path source, std::filesystem::path working_dir, std::vector<std::string> arguments
) const {
    return TranslationUnit { std::move(source), std::move(working_dir), std::move(arguments) };
}