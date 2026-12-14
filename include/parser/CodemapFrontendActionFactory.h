#pragma once

#include "clang/Tooling/Tooling.h"
#include "CodemapFrontendAction.h"
#include "CodemapVisitor.h"
#include <memory>

class CodemapFrontendActionFactory : public clang::tooling::FrontendActionFactory {
    public:
        CodemapFrontendActionFactory(CodemapVisitor& visitor)
        : _visitor(visitor)
        {}

        std::unique_ptr<clang::FrontendAction> create() override;
    private:
        CodemapVisitor& _visitor;
};