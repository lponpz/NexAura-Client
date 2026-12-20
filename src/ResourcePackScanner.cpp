#include "NexAura/ResourcePackScanner.hpp"
#include <algorithm>
#include <cctype>
#include <system_error>

namespace nex {
namespace {
std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}
bool packExtension(const std::filesystem::path& p) {
    const auto ext = lower(p.extension().string());
    return ext == ".mcpack" || ext == ".mcaddon" || ext == ".mcworld" || ext == ".zip";
}
}
bool ResourcePackScanner::looksLikePackFolder(const std::filesystem::path& folder) {
    std::error_code ec;
    if (!std::filesystem::is_directory(folder, ec) || ec) return false;
    return std::filesystem::is_regular_file(folder / "manifest.json", ec) && !ec;
}
std::vector<ResourcePackEntry> ResourcePackScanner::scan(const std::filesystem::path& root) {
    std::vector<ResourcePackEntry> found;
    std::error_code ec;
    if (!std::filesystem::is_directory(root, ec) || ec) return found;
    std::filesystem::directory_iterator it(root, std::filesystem::directory_options::skip_permission_denied, ec), end;
    for (; !ec && it != end; it.increment(ec)) {
        const auto p = it->path();
        std::error_code itemEc;
        if (it->is_regular_file(itemEc) && !itemEc && packExtension(p)) {
            found.push_back({p, p.stem().string(), true});
        } else if (it->is_directory(itemEc) && !itemEc && looksLikePackFolder(p)) {
            found.push_back({p, p.filename().string(), false});
        }
    }
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) {
        return lower(a.displayName) < lower(b.displayName);
    });
    return found;
}
}
