#pragma once
#include <filesystem>
#include <string>
#include <vector>

namespace nex {
struct ResourcePackEntry {
    std::filesystem::path path;
    std::string displayName;
    bool packaged = false;
};

// Safe discovery only: does not extract, install, or modify game files.
class ResourcePackScanner {
public:
    static std::vector<ResourcePackEntry> scan(const std::filesystem::path& root);
    static bool looksLikePackFolder(const std::filesystem::path& folder);
};
}
