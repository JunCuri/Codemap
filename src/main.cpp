#include <filesystem>
#include <iostream>
#include <string>
#include <variant>
#include <vector>
#include "../include/types/Identifiers.h"
#include "../include/graph/DependencyGraph.h"
#include "../include/exceptions/ParsingException.h"
#include "../include/parser/Parser.h"
#include "../include/project/TranslationUnitProvider.h"

namespace {

constexpr int EXIT_PARSE_FAILURE = 1;
constexpr int EXIT_USAGE_ERROR = 2;

void printUsage(const char* program) {
    std::cerr << "Usage: " << program << " <source-file> [compiler-args...]\n"
              << "  <source-file>      C++ translation unit to analyze\n"
              << "  [compiler-args...] extra arguments forwarded to Clang (default: -std=c++20)\n";
}

}

int main(int argc, char** argv) {
    const char* program = argc > 0 ? argv[0] : "codemap";

    if (argc < 2) {
        printUsage(program);
        return EXIT_USAGE_ERROR;
    }

    const std::string first_argument { argv[1] };

    if (first_argument == "-h" || first_argument == "--help") {
        printUsage(program);
        return 0;
    }

    std::error_code error;
    const std::filesystem::path source = std::filesystem::absolute(first_argument, error);

    if (error || !std::filesystem::is_regular_file(source, error)) {
        std::cerr << "codemap: source file not found: " << first_argument << "\n";
        return EXIT_USAGE_ERROR;
    }

    // Later -std flags override earlier ones, so callers can still pick a standard.
    std::vector<std::string> arguments = { "-std=c++20" };
    for (int i = 2; i < argc; ++i)
        arguments.emplace_back(argv[i]);

    DependencyGraph graph;
    TranslationUnitProvider provider {};
    Parser parser {};

    bool failed { false };

    try {
        parser.accept(
            provider.provide(
                source,
                std::filesystem::current_path(),
                arguments
            )
        );
    } catch (const ParsingException& e) {
        std::cerr << e.what() << " - in " << e.getSourcePath() << "\n";
        failed = true;
    }

    size_t count {};

    while (true) {
        std::variant<std::monostate, Symbol, EdgeInformation> result = parser.produce();

        if (std::holds_alternative<std::monostate>(result))
            break;

        ++count;

        std::string record {};

        std::visit([&](const auto& element) {
            using T = std::decay_t<decltype(element)>;

            if constexpr (std::is_same_v<T, Symbol>) {
                record += "Symbol | Type: " + string(element.getSymbolType()) + " | Identifier: ";
                record += element.getIdentifier();
            } else if constexpr (std::is_same_v<T, EdgeInformation>) {
                record += "Edge | Source: " + element._source + ", Target: " + element._target;
            }
        }, result);

        std::cout << "Record #" << count << ": " << record << "\n";
    }

    return failed ? EXIT_PARSE_FAILURE : 0;
}
