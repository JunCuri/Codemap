#pragma once

#include <stdexcept>
#include <filesystem>
#include <utility>
#include <string>

class ParsingException : public std::runtime_error {
    public:
        ParsingException(const std::string& error_message, std::filesystem::path source)
        : std::runtime_error(error_message)
        , _source(std::move(source))
        {}

        const std::filesystem::path& getSourcePath() const {
            return _source;
        }

    private:
        std::filesystem::path _source;
};