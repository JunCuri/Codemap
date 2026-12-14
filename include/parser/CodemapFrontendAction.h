#pragma once

#include <memory>
#include "clang/Frontend/FrontendAction.h"
#include "CodemapVisitor.h"

class CodemapFrontendAction : public clang::ASTFrontendAction {
    public:
        CodemapFrontendAction(CodemapVisitor& visitor)
        : _visitor(visitor)
        {}

        std::unique_ptr<clang::ASTConsumer> CreateASTConsumer(
            clang::CompilerInstance& compiler,
            llvm::StringRef input_file
        ) override;
    private:
        CodemapVisitor& _visitor;
};