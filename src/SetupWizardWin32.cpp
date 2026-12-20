#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>
#include <filesystem>
#include <string>
#include "NexAura/Settings.hpp"

namespace {
nex::Settings setupSettings;
HWND installEdit{}, minecraftEdit{}, messageLabel{};
constexpr int BrowseInstall=201, BrowseMinecraft=202, SaveSetup=203;
std::wstring chooseFolder(HWND owner, const wchar_t* caption) {
    BROWSEINFOW info{}; info.hwndOwner=owner; info.lpszTitle=caption;
    info.ulFlags=BIF_RETURNONLYFSDIRS|BIF_NEWDIALOGSTYLE;
    auto pid=SHBrowseForFolderW(&info); if(!pid) return {};
    wchar_t path[MAX_PATH]{}; bool ok=SHGetPathFromIDListW(pid,path)!=FALSE; CoTaskMemFree(pid);
    return ok?std::wstring(path):std::wstring{};
}
void label(const wchar_t* s){SetWindowTextW(messageLabel,s);}
HWND add(HWND p,const wchar_t* type,const wchar_t* text,DWORD style,int id,int x,int y,int w,int h){
 return CreateWindowExW(0,type,text,WS_CHILD|WS_VISIBLE|style,x,y,w,h,p,reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),GetModuleHandleW(nullptr),nullptr);
}
LRESULT CALLBACK wizardProc(HWND w,UINT m,WPARAM a,LPARAM b){
 if(m==WM_CREATE){
  add(w,L"STATIC",L"NEXAURA SETUP WIZARD",0,0,20,16,360,28);
  add(w,L"STATIC",L"Choose NexAura installation folder:",0,0,20,52,350,20);
  installEdit=add(w,L"EDIT",L"",WS_BORDER|ES_AUTOHSCROLL,1,20,76,320,26);
  add(w,L"BUTTON",L"Browse...",0,BrowseInstall,350,76,90,26);
  add(w,L"STATIC",L"Choose Minecraft Bedrock data folder:",0,0,20,116,350,20);
  minecraftEdit=add(w,L"EDIT",L"",WS_BORDER|ES_AUTOHSCROLL,2,20,140,320,26);
  add(w,L"BUTTON",L"Browse...",0,BrowseMinecraft,350,140,90,26);
  add(w,L"STATIC",L"Setup saves paths only; it won't modify Minecraft files.",0,0,20,180,410,30);
  add(w,L"BUTTON",L"Save Setup",0,SaveSetup,20,224,130,32);
  messageLabel=add(w,L"STATIC",L"Select both folders to continue.",0,0,20,270,410,40);return 0;
 }
 if(m==WM_COMMAND){
  if(LOWORD(a)==BrowseInstall){auto p=chooseFolder(w,L"Choose NexAura install folder");if(!p.empty())SetWindowTextW(installEdit,p.c_str());}
  if(LOWORD(a)==BrowseMinecraft){auto p=chooseFolder(w,L"Choose Minecraft Bedrock folder");if(!p.empty())SetWindowTextW(minecraftEdit,p.c_str());}
  if(LOWORD(a)==SaveSetup){
   wchar_t x[MAX_PATH]{},y[MAX_PATH]{};GetWindowTextW(installEdit,x,MAX_PATH);GetWindowTextW(minecraftEdit,y,MAX_PATH);
   std::filesystem::path install(x),game(y);
   if(install.empty()||game.empty()||!std::filesystem::exists(game)){label(L"Both folders are required; Minecraft folder must exist.");return 0;}
   if(!std::filesystem::exists(game/L"LocalState")&&!std::filesystem::exists(game/L"minecraftpe")){label(L"Selected folder doesn't look like Bedrock data. Please verify it.");return 0;}
   setupSettings.setPath("paths.install_dir",install);setupSettings.setPath("paths.minecraft_dir",game);
   const char* appdata=std::getenv("APPDATA");auto config=(appdata&&*appdata)?std::filesystem::path(appdata)/"NexAura"/"settings.ini":std::filesystem::current_path()/"NexAura-settings.ini";
   if(!setupSettings.save(config)){label(L"Could not save setup configuration.");return 0;}
   MessageBoxW(w,L"Setup locations saved. NexAura runtime integration is still under development.",L"NexAura",MB_OK|MB_ICONINFORMATION);DestroyWindow(w);return 0;
  }return 0;
 }
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;}return DefWindowProcW(w,m,a,b);
}
}
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR,int show){
 WNDCLASSW c{};c.lpfnWndProc=wizardProc;c.hInstance=h;c.lpszClassName=L"NexAuraSetupWizard";c.hCursor=LoadCursorW(nullptr,IDC_ARROW);c.hbrBackground=reinterpret_cast<HBRUSH>(COLOR_WINDOW+1);
 if(!RegisterClassW(&c))return 1;
 HWND w=CreateWindowExW(0,c.lpszClassName,L"NexAura Client Setup",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,480,370,nullptr,nullptr,h,nullptr);
 if(!w)return 2;ShowWindow(w,show);UpdateWindow(w);MSG msg{};while(GetMessageW(&msg,nullptr,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}return static_cast<int>(msg.wParam);
}
#endif
