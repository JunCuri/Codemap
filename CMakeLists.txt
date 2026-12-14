cmake_minimum_required(VERSION 3.20)

project(codemap)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(LLVM REQUIRED CONFIG)
find_package(Clang REQUIRED CONFIG)

add_executable(
    codemap
    src/main.cpp
    src/graph/DependencyGraph.cpp
    src/graph/Edge.cpp
    src/graph/RelationshipLayer.cpp
    src/graph/Symbol.cpp
    src/graph/SymbolStorage.cpp
    src/parser/CodemapASTConsumer.cpp
    src/parser/CodemapDiagnosticConsumer.cpp
    src/parser/CodemapFrontendAction.cpp
    src/parser/CodemapFrontendActionFactory.cpp
    src/parser/CodemapVisitor.cpp
    src/parser/ExtractionStorage.cpp
    src/parser/Parser.cpp
    src/parser/PreIdentifierSet.cpp
    src/project/TranslationUnit.cpp
    src/project/TranslationUnitProvider.cpp
)

target_include_directories(codemap PRIVATE
    ${LLVM_INCLUDE_DIRS}
    ${CLANG_INCLUDE_DIRS}
)

add_definitions(${LLVM_DEFINITIONS})

target_link_libraries(
    codemap
    PRIVATE
    clangTooling
    clangFrontend
    clangAST
    clangBasic
)

option(CODEMAP_BUILD_TESTS "Build the codemap fixture tests" ON)

if(CODEMAP_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
