#pragma once
#include <string>
#include <vector>
#include <optional>

namespace nex {
struct ModuleInfo {
    std::string id;
    std::string name;
    std::string category;
    std::string description;
    bool enabled;
    bool defaultEnabled;
};

// Complete app-side module catalog/state controller. Runtime game hooks are deliberately
// outside this class; this API is safe to use in the launcher/settings UI.
class ModuleSystem {
public:
    ModuleSystem();
    const std::vector<ModuleInfo>& all() const noexcept;
    const ModuleInfo* find(const std::string& id) const noexcept;
    bool setEnabled(const std::string& id, bool enabled) noexcept;
    bool toggle(const std::string& id) noexcept;
    void resetDefaults() noexcept;
    std::size_t enabledCount() const noexcept;
    std::vector<ModuleInfo> search(const std::string& text) const;
    std::vector<std::string> categories() const;
private:
    std::vector<ModuleInfo> modules_;
};
}
