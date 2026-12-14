#include "../../include/parser/CodemapFrontendAction.h"

#include "../../include/parser/CodemapASTConsumer.h"

std::unique_ptr<clang::ASTConsumer> CodemapFrontendAction::CreateASTConsumer(
    clang::CompilerInstance& compiler,
    llvm::StringRef input_file
) {
    return std::make_unique<CodemapASTConsumer>(_visitor);
}