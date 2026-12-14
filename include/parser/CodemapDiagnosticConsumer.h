#pragma once

#include <string>
#include "clang/Basic/Diagnostic.h"
#include "llvm/ADT/SmallString.h"

class CodemapDiagnosticConsumer : public clang::DiagnosticConsumer {
    public:
        const std::string& getMessages() const {
            return messages;
        }

        void HandleDiagnostic(
            clang::DiagnosticsEngine::Level level,
            const clang::Diagnostic& diagnostic
        ) override;

    private:
        std::string messages;

};