cmake_minimum_required(VERSION 3.20)
project(NexAuraClient VERSION 0.4.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(NEXAURA_BUILD_CORE "Build NexAura's native core, launcher and tests" ON)
option(NEXAURA_BUILD_LATITE "Build the separately vendored Latite client DLL (Windows/MSVC only)" OFF)

if(NEXAURA_BUILD_CORE)
  add_library(NexAuraCore
    src/ClientCore.cpp
    src/Settings.cpp
    src/Diagnostics.cpp
    src/ModuleSystem.cpp
    src/ResourcePackScanner.cpp
  )
  target_include_directories(NexAuraCore PUBLIC include)
  if(MSVC)
    target_compile_options(NexAuraCore PRIVATE /W4 /permissive-)
  else()
    target_compile_options(NexAuraCore PRIVATE -Wall -Wextra -Wpedantic)
  endif()

  add_executable(NexAuraDemo src/main.cpp)
  target_link_libraries(NexAuraDemo PRIVATE NexAuraCore)

  if(WIN32)
    add_executable(NexAuraSetup WIN32 src/SetupWizardWin32.cpp)
    target_link_libraries(NexAuraSetup PRIVATE NexAuraCore user32 gdi32 shell32 ole32)
    target_compile_definitions(NexAuraSetup PRIVATE UNICODE _UNICODE)
    add_executable(NexAuraLauncher WIN32 src/LauncherWin32.cpp)
    target_link_libraries(NexAuraLauncher PRIVATE NexAuraCore user32 gdi32 shell32 ole32)
    target_compile_definitions(NexAuraLauncher PRIVATE UNICODE _UNICODE)
    add_executable(NexAuraPerformanceMonitor WIN32 src/PerformanceMonitorWin32.cpp)
    target_link_libraries(NexAuraPerformanceMonitor PRIVATE user32 gdi32 psapi)
    target_compile_definitions(NexAuraPerformanceMonitor PRIVATE UNICODE _UNICODE)
  endif()

  include(CTest)
  if(BUILD_TESTING)
    add_executable(NexAuraCoreTests tests/CoreTests.cpp)
    target_link_libraries(NexAuraCoreTests PRIVATE NexAuraCore)
    add_test(NAME NexAuraCoreTests COMMAND NexAuraCoreTests)
    add_executable(NexAuraSettingsTests tests/SettingsTests.cpp)
    target_link_libraries(NexAuraSettingsTests PRIVATE NexAuraCore)
    add_test(NAME NexAuraSettingsTests COMMAND NexAuraSettingsTests)
    add_executable(NexAuraModuleSystemTests tests/ModuleSystemTests.cpp)
    target_link_libraries(NexAuraModuleSystemTests PRIVATE NexAuraCore)
    add_test(NAME NexAuraModuleSystemTests COMMAND NexAuraModuleSystemTests)
    add_executable(NexAuraResourcePackScannerTests tests/ResourcePackScannerTests.cpp)
    target_link_libraries(NexAuraResourcePackScannerTests PRIVATE NexAuraCore)
    add_test(NAME NexAuraResourcePackScannerTests COMMAND NexAuraResourcePackScannerTests)
  endif()
endif()

# Latite is a full Windows DLL client, not a portable library.
# Keep it isolated from NexAura's src/ to avoid source and build-system collisions.
if(NEXAURA_BUILD_LATITE)
  if(NOT WIN32 OR NOT MSVC)
    message(FATAL_ERROR "Latite requires Windows and MSVC. Configure this target on Windows.")
  endif()
  if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/Latite-source/CMakeLists.txt")
    message(FATAL_ERROR "Place the imported Latite source tree in third_party/Latite-source first.")
  endif()
  add_subdirectory(third_party/Latite-source third_party/Latite-source-build EXCLUDE_FROM_ALL)
endif()
