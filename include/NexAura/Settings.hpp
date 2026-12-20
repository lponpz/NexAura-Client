#pragma once
#include <filesystem>
#include <map>
#include <string>

namespace nex {
// Persistent user-config module. Stores client preferences only; no game runtime hooks.
class Settings {
public:
    Settings();
    bool load(const std::filesystem::path& file);
    bool save(const std::filesystem::path& file) const;
    void resetDefaults();
    bool getBool(const std::string& key) const;
    int getInt(const std::string& key) const;
    std::string getString(const std::string& key) const;
    bool setBool(const std::string& key, bool value);
    bool setInt(const std::string& key, int value);
    bool setString(const std::string& key, const std::string& value);
    bool contains(const std::string& key) const;
    bool setPath(const std::string& key, const std::filesystem::path& value);
    std::filesystem::path getPath(const std::string& key) const;
    const std::map<std::string, std::string>& values() const noexcept;
private:
    enum class Type { Boolean, Integer, String };
    struct Rule { Type type; std::string fallback; int min; int max; };
    static const std::map<std::string, Rule>& schema();
    static bool validString(const std::string& value);
    std::map<std::string, std::string> values_;
};
}
