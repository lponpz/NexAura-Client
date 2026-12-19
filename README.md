# NexAura Client

NexAura is a Windows-focused Minecraft Bedrock client project aiming for a customizable interface, HUD, visual/resource-pack workflows, safe client utilities, and low-overhead performance diagnostics.

**Current status:** Buildable C++20 core prototype with a feature registry and persistent settings module. This is **not yet a live Bedrock runtime client**: game hooks/runtime adapter, launcher, in-game UI, resource-pack integration, and performance benchmarking are not implemented yet.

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

### 3. Diagnostics Stub
File: `src/Diagnostics.cpp`

- Lightweight core status summary.
- Currently reports project/core readiness only; process detection, crash logs, and live-game diagnostics are still pending.

### 4. Console Demo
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

The CMake project includes separate core and settings test executables.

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
