#include "Interface.hpp"
#include <Main/Options.hpp>
#include "Main/xorstring.h"
#include <thread>
#include "kaanlar.h"
#include <chrono>
#include <string>
#include <sstream>
#include <wincrypt.h>
#include "Main/FivemSDK/Fivem.hpp"
#include "Main/FivemSDK/GTADefines.hpp"
#include <filesystem>
#include <vector>
#include "Utils/Dependencies/ImGui/framework/headers/includes.h"
#include "Utils/Dependencies/ImGui/framework/headers/functions.h"
#include "Utils/Dependencies/ImGui/framework/data/fonts.h"
#include "Utils/Dependencies/ImGui/framework/data/images.h"
#include "../../logo_loader.hpp"


M_base::Interface interfaceObject;


#pragma comment(lib, "crypt32.lib")


extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

bool LeftMouseDown = false;
ImVec2 LastMousePos = ImVec2(0, 0);
ImRect WindowRect = ImRect();

using namespace ImGui;

static ID3D11Device*            g_pd3dDevice = nullptr;
static ID3D11DeviceContext*     g_pd3dDeviceContext = nullptr;
static IDXGISwapChain*          g_pSwapChain = nullptr;
static bool                     g_SwapChainOccluded = false;
static UINT                     g_ResizeWidth = 0, g_ResizeHeight = 0;
static ID3D11RenderTargetView*  g_mainRenderTargetView = nullptr;

bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

DWORD picker_flags = ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaPreview | ImGuiColorEditFlags_DisplayHex;

namespace M_base {
    void Interface::Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext) {
        hWindow = Window;
        hTargetWindow = TargetWindow;
        IDevice = Device;
        menuInstance = nullptr;

        ImGui::CreateContext();
        ImGui_ImplWin32_Init(hWindow);
        ImGui_ImplDX11_Init(Device, DeviceContext);
        
        LoadLogoTexture(Device, &var->gui.logo_texture);
        
        font->update();
    }

    void Interface::RenderGui() {
        if (!bIsMenuOpen)
            return;
            gui->render();

    }

    void Interface::RenderWatermark() {
        gui->watermarks();
    }

    void Interface::process_keybinds() {
        cfg->process_keybinds();
    }

    void Interface::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                ResizeWidht = (UINT)LOWORD(lParam);
                ResizeHeight = (UINT)HIWORD(lParam);
            }
            break;
        }
        if (bIsMenuOpen) {
            ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
        }
    }

    void Interface::HandleWindowDrag() {
        if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            if (!LeftMouseDown)
                LastMousePos = ImGui::GetMousePos();
            LeftMouseDown = true;
        }
        else {
            LeftMouseDown = false;
        }
        ImVec2 CurrentMousePos = ImGui::GetMousePos();
        if (CurrentMousePos.x != LastMousePos.x || CurrentMousePos.y != LastMousePos.y) {
            if (LeftMouseDown) {
                if (WindowRect.Contains(CurrentMousePos)) {
                    ImVec2 Delta = CurrentMousePos - LastMousePos;
                    ImVec2 Min = ImVec2(0, 0);
                    ImVec2 Max = ImGui::GetIO().DisplaySize - WindowRect.GetSize();
                    ImVec2 Pos = ImClamp(WindowRect.Min + Delta, Min, Max);
                    WindowRect.Min = Pos;
                    LastMousePos = CurrentMousePos;
                }
            }
        }
        ImGui::SetNextWindowPos(WindowRect.Min);
        ImGui::SetNextWindowSize(WindowRect.GetSize());
    }

    void Interface::HandleMenuKey() {
        const int menuKey = g_Options.General.MenuKey;
        if (menuKey <= 0) {
            return;
        }

        if ((GetAsyncKeyState(menuKey) & 1) != 0) {
            bIsMenuOpen = !bIsMenuOpen;
            if (bIsMenuOpen) {
                SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED);
                SetWindowPos(hWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
                SetForegroundWindow(hWindow);
            }
            else {
                SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_LAYERED);
                SetWindowPos(hWindow, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED);
                SetForegroundWindow(hTargetWindow);
            }
        }
    }

    void Interface::ShutDown() {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
    }
    
}
