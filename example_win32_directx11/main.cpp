
#include "imgui_internal.h"
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <tchar.h>
#include <dwmapi.h>
#include "imgui_settings.h"
#include "Auth/auth.hpp"
#include "Auth/json.hpp"
#include "Auth/skStr.h"
#include "Auth/utils.hpp"
#include "icon_font.h"
#include "poppins_font.h"
#include "roboto_font.h"
#include "imgui_freetype.h"
#include <iostream>
#include <Windows.h>
#include <string>
#include <D3DX11tex.h>
#pragma comment(lib, "D3DX11.lib")
#include "circle_load.h"
#include "minecraft_bg.h"
#include "logo.h"
#include "snow.hpp"
#include <memory.h>
#include "fonts.h"
#include "Security.h"
#include "FileDetector.h"
#include <thread>
#include <chrono>
#include <random>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <thread>
#include <cstring>
#include "AntiLogin.h"
#include "Installer.h"


using namespace ImStyle;
using namespace std;
using namespace KeyAuth;

std::string MemoryLogs = "Status:Installer";

#define SNOW_LIMIT 20



std::string name = skCrypt("REG Emulator").decrypt();
std::string ownerid = skCrypt("MP42si6MEd").decrypt();
std::string version = skCrypt("1.0").decrypt();
std::string url = skCrypt("https://keyauth.win/api/1.3/").decrypt();
std::string path = skCrypt("").decrypt();
KeyAuth::api KeyAuthApp(name, ownerid, version, url, path);



static DWORD loader_animation = 0;
static float text_animation = 0.00f;
static bool text_animation_hide = true;


char username[16] = "";
char password[16] = "";
char license[32] = "";

bool auto_login_success = false;
bool show_login = true;
bool product_selection = false;
float timer_loading = 0.f;
int product_list = 0;
int tabs = 0;
bool authenticated = false;





int ProcId = 0;

inline ImFont* Nev;


namespace fonts
{
    ImFont* poppins = nullptr;
    ImFont* roboto = nullptr;
    ImFont* icon = nullptr;
}




void RunCommand(const std::string& command)
{
    system(command.c_str());
}



std::vector<Snowflake::Snowflake> snow;

ID3D11ShaderResourceView* circle_loading = nullptr;
ID3D11ShaderResourceView* minecraft_pic = nullptr;
ID3D11ShaderResourceView* lg = nullptr;

static ID3D11Device* g_pd3dDevice = NULL;
static ID3D11DeviceContext* g_pd3dDeviceContext = NULL;
static IDXGISwapChain* g_pSwapChain = NULL;
static ID3D11RenderTargetView* g_mainRenderTargetView = NULL;

bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);




HWND hwnd;
RECT rc;

static DWORD tick_count = GetTickCount();



void SmartyConsoleDetector()
{
    HWND Stealth;
    AllocConsole();
    Stealth = FindWindowA("ConsoleWindowClass", NULL);
    Stealth = FindWindowA("Console Window Host", NULL);
    ShowWindow(Stealth, 0);
}



void move_window() 
{

    ImGui::SetCursorPos(ImVec2(0, 0));
    if (ImGui::InvisibleButton("Move_detector", ImVec2(window::size.x, window::size.y)));
    if (ImGui::IsItemActive()) {

        GetWindowRect(hwnd, &rc);
        MoveWindow(hwnd, rc.left + ImGui::GetMouseDragDelta().x, rc.top + ImGui::GetMouseDragDelta().y, window::size.x, window::size.y, TRUE);
    }

}

void RenderBlur(HWND hwnd)
{
    struct ACCENTPOLICY
    {
        int na;
        int nf;
        int nc;
        int nA;
    };
    struct WINCOMPATTRDATA
    {
        int na;
        PVOID pd;
        ULONG ul;
    };

    const HINSTANCE hm = LoadLibrary("user32.dll");
    if (hm)
    {
        typedef BOOL(WINAPI* pSetWindowCompositionAttribute)(HWND, WINCOMPATTRDATA*);

        const pSetWindowCompositionAttribute SetWindowCompositionAttribute = (pSetWindowCompositionAttribute)GetProcAddress(hm, "SetWindowCompositionAttribute");
        if (SetWindowCompositionAttribute)
        {
            ACCENTPOLICY policy = { 3, 0, 0, 0 }; // and even works 4,0,155,0 (Acrylic blur)
            WINCOMPATTRDATA data = { 19, &policy,sizeof(ACCENTPOLICY) };
            SetWindowCompositionAttribute(hwnd, &data);
        }
        FreeLibrary(hm);
    }
}


HANDLE mutex;


DWORD WINAPI SmartySecurity(LPVOID)
{
    if (WaitForSingleObject(mutex, INFINITE) == WAIT_FAILED)
    {
        return 1;
    }

    HWND stealth = FindWindowA("ConsoleWindowClass", NULL);
    if (stealth != NULL)
    {
        if (!ShowWindow(stealth, SW_HIDE))
        {

        }
    }
    else
    {

    }

    if (!ReleaseMutex(mutex))
    {

    }
    return 0;
}



DWORD win_flags = ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove;





int APIENTRY WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{

    mutex = CreateMutex(NULL, FALSE, NULL);
    HANDLE thread = CreateThread(nullptr, 0, SmartySecurity, nullptr, 0, nullptr);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    CloseHandle(mutex);


    std::thread antiDebugThread(AntiDebug::AntiDebugLoop);
    antiDebugThread.detach();

    SmartyAntiCrack antiCrackInstance;
    antiCrackInstance.nignog();

    FileDetector();

    KeyAuthApp.init();


    WNDCLASSEXW wc;
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = NULL;
    wc.cbWndExtra = NULL;
    wc.hInstance = nullptr;
    wc.hIcon = LoadIcon(0, IDI_APPLICATION);
    wc.hCursor = LoadCursor(0, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszMenuName = L"ImGui";
    wc.lpszClassName = L"Example";
    wc.hIconSm = LoadIcon(0, IDI_APPLICATION);

    RegisterClassExW(&wc);
    hwnd = CreateWindowExW(NULL, wc.lpszClassName, L"Example", WS_POPUP, (GetSystemMetrics(SM_CXSCREEN) / 2) - (window::size.x / 2), (GetSystemMetrics(SM_CYSCREEN) / 2) - (window::size.y / 2), window::size.x, window::size.y, 0, 0, 0, 0);

    RenderBlur(hwnd);

    MARGINS margins = { -1 };
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    POINT mouse;
    rc = { 0 };
    GetWindowRect(hwnd, &rc);

    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;



    ImFontConfig cfg;

    cfg.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_ForceAutoHint | ImGuiFreeTypeBuilderFlags_LightHinting | ImGuiFreeTypeBuilderFlags_LoadColor;

    fonts::poppins = io.Fonts->AddFontFromMemoryTTF(&poppins, sizeof poppins, 23, &cfg, io.Fonts->GetGlyphRangesCyrillic());
    fonts::roboto = io.Fonts->AddFontFromMemoryTTF(&roboto, sizeof roboto, 45, &cfg, io.Fonts->GetGlyphRangesCyrillic());
    fonts::icon = io.Fonts->AddFontFromMemoryTTF(&ico, sizeof ico, 35, &cfg, io.Fonts->GetGlyphRangesCyrillic());
    Nev = io.Fonts->AddFontFromMemoryTTF(&Nevan, sizeof Nevan, 20, NULL, io.Fonts->GetGlyphRangesCyrillic());



    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);



    bool show_demo_window = true;
    bool show_another_window = false;
    ImVec4 clear_color = ImVec4(0.136f, 0.113f, 0.254f, 1.00f);



    Snowflake::CreateSnowFlakes(snow, SNOW_LIMIT, 5.f, 20.f, 0, 0, window::size.x, window::size.y, Snowflake::vec3(0.f, 0.005f), ImColor(general_color2));


    bool done = false;
    while (!done)
    {

        MSG msg;
        while (::PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            break;
        if (GetAsyncKeyState(VK_DELETE) & 1)
        {
            exit(0);
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
        {
            ImGuiContext& g = *GImGui;

            D3DX11_IMAGE_LOAD_INFO info; ID3DX11ThreadPump* pump{ nullptr };
            if (circle_loading == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, circle, sizeof(circle), &info, pump, &circle_loading, 0);
            if (minecraft_pic == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, minecraft_bg, sizeof(minecraft_bg), &info, pump, &minecraft_pic, 0);
            if (lg == nullptr) D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, logo, sizeof(logo), &info, pump, &lg, 0);

            ImGui::GetStyle().WindowPadding = ImVec2(0, 0);
            ImGui::GetStyle().WindowBorderSize = 0.f;
            ImGui::GetStyle().ItemSpacing = ImVec2(15, 15);
            ImGui::GetStyle().ScrollbarSize = 7.f;

            ImGui::SetNextWindowSize(ImVec2(window::size.x, window::size.y));
            ImGui::SetNextWindowPos(ImVec2(0, 0));

            ImGui::Begin("Emulator Installer", nullptr, win_flags);
            {

                GetWindowRect(hwnd, &rc);

                GetCursorPos(&mouse);

                ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0, 0), ImVec2(window::size.x, window::size.y), ImGui::GetColorU32(window::background), window::rounding);


                Snowflake::Update(snow, Snowflake::vec3(mouse.x, mouse.y), Snowflake::vec3(rc.left, rc.top));


                const int vtx_idx_1 = ImGui::GetWindowDrawList()->VtxBuffer.Size;

                ImGui::GetWindowDrawList()->AddRect(ImVec2(1, 1), ImVec2(window::size.x, window::size.y), ImGui::GetColorU32(ImStyle::window::background), window::rounding, ImDrawFlags_None, 2.f);
                ImGui::ShadeVertsLinearColorGradientKeepAlpha(ImGui::GetWindowDrawList(), vtx_idx_1, ImGui::GetWindowDrawList()->VtxBuffer.Size, ImVec2(1, 1), ImVec2(window::size.x / 2, window::size.y / 2), ImGui::GetColorU32(ImStyle::general_color), ImColor(24, 24, 24, 0));



                ImGui::SetCursorPos(ImVec2(window::size.x - (45 * 2), 15));
                ImGui::BeginGroup();
                {

                    if (ImGui::TextButton("B", ImVec2(25, 25))) ShowWindow(hwnd, SW_MINIMIZE);

                    ImGui::SameLine();

                    if (ImGui::TextButton("A", ImVec2(25, 25)))
                    {
                        ShowWindow(hwnd, SW_HIDE);
                        done = true;
                    };

                }
                ImGui::EndGroup();

                static float tab_alpha = 0.f; /* */ static float tab_add; /* */ static int active_tab = 0;

                tab_alpha = ImClamp(tab_alpha + (4.f * ImGui::GetIO().DeltaTime * (tabs == active_tab ? 1.f : -1.f)), 0.f, 1.f);
                tab_add = ImClamp(tab_add + (std::round(350.f) * ImGui::GetIO().DeltaTime * (tabs == active_tab ? 1.f : -1.f)), 0.f, 1.f);

                if (tab_alpha == 0.f && tab_add == 0.f) active_tab = tabs;

                ImGui::PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * ImGui::GetStyle().Alpha);

                if (active_tab == 0) 
                {

                    if (!loader_animation)
                        loader_animation = GetTickCount();
                    if (GetTickCount() > loader_animation + (1 * 15))
                    {
                        if (text_animation_hide)
                        {
                            if (text_animation < 0.80f)
                                text_animation += 0.04f / ImGui::GetIO().Framerate * 90.f;
                            if (text_animation >= 0.80f)
                                text_animation_hide = false;
                        }
                        else
                        {
                            if (text_animation > 0.00f)
                                text_animation -= 0.04f / ImGui::GetIO().Framerate * 90.f;
                            if (text_animation <= 0.00f)
                                text_animation_hide = true;
                        }
                        loader_animation = 0;
                    }



                    //ImGui::GetWindowDrawList()->AddImage(lg, ImVec2(15, 20), ImVec2(85, 90), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(ImStyle::general_color));


                    ImGui::PushFont(Nev);

                    ImU32 textColor = ImGui::GetColorU32(ImVec4(ImColor(ImStyle::text::text_active).Value.x, ImColor(ImStyle::text::text_active).Value.y, ImColor(ImStyle::text::text_active).Value.z, ImColor(ImStyle::text::text_active).Value.w * text_animation));
                    ImU32 shadowColor = ImGui::GetColorU32(ImStyle::window::shadow_text2);


                    ImVec2 textPos = ImVec2((455 / 2 - ImGui::CalcTextSize("Emulator Installer").x / 2), 80);

                    ImGui::ShadowText("Emulator Installer", textColor, shadowColor, 140.f, textPos);

                    ImGui::PopFont();




                    ImGui::SetCursorPos(ImVec2((window::size.x / 2) - (280 / 2), (window::size.y / 2) - (105 / 2) - (ImGui::GetStyle().ItemSpacing.y / 2) * 2));


                    ImGui::BeginGroup();
                    {


                        ImGui::InputTextEx("##0", "Username", username, sizeof(username), ImVec2(280, 35), ImGuiInputTextFlags_None);
                        ImGui::InputTextEx("##1", "Password", password, sizeof(password), ImVec2(280, 35), ImGuiInputTextFlags_Password);

                        ImGui::Spacing();
                        ImGui::TextColored(ImColor(ImStyle::text::have_account),(skCrypt("I Don't Have An Account ?")).decrypt());

                        if (ImGui::IsItemClicked())
                            ShellExecute(NULL, "Open", "https://discord.gg/AJjCHcS7gY", NULL, NULL, SW_SHOW);

                        if (ImGui::Button(skCrypt("Login").decrypt(), ImVec2(280, 35)))
                        {
                            std::thread taskThread([=]()
                                {
                                    KeyAuthApp.login(username, password);

                                    if (KeyAuthApp.checkblack())
                                    {
                                        return;
                                    }

                                    if (KeyAuthApp.response.success)
                                    {
                                        authenticated = true;
                                        product_selection = true;
                                        timer_loading = 0.f;
                                        product_list = 0;
                                        tabs = 1;
                                    }
                                    else
                                    {
                                        MessageBoxA(NULL, KeyAuthApp.response.message.c_str(), "Error", MB_OK | MB_ICONERROR);
                                        authenticated = false;
                                    }
                                });

                            taskThread.detach();  // Detach thread for independent operation
                        }


                    }
                    ImGui::EndGroup();


                    ImGui::SetCursorPos(ImVec2(window::size.x / 2 - (70 / 2) - 20, window::size.y - 65));

                    ImGui::BeginGroup();
                    {


                        if (ImGui::TextButton("C", ImVec2(35, 35)))
                        {
                            ShellExecute(NULL, "open", "https://discord.gg/AJjCHcS7gY", NULL, NULL, SW_SHOWNORMAL);
                        }


                        ImGui::SameLine(0, 20);

                        if (ImGui::TextButton("D", ImVec2(35, 35)));

                    }
                    ImGui::EndGroup();

                }
                else if (active_tab == 1)
                {

                    for (int i = 1; i <= 7; i++)
                        if (product_list == i) product_selection = false;

                    ImGui::ImageRotation(circle_loading, ImVec2(90, 90), ImVec2(1, 1), ImVec2(0, 0), ImGui::GetColorU32(ImStyle::general_color), 0.1f);

                    timer_loading += 6.f * ImGui::GetIO().DeltaTime;

                    if (timer_loading > 15)  tabs = 2;
                    
                    else if 
                        (timer_loading > 15) 

                        tabs = 0;

                    ImGui::ShadowText("Loading...", ImGui::GetColorU32(ImStyle::text::have_account), ImGui::GetColorU32(ImStyle::text::have_account), 0.f, ImVec2((window::size.x / 2 - (ImGui::CalcTextSize("Loading...").x) / 2), (window::size.y - 100.f)));

                }
                else if (active_tab == 2)
                {

                    if (!loader_animation)
                        loader_animation = GetTickCount();
                    if (GetTickCount() > loader_animation + (1 * 15))
                    {
                        if (text_animation_hide)
                        {
                            if (text_animation < 0.80f)
                                text_animation += 0.04f / ImGui::GetIO().Framerate * 90.f;
                            if (text_animation >= 0.80f)
                                text_animation_hide = false;
                        }
                        else
                        {
                            if (text_animation > 0.00f)
                                text_animation -= 0.04f / ImGui::GetIO().Framerate * 90.f;
                            if (text_animation <= 0.00f)
                                text_animation_hide = true;
                        }
                        loader_animation = 0;
                    }

                    ImGui::SetCursorPos({ 35, 520 });
                    ImVec4 animated_text_color = ImVec4(1.0f, 1.0f, 1.0f, text_animation);
                    animated_text_color.w = text_animation; 

                    ImGui::PushStyleColor(ImGuiCol_Text, animated_text_color);
                    ImGui::Text(MemoryLogs.c_str());
                    ImGui::PopStyleColor();



                    ImGui::SetCursorPos(ImVec2(15, 15));
                    if (ImGui::TextButton("E", ImVec2(25, 25))) tabs = 0;


                    if (product_selection)
                    {

                        ImGui::SetCursorPos(ImVec2((window::size.x / 2) - 280 / 2, (window::size.y / 2) - 250 / 2));


                        ImGui::PushFont(Nev);

                        ImU32 textColor = ImGui::GetColorU32(ImVec4(ImColor(ImStyle::text::text_active).Value.x, ImColor(ImStyle::text::text_active).Value.y, ImColor(ImStyle::text::text_active).Value.z, ImColor(ImStyle::text::text_active).Value.w * text_animation));
                        ImU32 shadowColor = ImGui::GetColorU32(ImStyle::window::shadow_text2);


                        ImVec2 textPos = ImVec2((455 / 2 - ImGui::CalcTextSize("Emulator Installer").x / 2), 80);

                        ImGui::ShadowText("Emulator Installer", textColor, shadowColor, 140.f, textPos);

                        ImGui::PopFont();

                        ImGui::RenderTextClipped(ImVec2(85, 180), ImVec2(window::size.x - 85, 200), "", NULL, NULL, ImVec2(0.0f, 0.5f));
                        ImGui::RenderTextClipped(ImVec2(85, 180), ImVec2(window::size.x - 85, 200), "", NULL, NULL, ImVec2(1.0f, 0.5f));

                        // Render the text "Developer :"
                        ImGui::RenderTextClipped(ImVec2(85, 230), ImVec2(window::size.x - 85, 250), "Username :", NULL, NULL, ImVec2(0.0f, 0.5f));

                        // Render the username fetched from KeyAuthApp.user_data.username
                        ImGui::RenderTextClipped(ImVec2(85, 230), ImVec2(window::size.x - 85, 250), KeyAuthApp.user_data.username.c_str(), NULL, NULL, ImVec2(1.0f, 0.5f));


                        ImGui::RenderTextClipped(ImVec2(85, 280), ImVec2(window::size.x - 85, 300), "Product :", NULL, NULL, ImVec2(0.0f, 0.5f));
                        ImGui::RenderTextClipped(ImVec2(85, 280), ImVec2(window::size.x - 85, 300), "Bypass Emulator", NULL, NULL, ImVec2(1.0f, 0.5f));



                        ImGui::GetBackgroundDrawList()->AddImage(minecraft_pic, ImVec2(0, 0), ImVec2(window::size), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(window::background_pic));

                        // Internet Block button
                        ImGui::SetCursorPos(ImVec2((window::size.x / 2) - (280 / 2), 385)); // Adjusted y position
                        if (ImGui::Button("Start Installation", ImVec2(280, 35)))
                        {
                            mainCheck();
                        }



                    }
                    else 
                    {


                        ImGui::GetBackgroundDrawList()->AddImage(minecraft_pic, ImVec2(0, 0), ImVec2(window::size), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(window::background_pic));

                        ImGui::SetCursorPos(ImVec2((window::size.x / 2) - (280 / 2), window::size.y - 100));
                        if (ImGui::Button("Inject", ImVec2(280, 35))) 
                        {
                            tabs = 3;
                            timer_loading = 0.f;
                        }

                        ImGui::GetBackgroundDrawList()->AddImage(minecraft_pic, ImVec2(0, 0), ImVec2(window::size), ImVec2(0, 0), ImVec2(1, 1), ImGui::GetColorU32(window::background_pic));

                        ImGui::SetCursorPos(ImVec2((window::size.x / 2) - (280 / 2), window::size.y - 100));
                        if (ImGui::Button("Inject", ImVec2(280, 35)))
                        {
                            tabs = 3;
                            timer_loading = 0.f;
                        }

                    }

                }
                if (active_tab == 3)
                {
                    ImGui::ImageRotation(circle_loading, ImVec2(90, 90), ImVec2(1, 1), ImVec2(0, 0), ImGui::GetColorU32(ImStyle::general_color), 0.1f);

                    timer_loading += 6.f * ImGui::GetIO().DeltaTime;
                    if (timer_loading > 15) tabs = 4;

                    ImGui::ShadowText("The injection has begun.", ImGui::GetColorU32(ImStyle::text::have_account), ImGui::GetColorU32(ImStyle::text::have_account), 0.f, ImVec2((window::size.x / 2 - (ImGui::CalcTextSize("The injection has begun.").x) / 2), (window::size.y - 100.f)));
                }
                else if (active_tab == 4)
                {
                    ImGui::SetCursorPos(ImVec2(15, 15));
                    if (ImGui::TextButton("E", ImVec2(25, 25))) tabs = 2;

                    ImGui::ShadowText("Injection was successful!", ImGui::GetColorU32(ImStyle::text::have_account), ImGui::GetColorU32(ImStyle::text::have_account), 0.f, ImVec2((window::size.x / 2 - (ImGui::CalcTextSize("Injection was successful!").x) / 2), (window::size.y / 2 - (ImGui::CalcTextSize("Injection was successful!").y) / 2)));


                }
                else if (active_tab == 5)
                {
                    ImGui::SetCursorPos(ImVec2(15, 15));
                    if (ImGui::TextButton("E", ImVec2(25, 25))) tabs = 2;

                    ImGui::ShadowText("Injection was unsuccessful!", ImGui::GetColorU32(ImStyle::text::have_account), ImGui::GetColorU32(ImStyle::text::have_account), 0.f, ImVec2((window::size.x / 2 - (ImGui::CalcTextSize("Injection was unsuccessful!").x) / 2), (window::size.y / 2 - (ImGui::CalcTextSize("Injection was unsuccessful!").y) / 2)));


                    
                }

                ImGui::PopStyleVar();

                move_window();
            }

            ImGui::End();

        }
        ImGui::Render();
        const float clear_color_with_alpha[4] = { 0 };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, NULL);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        g_pSwapChain->Present(1, 0);
    }

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}


bool CreateDeviceD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    if (D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext) != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = NULL; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = NULL; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = NULL; }
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, NULL, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = NULL; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (g_pd3dDevice != NULL && wParam != SIZE_MINIMIZED)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            CreateRenderTarget();
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) // Disable ALT application menu
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProc(hWnd, msg, wParam, lParam);
}