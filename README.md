# NexAura Client

NexAura is an experimental Windows Minecraft client and launcher project. The repository currently contains NexAura's native settings/launcher prototype, tests, and a vendored Latite Client source import for reference and future integration.

## Project status

- **NexAura native core:** settings persistence, module catalog/controller, diagnostics and resource-pack discovery prototypes.
- **Windows launcher/setup wizard:** native Win32 prototype for choosing folders and configuring preferences.
- **Latite source:** imported upstream C++ client source (GPL-3.0) intended to accelerate development by reusing existing client architecture, UI, modules and supporting code.
- **Integration status:** Latite and NexAura are not yet one merged, tested runtime. The imported Latite tree must be kept isolated from NexAura's own `src/` and configured on Windows with MSVC before claiming a combined DLL build.
- **Not yet verified:** Minecraft runtime loading, in-game NexAura UI/hooks, pack auto-installation, Java mod compatibility, cross-edition server access, or performance/FPS gains.

## Build NexAura core

Requirements: CMake 3.20+, C++20 compiler. On Windows use Visual Studio with Desktop development with C++.

```bash
cmake -S . -B build -DNEXAURA_BUILD_CORE=ON -DNEXAURA_BUILD_LATITE=OFF
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The core build does not inject into or modify Minecraft.

## Latite source integration (Windows only)

Latite is a Windows DLL client and upstream uses MSVC, C++23, Windows SDK/DirectX libraries and a MinGW `ld.exe` tool for embedding assets. Keep the full Latite source in:

```text
third_party/Latite-source/
```

Then configure on Windows with the Visual Studio/MSVC environment:

```powershell
cmake -S . -B build -DNEXAURA_BUILD_CORE=ON -DNEXAURA_BUILD_LATITE=ON
cmake --build build --config Release --target Latite
```

The optional CMake target currently expects the source tree to be isolated at that path. The project has not yet confirmed a successful combined build; use upstream Latite build guidance for its exact toolchain and dependencies.

Upstream project: https://github.com/LatiteClient/Latite
Upstream license: GPL-3.0. Preserve upstream license and copyright notices in all redistributed source/binaries. NexAura's original code and Latite's upstream code have separate provenance and licensing.

## Planned work

1. Move/organize imported Latite files into `third_party/Latite-source/` without overwriting NexAura files.
2. Validate CMake configure and build on Windows/MSVC; fix integration errors.
3. Add NexAura branding/settings integration in a separate adapter layer.
4. Test against supported Minecraft versions and document limitations.
5. Publish only tested features; no promised FPS boost without benchmarks.

## Disclaimer

NexAura is an independent community project and is not affiliated with Mojang or Microsoft. Latite is an upstream project and is not presented as original NexAura code.