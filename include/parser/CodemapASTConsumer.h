#pragma once

#include "clang/AST/ASTConsumer.h"
#include "clang/AST/ASTContext.h"
#include "CodemapVisitor.h"

class CodemapASTConsumer : public clang::ASTConsumer {
    public:
        CodemapASTConsumer(CodemapVisitor& visitor)
        : _visitor(visitor)
        {}

        void HandleTranslationUnit(clang::ASTContext& context) override;
    private:
        CodemapVisitor& _visitor;
};