#pragma once

#include <filesystem>
#include <vector>
#include <string>
#include <utility>

class TranslationUnit {
    public:
        TranslationUnit(std::filesystem::path source_path, std::filesystem::path working_dir, std::vector<std::string> arguments)
        : _source_path(std::move(source_path))
        , _working_dir(std::move(working_dir))
        , _arguments(std::move(arguments))
        {}

        const std::filesystem::path& getSourcePath() const { return _source_path; }
        const std::filesystem::path& getWorkingDir() const { return _working_dir; }
        const std::vector<std::string>& getArguments() const { return _arguments; }

    private:
        std::filesystem::path _source_path;
        std::filesystem::path _working_dir;
        std::vector<std::string> _arguments;
};