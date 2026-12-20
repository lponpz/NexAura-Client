#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <filesystem>
#include <cstdlib>
#include <string>
#include "NexAura/Settings.hpp"

namespace {
constexpr int ID_HUD = 101, ID_FPS = 102, ID_LOWFX = 103, ID_ANIM = 104;
constexpr int ID_AUTOPACK = 105, ID_TARGET = 106, ID_SAVE = 107, ID_RESET = 108, ID_STATUS = 109;
nex::Settings settings;
HWND hud{}, fps{}, lowfx{}, anim{}, autopack{}, target{}, status{};
std::filesystem::path configPath() {
    const char* appdata = std::getenv("APPDATA");
    if (appdata && *appdata) return std::filesystem::path(appdata) / "NexAura" / "settings.ini";
    return std::filesystem::current_path() / "NexAura-settings.ini";
}
HWND control(HWND parent, const wchar_t* cls, const wchar_t* text, DWORD style, int id, int x, int y, int w, int h) {
    return CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | style, x, y, w, h, parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), GetModuleHandleW(nullptr), nullptr);
}
void setCheck(HWND h, bool v) { SendMessageW(h, BM_SETCHECK, v ? BST_CHECKED : BST_UNCHECKED, 0); }
bool isCheck(HWND h) { return SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED; }
void loadSettings() {
    settings.load(configPath());
    setCheck(hud, settings.getBool("hud.enabled"));
    setCheck(fps, settings.getBool("hud.fps_counter"));
    setCheck(lowfx, settings.getBool("visuals.low_effects"));
    setCheck(anim, settings.getBool("performance.animations"));
    setCheck(autopack, settings.getBool("packs.auto_apply"));
    SetWindowTextA(target, std::to_string(settings.getInt("performance.target_fps")).c_str());
}
void statusText(const wchar_t* message) { SetWindowTextW(status, message); }
void saveSettings() {
    settings.setBool("hud.enabled", isCheck(hud));
    settings.setBool("hud.fps_counter", isCheck(fps));
    settings.setBool("visuals.low_effects", isCheck(lowfx));
    settings.setBool("performance.animations", isCheck(anim));
    settings.setBool("packs.auto_apply", isCheck(autopack));
    char value[32]{}; GetWindowTextA(target, value, static_cast<int>(sizeof(value)));
    try {
        const int cap = std::stoi(value);
        if (!settings.setInt("performance.target_fps", cap)) {
            MessageBoxW(nullptr, L"FPS cap must be between 30 and 240.", L"NexAura Settings", MB_OK | MB_ICONWARNING);
            return;
        }
    } catch (...) {
        MessageBoxW(nullptr, L"Enter a valid FPS cap (30–240).", L"NexAura Settings", MB_OK | MB_ICONWARNING);
        return;
    }
    if (settings.save(configPath())) statusText(L"Saved locally. These preferences apply only after runtime integration.");
    else statusText(L"Could not save settings file.");
}
LRESULT CALLBACK windowProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) {
        control(window, L"STATIC", L"NEXAURA CLIENT  |  SETTINGS", 0, 0, 22, 18, 340, 26);
        control(window, L"STATIC", L"Client preferences (local config)", 0, 0, 22, 48, 340, 20);
        hud = control(window, L"BUTTON", L"Enable HUD", BS_AUTOCHECKBOX, ID_HUD, 24, 82, 250, 24);
        fps = control(window, L"BUTTON", L"FPS counter preference", BS_AUTOCHECKBOX, ID_FPS, 24, 110, 250, 24);
        lowfx = control(window, L"BUTTON", L"Low effects preference", BS_AUTOCHECKBOX, ID_LOWFX, 24, 138, 250, 24);
        anim = control(window, L"BUTTON", L"UI animations preference", BS_AUTOCHECKBOX, ID_ANIM, 24, 166, 250, 24);
        autopack = control(window, L"BUTTON", L"Auto-apply packs preference", BS_AUTOCHECKBOX, ID_AUTOPACK, 24, 194, 250, 24);
        control(window, L"STATIC", L"FPS cap (30–240):", 0, 0, 24, 232, 150, 22);
        target = control(window, L"EDIT", L"60", WS_BORDER | ES_NUMBER, ID_TARGET, 170, 228, 80, 26);
        control(window, L"BUTTON", L"Save Settings", BS_PUSHBUTTON, ID_SAVE, 24, 270, 130, 32);
        control(window, L"BUTTON", L"Reset Defaults", BS_PUSHBUTTON, ID_RESET, 164, 270, 130, 32);
        status = control(window, L"STATIC", L"Ready", 0, ID_STATUS, 24, 316, 390, 38);
        loadSettings(); return 0;
    }
    if (msg == WM_COMMAND) {
        if (LOWORD(wp) == ID_SAVE) saveSettings();
        if (LOWORD(wp) == ID_RESET) { settings.resetDefaults(); loadSettings(); statusText(L"Defaults loaded. Click Save Settings to persist."); }
        return 0;
    }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(window, msg, wp, lp);
}
}
int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    const wchar_t* className = L"NexAuraSettingsWindow";
    WNDCLASSW wc{}; wc.lpfnWndProc = windowProc; wc.hInstance = instance;
    wc.lpszClassName = className; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    if (!RegisterClassW(&wc)) return 1;
    HWND window = CreateWindowExW(0, className, L"NexAura Client - Settings", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 460, 410, nullptr, nullptr, instance, nullptr);
    if (!window) return 2;
    ShowWindow(window, show); UpdateWindow(window);
    MSG message{}; while (GetMessageW(&message, nullptr, 0, 0) > 0) { TranslateMessage(&message); DispatchMessageW(&message); }
    return static_cast<int>(message.wParam);
}
#endif
