#pragma once

#include <string>

#include "clang/AST/RecursiveASTVisitor.h"

class PreIdentifierSet
{
public:
    PreIdentifierSet(clang::NamedDecl* decl) : _decl(decl) {}
    void prepareQualifiedName();
    void prepareTypeSpecifics();
    std::string prepareAndReturn();

private:
    clang::NamedDecl* _decl;
    std::string _data;

    std::string extractFullTemplateParam(clang::NamedDecl*) const;
};
