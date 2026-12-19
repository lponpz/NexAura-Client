# NexAura Client

NexAura is a Windows-focused Minecraft Bedrock client project aiming for a customizable interface, HUD, visual/resource-pack workflows, safe client utilities, and low-overhead performance diagnostics.

**Current status:** C++20 core prototype with persistent settings, a searchable 91-entry module catalog/state controller, unit tests, and a Windows GitHub Actions build/test workflow. Catalog entries are complete UI/configuration state modules; they are not yet live Bedrock gameplay/render hooks. This is **not yet a live Bedrock runtime client**: game hooks/runtime adapter, launcher, in-game UI, resource-pack integration, and performance benchmarking remain unimplemented.

## Implemented modules

### 1. Client Core / Feature Registry
Files: `include/NexAura/ClientCore.hpp`, `src/ClientCore.cpp`

- Registers feature entries with stable IDs, labels, and enabled states.
- Provides `setEnabled(id, enabled)` with unknown-ID rejection.
- Exposes registered features and a basic status message.
- Current registered entries: Custom HUD, FPS Counter, Resource Pack Manager, Visual Theme, Diagnostics.
- These are currently core feature flags/registry entries; they do not yet control a live Bedrock game.

### 2. Settings Module
Files: `include/NexAura/Settings.hpp`, `src/Settings.cpp`, `tests/SettingsTests.cpp`

- Typed settings schema with default values.
- Boolean, bounded integer, and string settings with validation.
- Save/load settings to a simple INI-style `key=value` file.
- Ignores unknown config keys and rejects malformed/out-of-range values.
- Reset to defaults and query current settings.
- Writes through a temporary file before replacing the target config.

Current setting keys:
| Key | Type | Default |
|---|---|---|
| `hud.enabled` | Boolean | `true` |
| `hud.fps_counter` | Boolean | `true` |
| `visuals.low_effects` | Boolean | `true` |
| `visuals.custom_theme` | String | `NexAuraDark` |
| `performance.target_fps` | Integer (30–240) | `60` |
| `performance.animations` | Boolean | `false` |
| `packs.auto_apply` | Boolean | `false` |

### 3. 91-Entry Module Catalog and Controller
Files: `include/NexAura/ModuleSystem.hpp`, `src/ModuleSystem.cpp`, `tests/ModuleSystemTests.cpp`

The catalog currently contains these **91 modules** (the first 41 are listed above; the 50 additions are grouped below):

#### HUD (8)
1. **HUD Layout** (`hud_layout`) — manage overlay layout state.
2. **FPS Display** (`fps_display`) — FPS readout preference.
3. **Coordinates** (`coordinates`) — coordinate overlay preference.
4. **Keystrokes** (`keystrokes`) — key-input display preference.
5. **CPS Counter** (`cps_counter`) — clicks-per-second display preference.
6. **Armor Status** (`armor_status`) — armor overlay preference.
7. **Health Status** (`health_status`) — health overlay preference.
8. **Durability Status** (`durability_status`) — held-item durability overlay preference.

#### Visuals (3)
9. **Crosshair Style** (`crosshair_style`) — custom crosshair presentation setting.
10. **Theme Manager** (`theme_manager`) — custom theme selection setting.
11. **Color Profiles** (`color_profiles`) — saved UI color profile setting.

#### Performance (5)
12. **Low Effects Mode** (`low_effects`) — reduced visual effects preference.
13. **Frame Limit** (`frame_limit`) — configurable frame cap preference.
14. **Background Pause** (`background_pause`) — pause client-side animation when unfocused.
15. **Animation Control** (`animation_control`) — optional UI animation setting.

#### Resources (5)
16. **Resource Pack Manager** (`resource_pack_manager`) — local pack management preference.
17. **Pack Profiles** (`pack_profiles`) — saved resource pack profile setting.
18. **Pack Validation** (`pack_validation`) — pack validation preference.
19. **Pack Preview** (`pack_preview`) — pack preview preference.
20. **Texture Scaling** (`texture_scaling`) — texture scaling preference.

#### Controls (4)
21. **Keybind Manager** (`keybind_manager`) — configurable keybind settings.
22. **Mouse Settings** (`mouse_settings`) — mouse sensitivity preference.
23. **Input Profiles** (`input_profiles`) — saved input profile selection.
24. **Toggle Keys** (`toggle_keys`) — feature-toggle key preferences.

#### UI (4)
25. **Accessibility** (`accessibility`) — accessibility option state.
26. **UI Scale** (`ui_scale`) — interface scale preference.
27. **Notifications** (`notifications`) — client notification preference.
28. **Compact Mode** (`compact_mode`) — compact panel and spacing preference.

#### Launcher (3)
29. **Launcher Profiles** (`launcher_profiles`) — launch profile management setting.
30. **Launch Arguments** (`launch_arguments`) — argument preset setting.
31. **Version Selector** (`version_selector`) — supported game version selection setting.

#### Tools (6)
32. **Log Viewer** (`log_viewer`) — local log viewer setting.
33. **Diagnostics** (`diagnostics`) — diagnostics view preference.
34. **Crash Reports** (`crash_reports`) — local crash report workflow preference.
35. **Config Backup** (`config_backup`) — configuration backup setting.
36. **Config Import/Export** (`config_import_export`) — settings profile transfer setting.
37. **Session Stats** (`session_stats`) — local session counters preference.

#### Privacy (2)
38. **Privacy Controls** (`privacy_controls`) — optional local telemetry preferences.
39. **Safe Mode** (`safe_mode`) — start with optional modules disabled preference.

#### Updates (1)
40. **Update Checker** (`update_checker`) — update-check preference.

#### Networking (1)
41. **Java Server Bridge** (`java_server_bridge`) — compatibility guidance/status for Bedrock players joining Java servers through a server-side Geyser bridge. This is a catalog toggle only; NexAura does not yet implement protocol translation or direct Java-server joining.


#### Added 50 catalog modules (42–91)

These additions are implemented as searchable, toggleable module metadata/state entries in the C++ controller. They are **not yet live Bedrock rendering, gameplay, networking, launcher, or pack features**; their descriptions explicitly mark preferences and future integration where applicable.

**Visuals (5):** Crosshair Color, Screen Effects Preset, Visual Profile Switcher, Particle Preference, Sky Theme Preference.

**HUD (7):** FPS Graph Preference, Ping Display Preference, Clock Display, Session Timer, Compact HUD Preset, HUD Color Profile, Screen Safe Area.

**UI (8):** Chat Scale Preference, Menu Animation Preference, Font Profile, Sound Notifications, Colorblind Palette, Reduced Motion, Language Selector, Tooltip Control.

**Launcher (11):** Memory Profile, Game Directory Profile, Quick Launch Preference, Launcher File Check, News Panel, Account Profile Manager (profile slots only; no credential storage), Download Queue Preference, Repair Tool Preference, Install Status Panel, Startup Behavior.

**Resources (8):** Pack Sorting, Pack Favorites, Pack Conflict Report Preference, Pack Size Filter, Pack Search, Recent Packs Preference, Pack Thumbnail View, Pack Metadata Panel, Safe Pack Mode.

**Profiles (5):** Profile Sync Preference (no cloud service), Profile Slots, Profile Auto Save, Profile Change Log Preference, Profile Export Format.

**Networking (6):** Network Status Panel, Server Favorites Preference, Server Ping Test Preference, Connection Retry Policy, Geyser Compatibility Check Preference, Offline Mode Notice.

**Privacy (2):** Telemetry Opt Out Preference, Credential Safety Notice.

#### Module controller capabilities

- Search by module ID, name, category, or description (case-insensitive).
- Find a module by ID and inspect its metadata and enabled state.
- Enable, disable, or toggle module state; unknown IDs are rejected.
- Count enabled modules, list available categories, and reset all states to defaults.
- Unit tests cover catalog count, lookup, toggling, search, categories, and reset.

**Implementation scope:** These 91 are implemented catalog entries and functional state/configuration controls. They are not yet live Bedrock gameplay/render hooks, and a listed preference does not imply the underlying in-game effect has been connected.
## 4. Diagnostics Stub
File: `src/Diagnostics.cpp`

- Lightweight core status summary.
- Currently reports project/core readiness only; process detection, crash logs, and live-game diagnostics are still pending.

### 5. Console Demo
File: `src/main.cpp`

- Runs the core registry and prints the current feature list/status.
- This is a command-line demo, not a GUI launcher or in-game menu.

## Build on Windows

Requirements:
- CMake 3.20+
- Visual Studio 2022 with the **Desktop development with C++** workload

From the repository root in PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\NexAuraDemo.exe
```

The CMake project includes core, settings, and module-system test executables. GitHub Actions workflow `.github/workflows/windows-ci.yml` configures, builds, and runs tests on Windows for pushes, pull requests, and manual dispatch.

## Third-party projects and licenses

- [Latite Client](https://github.com/LatiteClient/Latite) — GPL-3.0; pinned as a Git submodule at `third_party/Latite`.
- [Flarial DLL OSS](https://github.com/flarialmc/dll-oss) — AGPL-3.0 reference project; not currently imported as source.

When cloning, initialize the Latite submodule with:

```powershell
git submodule update --init --recursive
```

Preserve upstream copyright, attribution, license notices, and applicable source-distribution obligations for any adapted or combined code.

## Roadmap

- [x] C++20 core and feature registry
- [x] Typed settings, validation, persistence, and unit tests
- [x] Basic diagnostics summary
- [ ] Settings UI and visual theme engine
- [ ] HUD layout/rendering module
- [ ] Resource-pack discovery, preview, and safe apply workflow
- [ ] Windows launcher and Bedrock installation/version detection
- [ ] Runtime adapter and compatibility checks
- [ ] Performance options with repeatable benchmarks on low-end hardware
- [ ] Crash/log diagnostics and plugin/module interface

No anti-cheat bypass or unfair multiplayer cheat features are intended. Performance gains must be measured; FPS improvements are not guaranteed until tested against a real game runtime and target hardware.
