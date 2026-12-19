#include "NexAura/ModuleSystem.hpp"
#include <algorithm>
#include <cctype>

namespace nex {
ModuleSystem::ModuleSystem() : modules_{
    {"hud_layout","HUD Layout","HUD","Manage the client overlay layout.",true,true},
    {"fps_display","FPS Display","HUD","Show frame-rate readout.",true,true},
    {"coordinates","Coordinates","HUD","Toggle coordinate overlay preference.",false,false},
    {"keystrokes","Keystrokes","HUD","Toggle key-input display preference.",false,false},
    {"cps_counter","CPS Counter","HUD","Toggle clicks-per-second display preference.",false,false},
    {"armor_status","Armor Status","HUD","Toggle armor status overlay preference.",false,false},
    {"health_status","Health Status","HUD","Toggle health status overlay preference.",false,false},
    {"durability_status","Durability Status","HUD","Toggle held-item durability overlay preference.",false,false},
    {"crosshair_style","Crosshair Style","Visuals","Choose custom crosshair presentation.",false,false},
    {"theme_manager","Theme Manager","Visuals","Enable custom theme selection.",false,false},
    {"color_profiles","Color Profiles","Visuals","Manage saved UI color profile preference.",false,false},
    {"low_effects","Low Effects Mode","Performance","Prefer reduced visual effects.",true,true},
    {"frame_limit","Frame Limit","Performance","Enable configurable frame cap.",true,true},
    {"background_pause","Background Pause","Performance","Pause client-side animation while unfocused.",true,true},
    {"animation_control","Animation Control","Performance","Control optional UI animation preference.",false,false},
    {"resource_pack_manager","Resource Pack Manager","Resources","Manage local resource pack list preference.",false,false},
    {"pack_profiles","Pack Profiles","Resources","Switch between saved pack profile preferences.",false,false},
    {"pack_validation","Pack Validation","Resources","Enable pack validation preference.",true,true},
    {"pack_preview","Pack Preview","Resources","Enable pack preview preference.",false,false},
    {"texture_scaling","Texture Scaling","Resources","Configure texture scaling preference.",false,false},
    {"keybind_manager","Keybind Manager","Controls","Manage configurable keybinds.",true,true},
    {"mouse_settings","Mouse Settings","Controls","Store mouse sensitivity preference.",true,true},
    {"input_profiles","Input Profiles","Controls","Switch saved input profile preference.",false,false},
    {"toggle_keys","Toggle Keys","Controls","Configure feature toggle key preferences.",false,false},
    {"accessibility","Accessibility","UI","Enable accessibility options.",true,true},
    {"ui_scale","UI Scale","UI","Configure interface scale preference.",true,true},
    {"notifications","Notifications","UI","Manage client notification preference.",true,true},
    {"compact_mode","Compact Mode","UI","Prefer compact panels and spacing.",false,false},
    {"launcher_profiles","Launcher Profiles","Launcher","Manage launch profile settings.",true,true},
    {"launch_arguments","Launch Arguments","Launcher","Store validated launch argument presets.",false,false},
    {"version_selector","Version Selector","Launcher","Choose supported game version preference.",true,true},
    {"log_viewer","Log Viewer","Tools","Expose local client log viewer preference.",true,true},
    {"diagnostics","Diagnostics","Tools","Enable diagnostic collection and status view.",true,true},
    {"crash_reports","Crash Reports","Tools","Create local crash report preference.",true,true},
    {"config_backup","Config Backup","Tools","Enable configuration backup workflow.",true,true},
    {"config_import_export","Config Import Export","Tools","Import and export settings profiles.",true,true},
    {"session_stats","Session Stats","Tools","Track local session duration and counters.",false,false},
    {"privacy_controls","Privacy Controls","Privacy","Manage optional local telemetry preferences.",true,true},
    {"safe_mode","Safe Mode","Privacy","Start with optional modules disabled.",false,false},
    {"update_checker","Update Checker","Updates","Enable update-check preference.",true,true},
    {"java_server_bridge","Java Server Bridge","Networking","Show Bedrock-to-Java server compatibility guidance; joining Java servers generally requires a server-side Geyser bridge and this catalog toggle does not implement protocol translation.",false,false}
} {}
const std::vector<ModuleInfo>& ModuleSystem::all() const noexcept { return modules_; }
const ModuleInfo* ModuleSystem::find(const std::string& id) const noexcept {
    const auto it=std::find_if(modules_.begin(),modules_.end(),[&](const auto& m){return m.id==id;});
    return it==modules_.end()?nullptr:&*it;
}
bool ModuleSystem::setEnabled(const std::string& id,bool enabled) noexcept {
    auto it=std::find_if(modules_.begin(),modules_.end(),[&](const auto& m){return m.id==id;});
    if(it==modules_.end()) return false;
    it->enabled=enabled; return true;
}
bool ModuleSystem::toggle(const std::string& id) noexcept {
    auto it=std::find_if(modules_.begin(),modules_.end(),[&](const auto& m){return m.id==id;});
    if(it==modules_.end()) return false;
    it->enabled=!it->enabled; return true;
}
void ModuleSystem::resetDefaults() noexcept { for(auto& m:modules_) m.enabled=m.defaultEnabled; }
std::size_t ModuleSystem::enabledCount() const noexcept {
    return static_cast<std::size_t>(std::count_if(modules_.begin(),modules_.end(),[](const auto& m){return m.enabled;}));
}
std::vector<ModuleInfo> ModuleSystem::search(const std::string& text) const {
    auto lower=[](std::string s){std::transform(s.begin(),s.end(),s.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});return s;};
    const auto q=lower(text); std::vector<ModuleInfo> out;
    for(const auto& m:modules_) if(q.empty()||lower(m.id).find(q)!=std::string::npos||lower(m.name).find(q)!=std::string::npos||lower(m.category).find(q)!=std::string::npos||lower(m.description).find(q)!=std::string::npos) out.push_back(m);
    return out;
}
std::vector<std::string> ModuleSystem::categories() const {
    std::vector<std::string> out;
    for(const auto& m:modules_) if(std::find(out.begin(),out.end(),m.category)==out.end()) out.push_back(m.category);
    std::sort(out.begin(),out.end()); return out;
}
}
