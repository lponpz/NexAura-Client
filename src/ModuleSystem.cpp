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
    {"java_server_bridge","Java Server Bridge","Networking","Show Bedrock-to-Java server compatibility guidance; joining Java servers generally requires a server-side Geyser bridge and this catalog toggle does not implement protocol translation.",false,false},
{"crosshair_color","Crosshair Color","Visuals","Store a selectable crosshair color value in module settings; no live render hook yet.",false,false},
    {"screen_effects","Screen Effects Preset","Visuals","Choose a saved screen-effect preset for future runtime integration.",false,false},
    {"visual_profile_switcher","Visual Profile Switcher","Visuals","Select and track a named visual profile in client state.",false,false},
    {"particle_preference","Particle Preference","Visuals","Save a preferred particle display level for runtime integration.",false,false},
    {"sky_theme","Sky Theme Preference","Visuals","Save a sky appearance preset; Bedrock rendering is not altered yet.",false,false},
    {"fps_graph","FPS Graph Preference","HUD","Enable the preference for a future live frame-time graph.",false,false},
    {"ping_display","Ping Display Preference","HUD","Enable the preference for a future network-latency readout.",false,false},
    {"clock_display","Clock Display Preference","HUD","Toggle a local clock HUD preference.",false,false},
    {"session_timer","Session Timer","HUD","Track the preference for an elapsed session timer.",false,false},
    {"compact_hud","Compact HUD Preset","HUD","Select a compact HUD layout preset in module state.",false,false},
    {"hud_color_profile","HUD Color Profile","HUD","Select a named HUD color preset in module state.",false,false},
    {"screen_safe_area","Screen Safe Area","HUD","Store HUD edge-padding preference for future renderer.",false,false},
    {"chat_scale","Chat Scale Preference","UI","Store a chat UI scale value for future interface integration.",false,false},
    {"menu_animation","Menu Animation Preference","UI","Save menu animation on/off state for client UI.",false,false},
    {"font_profile","Font Profile","UI","Select a named interface font preference.",false,false},
    {"sound_notifications","Sound Notifications","UI","Toggle local UI notification sound preference.",false,false},
    {"colorblind_palette","Colorblind Palette","UI","Choose a high-contrast palette preference.",false,false},
    {"reduced_motion","Reduced Motion","UI","Store reduced-motion preference for NexAura UI.",false,false},
    {"language_selector","Language Selector","UI","Select the preferred client UI language.",false,false},
    {"tooltip_control","Tooltip Control","UI","Save tooltip display and delay preferences.",false,false},
    {"launcher_memory_profile","Memory Profile","Launcher","Choose a saved launcher memory allocation preset; does not alter Bedrock runtime yet.",false,false},
    {"launcher_game_directory","Game Directory Profile","Launcher","Store the selected game-directory path in launcher profile state.",false,false},
    {"launcher_quick_launch","Quick Launch Preference","Launcher","Toggle the quick-launch preference in app state.",false,false},
    {"launcher_mod_check","Launcher File Check","Launcher","Enable a future launcher integrity-check workflow preference.",false,false},
    {"launcher_news","Launcher News Panel","Launcher","Toggle launcher news panel preference.",false,false},
    {"launcher_account_profiles","Account Profile Manager","Launcher","Track named account profile slots without handling credentials.",false,false},
    {"launcher_download_queue","Download Queue Preference","Launcher","Enable download queue UI preference; downloads are not implemented yet.",false,false},
    {"launcher_repair","Launcher Repair Tool","Launcher","Enable repair workflow preference; game-file repair is not implemented yet.",false,false},
    {"launcher_install_status","Install Status Panel","Launcher","Toggle installation status panel preference.",false,false},
    {"launcher_startup","Startup Behavior","Launcher","Choose saved launcher startup behavior.",false,false},
    {"pack_sorting","Pack Sorting","Resources","Choose a resource-pack list sorting preference.",false,false},
    {"pack_favorites","Pack Favorites","Resources","Track favorite pack IDs in client module state.",false,false},
    {"pack_conflicts","Pack Conflict Report","Resources","Enable a future resource-pack conflict report preference.",false,false},
    {"pack_size_filter","Pack Size Filter","Resources","Store a preferred pack-size filter value.",false,false},
    {"pack_search","Pack Search Preference","Resources","Toggle resource-pack search panel preference.",false,false},
    {"pack_recent","Recent Packs","Resources","Track recent pack selection preference; pack loading is not connected.",false,false},
    {"pack_thumbnail","Pack Thumbnail View","Resources","Choose thumbnail/list display preference for pack browser.",false,false},
    {"pack_metadata","Pack Metadata Panel","Resources","Toggle metadata panel preference in pack browser.",false,false},
    {"pack_safe_mode","Safe Pack Mode","Resources","Prefer cautious pack workflow; no actual pack application is connected.",true,true},
    {"profile_cloud_sync","Profile Sync Preference","Profiles","Store opt-in profile sync preference; no cloud service or upload is implemented.",false,false},
    {"profile_slots","Profile Slots","Profiles","Track a preference for multiple local profile slots.",true,true},
    {"profile_auto_save","Profile Auto Save","Profiles","Toggle profile auto-save preference in app state.",true,true},
    {"profile_change_log","Profile Change Log","Profiles","Enable a future local profile-change history preference.",false,false},
    {"profile_export_format","Profile Export Format","Profiles","Select a profile export format preference.",false,false},
    {"network_status_panel","Network Status Panel","Networking","Toggle network status UI preference; no server connection is made.",false,false},
    {"server_favorites","Server Favorites","Networking","Enable a favorite-server list preference; server discovery is not implemented.",false,false},
    {"server_ping_test","Server Ping Test","Networking","Enable ping-test UI preference; actual server ping is not implemented.",false,false},
    {"connection_retry","Connection Retry Policy","Networking","Store connection retry policy preference for future network adapter.",false,false},
    {"geyser_compatibility_check","Geyser Compatibility Check","Networking","Track compatibility-check preference; no Java/Bedrock protocol translation is implemented.",false,false},
    {"offline_mode_notice","Offline Mode Notice","Networking","Toggle a client-side notice about offline/network state.",true,true},
    {"telemetry_opt_out","Telemetry Opt Out","Privacy","Store explicit telemetry opt-out preference; telemetry service is not implemented.",true,true},
    {"credential_protection","Credential Safety Notice","Privacy","Enable reminders not to store passwords or tokens in plain config.",true,true}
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
