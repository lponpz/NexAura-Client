#include "NexAura/Settings.hpp"
#include <cassert>
#include <filesystem>
int main() {
    nex::Settings s;
    assert(s.getBool("hud.enabled"));
    assert(s.getInt("performance.target_fps") == 60);
    assert(s.setBool("hud.fps_counter", false));
    assert(s.setInt("performance.target_fps", 120));
    assert(!s.setInt("performance.target_fps", 999));
    assert(!s.setBool("unknown", true));
    assert(s.setString("visuals.custom_theme", "MidnightBlue"));
    assert(!s.setString("visuals.custom_theme", "bad\nvalue"));
    auto path = std::filesystem::temp_directory_path() / "nexaura-settings-test" / "settings.ini";
    assert(s.save(path));
    nex::Settings loaded; assert(loaded.load(path));
    assert(!loaded.getBool("hud.fps_counter"));
    assert(loaded.getInt("performance.target_fps") == 120);
    assert(loaded.getString("visuals.custom_theme") == "MidnightBlue");
    loaded.resetDefaults(); assert(loaded.getInt("performance.target_fps") == 60);
    std::filesystem::remove_all(path.parent_path());
    return 0;
}
