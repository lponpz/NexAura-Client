#include "NexAura/Settings.hpp"
#include <charconv>
#include <fstream>
#include <system_error>

namespace nex {
const std::map<std::string, Settings::Rule>& Settings::schema() {
    static const std::map<std::string, Rule> rules{
        {"hud.enabled", {Type::Boolean, "true", 0, 1}},
        {"hud.fps_counter", {Type::Boolean, "true", 0, 1}},
        {"visuals.low_effects", {Type::Boolean, "true", 0, 1}},
        {"visuals.custom_theme", {Type::String, "NexAuraDark", 0, 0}},
        {"performance.target_fps", {Type::Integer, "60", 30, 240}},
        {"performance.animations", {Type::Boolean, "false", 0, 1}},
        {"packs.auto_apply", {Type::Boolean, "false", 0, 1}},
        {"paths.install_dir", {Type::String, "", 0, 0}},
        {"paths.minecraft_dir", {Type::String, "", 0, 0}}
    };
    return rules;
}
Settings::Settings() { resetDefaults(); }
void Settings::resetDefaults() {
    values_.clear();
    for (const auto& [key, rule] : schema()) values_[key] = rule.fallback;
}
bool Settings::validString(const std::string& value) {
    return value.find_first_of("\r\n=") == std::string::npos && value.size() <= 128;
}
bool Settings::contains(const std::string& key) const { return values_.contains(key); }
bool Settings::setPath(const std::string& key, const std::filesystem::path& value) {
    const auto it = schema().find(key);
    if (it == schema().end() || it->second.type != Type::String) return false;
    const auto text = value.u8string();
    std::string utf8(reinterpret_cast<const char*>(text.data()), text.size());
    if (!validString(utf8)) return false;
    values_[key] = utf8;
    return true;
}
std::filesystem::path Settings::getPath(const std::string& key) const {
    return std::filesystem::u8path(getString(key));
}
const std::map<std::string, std::string>& Settings::values() const noexcept { return values_; }(const std::string& key, const std::filesystem::path& value) {\n    const auto it = schema().find(key); if (it == schema().end() || it->second.type != Type::String) return false;\n    const auto text = value.u8string();\n    std::string utf8(reinterpret_cast<const char*>(text.data()), text.size());\n    if (!validString(utf8)) return false; values_[key] = utf8; return true;\n}\nstd::filesystem::path Settings::getPath(const std::string& key) const { return std::filesystem::u8path(getString(key)); }
const std::map<std::string, std::string>& Settings::values() const noexcept { return values_; }
bool Settings::getBool(const std::string& key) const {
    auto it = values_.find(key); return it != values_.end() && it->second == "true";
}
int Settings::getInt(const std::string& key) const {
    auto it = values_.find(key); if (it == values_.end()) return 0;
    int value = 0; auto [ptr, ec] = std::from_chars(it->second.data(), it->second.data()+it->second.size(), value);
    return ec == std::errc{} && ptr == it->second.data()+it->second.size() ? value : 0;
}
std::string Settings::getString(const std::string& key) const {
    auto it = values_.find(key); return it == values_.end() ? std::string{} : it->second;
}
bool Settings::setBool(const std::string& key, bool value) {
    auto it = schema().find(key); if (it == schema().end() || it->second.type != Type::Boolean) return false;
    values_[key] = value ? "true" : "false"; return true;
}
bool Settings::setInt(const std::string& key, int value) {
    auto it = schema().find(key); if (it == schema().end() || it->second.type != Type::Integer || value < it->second.min || value > it->second.max) return false;
    values_[key] = std::to_string(value); return true;
}
bool Settings::setString(const std::string& key, const std::string& value) {
    auto it = schema().find(key); if (it == schema().end() || it->second.type != Type::String || !validString(value)) return false;
    values_[key] = value; return true;
}
bool Settings::load(const std::filesystem::path& file) {
    std::ifstream in(file); if (!in) return false;
    Settings candidate; std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;
        const auto split = line.find('='); if (split == std::string::npos) continue;
        const auto key = line.substr(0, split), value = line.substr(split + 1);
        const auto rule = schema().find(key); if (rule == schema().end()) continue;
        switch (rule->second.type) {
        case Type::Boolean: if (value == "true" || value == "false") candidate.values_[key] = value; break;
        case Type::Integer: {
            int number{}; auto [ptr, ec] = std::from_chars(value.data(), value.data()+value.size(), number);
            if (ec == std::errc{} && ptr == value.data()+value.size() && number >= rule->second.min && number <= rule->second.max) candidate.values_[key] = value;
            break;
        }
        case Type::String: if (validString(value)) candidate.values_[key] = value; break;
        }
    }
    if (in.bad()) return false;
    values_ = std::move(candidate.values_); return true;
}
bool Settings::save(const std::filesystem::path& file) const {
    std::error_code ec; if (!file.parent_path().empty()) std::filesystem::create_directories(file.parent_path(), ec);
    if (ec) return false;
    auto temp = file; temp += ".tmp";
    { std::ofstream out(temp, std::ios::trunc); if (!out) return false;
      out << "# NexAura settings - unknown keys are ignored\n";
      for (const auto& [key, value] : values_) out << key << '=' << value << '\n';
      out.flush(); if (!out) { std::filesystem::remove(temp, ec); return false; } }
    std::filesystem::rename(temp, file, ec);
    if (ec) { std::filesystem::remove(file, ec); ec.clear(); std::filesystem::rename(temp, file, ec); }
    if (ec) { std::filesystem::remove(temp, ec); return false; }
    return true;
}
}
