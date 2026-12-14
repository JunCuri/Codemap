#include "../../include/parser/CodemapVisitor.h"
#include "../../include/parser/PreIdentifierSet.h"

bool CodemapVisitor::VisitFunctionDecl(clang::FunctionDecl* decl)
{
    _current_information_queue.push(
        std::make_unique<SymbolInformation>(
            SymbolInformation{ (PreIdentifierSet { decl }).prepareAndReturn() }
        ) 
    );

    return true;
}

bool CodemapVisitor::TraverseFunctionDecl(clang::FunctionDecl* decl)
{
    auto previous_function = _current_function;

    _current_function = (PreIdentifierSet { decl }).prepareAndReturn();

    bool result = 
        clang::RecursiveASTVisitor<CodemapVisitor>
            ::TraverseFunctionDecl(decl);

    _current_function = previous_function;

    return result;
}

bool CodemapVisitor::VisitCXXRecordDecl(clang::CXXRecordDecl* decl)
{
    _current_information_queue.push(
        std::make_unique<SymbolInformation>(
            SymbolInformation{ (PreIdentifierSet { decl }).prepareAndReturn() }
        ) 
    );

    return true;
}

// ------------------------------ Expr / Relationships ---------------------------------------------//

bool CodemapVisitor::VisitCallExpr(clang::CallExpr* expr)
{
    clang::FunctionDecl* callee = expr->getDirectCallee();

    if (!callee || _current_function.empty()) {
        return true;
    }

    _current_information_queue.push(
        std::make_unique<EdgeInformation>(
            EdgeInformation{ _current_function, (PreIdentifierSet { callee }).prepareAndReturn() }
        )
    );

    return true;
}

std::unique_ptr<ExtractedInformation> CodemapVisitor::Consume()
{
    return _current_information_queue.pop_and_return();
}