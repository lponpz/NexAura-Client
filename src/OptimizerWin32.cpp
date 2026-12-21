#include <windows.h>
#include <shlobj.h>
#include <string>
#include <fstream>

static void SaveLowPreset(HWND hwnd) {
    wchar_t appData[MAX_PATH]{};
    if (FAILED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, appData))) {
        MessageBoxW(hwnd, L"Couldn't locate AppData.", L"NexAura Optimizer", MB_ICONERROR);
        return;
    }
    std::wstring folder = appData;
    folder += L"\\NexAura";
    CreateDirectoryW(folder.c_str(), nullptr);
    std::wstring file = folder + L"\\minecraft-low-performance-profile.ini";
    std::ofstream out(file);
    out << "[SuggestedMinecraftSettings]\n"
           "render_distance=6\n"
           "simulation_distance=4\n"
           "graphics=fast\n"
           "clouds=off\n"
           "particles=minimal\n"
           "entity_shadows=off\n"
           "smooth_lighting=off\n"
           "note=Suggestion profile only; NexAura does not edit Minecraft settings automatically.\n";
    out.close();
    MessageBoxW(hwnd, L"Saved a suggested low-performance profile to %AppData%\\NexAura.\n"
                      L"It does not change Minecraft automatically. Apply settings in-game and compare FPS.",
                L"NexAura Optimizer", MB_OK | MB_ICONINFORMATION);
}

static LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) {
        CreateWindowW(L"STATIC",
            L"NEXAURA FPS OPTIMIZER (SAFE PROFILE)\r\n\r\n"
            L"Suggested settings for a low-end PC:\r\n"
            L"• Render distance: 6 chunks\r\n"
            L"• Simulation distance: 4 chunks (Java)\r\n"
            L"• Graphics: Fast / Fancy OFF\r\n"
            L"• Clouds: OFF   • Particles: Minimal\r\n"
            L"• Entity shadows: OFF   • Smooth lighting: OFF\r\n\r\n"
            L"This creates a profile suggestion only; it won't overwrite game files.\r\n"
            L"Compare FPS in the same world before/after. Actual optimization needs\r\n"
            L"client runtime integration and device-specific testing.",
            WS_CHILD | WS_VISIBLE, 18, 18, 550, 250, hwnd, nullptr, nullptr, nullptr);
        CreateWindowW(L"BUTTON", L"Save Low-End Profile", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            18, 280, 180, 34, hwnd, (HMENU)1, nullptr, nullptr);
        return 0;
    }
    if (msg == WM_COMMAND && LOWORD(wp) == 1) { SaveLowPreset(hwnd); return 0; }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    const wchar_t cls[] = L"NexAuraOptimizerWindow";
    WNDCLASSW wc{}; wc.lpfnWndProc = Proc; wc.hInstance = inst; wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW); wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowW(cls, L"NexAura FPS Optimizer", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 610, 390, nullptr, nullptr, inst, nullptr);
    if (!hwnd) return 1;
    ShowWindow(hwnd, show);
    MSG msg{}; while (GetMessageW(&msg, nullptr, 0, 0)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return (int)msg.wParam;
}
