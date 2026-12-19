#include "NexAura/ClientCore.hpp"
#include <algorithm>

namespace nex {
ClientCore::ClientCore() : features_{
    {"hud", "Custom HUD", true},
    {"fps_counter", "FPS Counter", true},
    {"pack_manager", "Resource Pack Manager", false},
    {"visual_theme", "Visual Theme", false},
    {"diagnostics", "Diagnostics", true}
} {}

bool ClientCore::setEnabled(const std::string& id, bool enabled) {
    auto it = std::find_if(features_.begin(), features_.end(),
        [&](const Feature& f) { return f.id == id; });
    if (it == features_.end()) return false;
    it->enabled = enabled;
    return true;
}

const std::vector<Feature>& ClientCore::features() const noexcept { return features_; }

std::string ClientCore::status() const {
    return "NexAura core ready; Bedrock runtime adapter not connected.";
}
}