#include "NexAura/ClientCore.hpp"
#include <string>

namespace nex {
// Kept lightweight so diagnostics can be called without platform-specific APIs.
std::string diagnosticSummary() {
    return "Core diagnostics: feature registry available; game process integration pending.";
}
}