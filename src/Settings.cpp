#include "NexAura/ClientCore.hpp"
#include <fstream>
#include <string>

namespace nex {
// Simple portable key=value settings file helper, intentionally dependency-free.
bool saveSetting(const std::filesystem::path& file, const std::string& key, const std::string& value) {
    std::ofstream out(file, std::ios::app);
    if (!out) return false;
    out << key << "=" << value << "\n";
    return static_cast<bool>(out);
}
}