# NexAura Client

NexAura is a Windows-oriented Minecraft Bedrock client project focused on a customizable interface, HUD, resource-pack workflows, client utilities, and performance diagnostics.

**Status:** Initial C++20 core scaffold. It is not yet a functional Bedrock runtime/injection client. Game integration, launcher, and live-game testing remain future work.

## Current prototype
- Feature registry and toggles
- Basic key/value settings persistence
- Runtime diagnostics
- CMake + C++20 portable core and console demo
- Simple test target

## Build (Windows)
Install CMake 3.20+ and Visual Studio 2022 with the Desktop C++ workload.

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\NexAuraDemo.exe
```

## Third-party projects / licenses
- Latite Client: https://github.com/LatiteClient/Latite — GPL-3.0
- Flarial DLL OSS: https://github.com/flarialmc/dll-oss — AGPL-3.0

They are currently references, not wholesale copied code. Any future adapted/imported code must preserve its copyright/license notices, attribution, and applicable source-distribution obligations. NexAura will track imported components and license terms.

## Roadmap
1. Core, feature registry, settings (prototype)
2. HUD layout and themes
3. Resource-pack management and visual customization
4. Windows launcher and Bedrock version detection
5. Game integration adapter and compatibility checks
6. Benchmarked low-overhead performance options
7. Crash/log diagnostics, settings UI, module/plugin interface

No anti-cheat bypass or unfair multiplayer cheat features are intended.