#include "../../include/parser/CodemapDiagnosticConsumer.h"
#include "clang/Basic/SourceManager.h"
#include "clang/Basic/SourceLocation.h"

void CodemapDiagnosticConsumer::HandleDiagnostic(
            clang::DiagnosticsEngine::Level level,
            const clang::Diagnostic& diagnostic
) {
    clang::DiagnosticConsumer::HandleDiagnostic(level, diagnostic);

    if (level == clang::DiagnosticsEngine::Ignored)
        return;

    std::string label {};

    switch(level) {
        case clang::DiagnosticsEngine::Error:
            label = "error";
            break;
        case clang::DiagnosticsEngine::Fatal:
            label = "fatal error";
            break;
        case clang::DiagnosticsEngine::Note:
            label = "note";
            break;
        case clang::DiagnosticsEngine::Remark:
            label = "remark";
            break;
        case clang::DiagnosticsEngine::Warning:
            label = "warning";
            break;
        default:
            break;
    }

    llvm::SmallString<256> buffer;
    diagnostic.FormatDiagnostic(buffer);

    std::string prefix {};

    if (diagnostic.hasSourceManager()) {
        clang::SourceManager& source_manager = diagnostic.getSourceManager();
        clang::SourceLocation location = diagnostic.getLocation();

        if (location.isValid()) {
            clang::PresumedLoc presumed = source_manager.getPresumedLoc(location);

            if (!presumed.isInvalid()) {
                prefix += std::string (presumed.getFilename())
                    + ":" + std::to_string (presumed.getLine())
                    + ":" + std::to_string(presumed.getColumn());
            }
        }
    }

    messages += prefix + ": " + label + ": " + buffer.str().str() + "\n";
}