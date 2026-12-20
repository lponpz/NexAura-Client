#include "NexAura/ResourcePackScanner.hpp"
#include <cassert>
#include <filesystem>
#include <fstream>

int main() {
    const auto root = std::filesystem::temp_directory_path() / "nexaura_pack_scan_test";
    std::error_code ec; std::filesystem::remove_all(root, ec);
    std::filesystem::create_directories(root / "FolderPack");
    std::ofstream(root / "FolderPack" / "manifest.json") << "{\"format_version\":2}";
    std::ofstream(root / "Sky.mcpack") << "test";
    std::ofstream(root / "ignore.txt") << "test";
    const auto packs = nex::ResourcePackScanner::scan(root);
    assert(packs.size() == 2);
    assert(packs[0].displayName == "FolderPack" || packs[1].displayName == "FolderPack");
    assert(nex::ResourcePackScanner::looksLikePackFolder(root / "FolderPack"));
    assert(!nex::ResourcePackScanner::looksLikePackFolder(root / "ignore.txt"));
    std::filesystem::remove_all(root, ec);
    return 0;
}
