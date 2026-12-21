#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>
#include <string>
#include <sstream>

static std::wstring FindGameProcess() {
    PROCESSENTRY32W entry{ sizeof(entry) };
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return L"";
    std::wstring found;
    if (Process32FirstW(snap, &entry)) {
        do {
            std::wstring name = entry.szExeFile;
            if (_wcsicmp(name.c_str(), L"Minecraft.Windows.exe") == 0 ||
                _wcsicmp(name.c_str(), L"javaw.exe") == 0 ||
                _wcsicmp(name.c_str(), L"Minecraft.exe") == 0) {
                found = name; break;
            }
        } while (Process32NextW(snap, &entry));
    }
    CloseHandle(snap);
    return found;
}

static std::wstring BuildStatus() {
    std::wstringstream out;
    out << L"NEXAURA PERFORMANCE MONITOR\r\n\r\n";
    out << L"Game process: " << (FindGameProcess().empty() ? L"Not detected" : FindGameProcess()) << L"\r\n";
    out << L"FPS: Waiting for in-game Present/Frame telemetry integration\r\n";
    out << L"CPU / RAM: Native process sampling can be added after selecting game process\r\n\r\n";
    out << L"FPS is not guessed or simulated. This monitor is a runnable UI shell;\r\n";
    out << L"live FPS requires the NexAura/Latite runtime hook or PresentMon integration.\r\n";
    out << L"Optimizer currently does not alter Minecraft files or system settings.";
    return out.str();
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) {
        CreateWindowW(L"STATIC", BuildStatus().c_str(), WS_CHILD | WS_VISIBLE,
            20, 20, 560, 220, hwnd, nullptr, nullptr, nullptr);
        CreateWindowW(L"BUTTON", L"Refresh", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            20, 255, 100, 30, hwnd, (HMENU)1, nullptr, nullptr);
        return 0;
    }
    if (msg == WM_COMMAND && LOWORD(wp) == 1) {
        SetWindowTextW(hwnd, L"NexAura Performance Monitor - refreshed");
        InvalidateRect(hwnd, nullptr, TRUE);
        DestroyWindow(GetDlgItem(hwnd, 0));
        CreateWindowW(L"STATIC", BuildStatus().c_str(), WS_CHILD | WS_VISIBLE,
            20, 20, 560, 220, hwnd, nullptr, nullptr, nullptr);
        return 0;
    }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int show) {
    const wchar_t cls[] = L"NexAuraPerfMonitorWindow";
    WNDCLASSW wc{}; wc.lpfnWndProc = WindowProc; wc.hInstance = inst; wc.lpszClassName = cls;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW); wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowW(cls, L"NexAura Performance Monitor", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 620, 350, nullptr, nullptr, inst, nullptr);
    if (!hwnd) return 1;
    ShowWindow(hwnd, show);
    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
    return (int)msg.wParam;
}
