#pragma once

#include <memory>

#include "clang/AST/RecursiveASTVisitor.h"
#include "ExtractionStorage.h"

class ExtractedInformation;

class CodemapVisitor
    : public clang::RecursiveASTVisitor<CodemapVisitor>
{
public:
    bool VisitFunctionDecl(clang::FunctionDecl* decl);
    bool TraverseFunctionDecl(clang::FunctionDecl* decl);
    bool VisitCXXRecordDecl(clang::CXXRecordDecl* decl);

    bool VisitCallExpr(clang::CallExpr* expr);

    std::unique_ptr<ExtractedInformation> Consume();

private:
    ExtractionStorage _current_information_queue;
    CanonicalIdentifier _current_function;
};