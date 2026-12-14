#include "../../include/parser/CodemapASTConsumer.h"

void CodemapASTConsumer::HandleTranslationUnit(clang::ASTContext& context) {
    _visitor.TraverseDecl(context.getTranslationUnitDecl());
}