#include "../../include/parser/CodemapFrontendActionFactory.h"

std::unique_ptr<clang::FrontendAction> CodemapFrontendActionFactory::create() {
    return std::make_unique<CodemapFrontendAction>(_visitor);
}