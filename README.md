# NexAura Client

NexAura is an experimental Windows Minecraft client and launcher project. This repository contains a native settings/launcher prototype, performance utilities, tests, and imported Latite source for future integration.

## Current project status

- **Native core:** settings persistence, module catalog/controller, diagnostics and resource-pack discovery prototypes.
- **Launcher/setup wizard:** Win32 prototype for selecting folders and configuring preferences.
- **Performance Monitor:** standalone Windows UI that detects common Minecraft process names. Live FPS is not available yet; it requires game frame telemetry (Latite runtime hook or PresentMon integration).
- **FPS Optimizer:** standalone utility that saves a suggested low-performance settings profile to %AppData%\NexAura. It does not edit Minecraft files or automatically change in-game settings.
- **Latite source:** upstream C++ client source import (GPL-3.0) for future integration. It is not yet one merged, tested runtime.
- **Not yet verified:** Minecraft runtime loading, in-game NexAura UI/hooks, pack auto-installation, Java mod compatibility, cross-edition server access, or any FPS improvement.

## Build on Windows

Requirements: CMake 3.20+, Visual Studio 2022 with Desktop development with C++, Windows SDK.

From the repository root in a Developer PowerShell / VS Code terminal:

```powershell
cmake -S . -B build -DNEXAURA_BUILD_CORE=ON -DNEXAURA_BUILD_LATITE=OFF
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

Executables are placed under `build\Release\` (multi-config Visual Studio generator):
- `NexAuraLauncher.exe`
- `NexAuraSetup.exe`
- `NexAuraPerformanceMonitor.exe`
- `NexAuraOptimizer.exe`

The performance monitor does not display fake FPS; live frame rate telemetry still needs client integration. The optimizer only saves a suggested profile, so compare the same Minecraft world before and after manually applying settings.

## Latite source integration (Windows only)

Keep the full Latite source isolated in `third_party/Latite-source/` to avoid collisions with NexAura's `src/`. The optional CMake target expects this layout and must be built with Windows/MSVC and upstream dependencies. A combined NexAura+Latite DLL build has not yet been verified.

Upstream: https://github.com/LatiteClient/Latite
License: GPL-3.0. Preserve upstream license and copyright notices in redistributed source/binaries.

## Planned work

1. Organize imported Latite files into `third_party/Latite-source/` without overwriting NexAura files.
2. Validate the Windows/MSVC build and fix integration errors.
3. Add NexAura branding/settings in a separate adapter layer.
4. Add live FPS telemetry and performance controls through the client runtime, then benchmark supported versions.

## Disclaimer

NexAura is independent and not affiliated with Mojang or Microsoft. Latite is upstream code, not original NexAura code.
