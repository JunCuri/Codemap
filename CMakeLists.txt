cmake_minimum_required(VERSION 3.20)

project(clang_playground)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(LLVM REQUIRED CONFIG)
find_package(Clang REQUIRED CONFIG)

add_executable(clang_playground
    src/main.cpp
    src/parser/CodemapVisitor.cpp
)

target_include_directories(clang_playground PRIVATE
    ${LLVM_INCLUDE_DIRS}
    ${CLANG_INCLUDE_DIRS}
)

add_definitions(${LLVM_DEFINITIONS})

target_link_libraries(
    clang_playground
    PRIVATE
    clangTooling
    clangFrontend
    clangAST
    clangBasic
)