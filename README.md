# NexAura Client

NexAura is a Windows-focused Minecraft Bedrock client project aiming for a customizable interface, HUD, visual/resource-pack workflows, safe client utilities, and low-overhead performance diagnostics.

**Current status:** C++20 core prototype with persistent settings, a searchable 91-entry module catalog/state controller, unit tests, a Windows GitHub Actions build/test workflow, and a first native Windows settings launcher. Catalog entries are not automatically live Bedrock gameplay/render hooks. This is **not yet a live Bedrock runtime client**: game hooks/runtime adapter, in-game UI, resource-pack integration, and real performance benchmarking remain unimplemented.

## Windows Setup Wizard (new)\n\nFile: `src/SetupWizardWin32.cpp`\n\n- Native Windows folder-picker wizard with separate NexAura install folder and Minecraft Bedrock data folder selections.\n- Checks that both locations are chosen and the Minecraft path exists; warns if the selected folder does not resemble a Bedrock data folder.\n- Saves both paths in the NexAura settings file (`paths.install_dir` and `paths.minecraft_dir`).\n- Saves configuration only; it does not install files into or modify Minecraft.\n- CMake builds `NexAuraSetup.exe` on Windows.\n\n## Functional Windows Settings Launcher

File: `src/LauncherWin32.cpp`

- Native Windows desktop settings window built with Win32 controls (no additional UI framework).
- Reads and writes the existing validated NexAura settings file at `%APPDATA%\\NexAura\\settings.ini` (falls back to a local config path if APPDATA is unavailable).
- Provides working controls for HUD enabled, FPS-counter preference, low-effects preference, animation preference, pack auto-apply preference, and FPS cap.
- Save validates FPS cap to 30–240 and persists using the existing settings module.
- Reset Defaults restores values in the window; user can click Save to persist them.
- CMake builds this target on Windows as `NexAuraLauncher.exe`.

**Scope note:** This launcher edits client preferences only. It does not inject into Minecraft or apply these settings to the running game yet.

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

The catalog contains 91 searchable entries spanning HUD, visuals, performance, resources, controls, UI, launcher, tools, privacy, updates, networking, profiles, and accessibility. The Java Server Bridge entry is compatibility guidance only; actual protocol translation is not implemented.

Controller capabilities:
- Search by module ID, name, category, or description (case-insensitive).
- Find a module by ID and inspect metadata/enabled state.
- Enable, disable, or toggle module state; unknown IDs are rejected.
- Count enabled modules, list categories, and reset states to defaults.
- Unit tests cover catalog count, lookup, toggling, search, categories, and reset.

**Implementation scope:** These entries are functional catalog/state controls, not live game hooks. A preference does not imply the underlying in-game effect has been connected.

### 4. Diagnostics Stub
File: `src/Diagnostics.cpp`

- Lightweight core status summary.
- Process detection, crash logs, and live-game diagnostics remain pending.

### 5. Console Demo
File: `src/main.cpp`

- Runs the core registry and prints feature list/status.
- This is a command-line demo, not the in-game menu.

## Build on Windows

Requirements:
- CMake 3.20+
- Visual Studio 2022 with the **Desktop development with C++** workload

From the repository root in PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\\build\\Release\\NexAuraDemo.exe
 .\\build\\Release\\NexAuraSetup.exe\n.\\build\\Release\\NexAuraLauncher.exe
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
- [x] Native Windows settings launcher (preferences persist locally)\n- [x] Setup wizard with install and Minecraft folder selection
- [ ] Settings UI and visual theme engine inside Minecraft
- [ ] HUD layout/rendering module
- [ ] Resource-pack discovery, preview, and safe apply workflow
- [ ] Windows launcher and Bedrock installation/version detection
- [ ] Runtime adapter and compatibility checks
- [ ] Performance options with repeatable benchmarks on low-end hardware
- [ ] Crash/log diagnostics and plugin/module interface

No anti-cheat bypass or unfair multiplayer cheat features are intended. Performance gains must be measured; FPS improvements are not guaranteed until tested against a real game runtime and target hardware.
