#include "Cheat.hpp"
#include "Features/esp.hpp"
#include "Features/playernames.hpp"
#include "Utils/Dependencies/ImGui/framework/headers/includes.h"
#include "Utils/Dependencies/ImGui/framework/headers/config.h"
#include "Utils/Dependencies/ImGui/framework/headers/widgets.h"
#include "Options.hpp"

bool FontUpdated = false;

namespace Cheat
{

    void StartThreads()
    {

        Sleep(3000);
        std::thread([&]() { C_Five.UpdateEntityList(); }).detach();

        std::thread([&]() { C_Five.UpdateVehicleList(); }).detach();

        std::thread([&]() { Cheat::Silent::run(); }).detach();
        std::thread([&]() { Cheat::Aim::run(); }).detach();
        std::thread([&]() { Cheat::Triggerbot::run(); }).detach();

        Cheat::Player::StartFeatureThreads();

        std::thread([&]() { Cheat::StartConfiguration(); }).detach();

        Cheat::PlayerNames::Initialize();
        Cheat::PlayerNames::StartUpdateThread();
    }

    void C_Start()
    {
        while (!C_Five.IsInitialized())
        {
            C_Five.Initialize();

            if (!C_Five.IsInitialized())
                std::this_thread::sleep_for(std::chrono::seconds(5));
        }

        M_base::Overlay::Setup(C_Five.GetPid());
        M_base::Overlay::Initialize();


        if (M_base::Overlay::IsInitialized())
        {
            M_base::Interface Interface(M_base::Overlay::GetOverlayWindow(), M_base::Overlay::GetTargetWindow(), M_base::Overlay::dxGetDevice(), M_base::Overlay::dxGetDeviceContext());
            ImGuiIO& io = ImGui::GetIO();
            io.IniFilename = NULL;

            ImFontConfig iconsConfig;
            iconsConfig.MergeMode = true;
            iconsConfig.PixelSnapH = true;
            iconsConfig.OversampleH = 3;
            iconsConfig.OversampleV = 3;

            M_base::Overlay::SetupWindowProcHook(std::bind(&M_base::Interface::WindowProc, &Interface, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, std::placeholders::_4));

            std::thread([&Interface]() { Interface.process_keybinds(); }).detach();

            ImFontConfig cfgs;

            std::thread(StartThreads).detach();

            MSG Message;
            ZeroMemory(&Message, sizeof(Message));
            while (Message.message != WM_QUIT)
            {

                while (::PeekMessage(&Message, nullptr, 0U, 0U, PM_REMOVE))
                {
                    ::TranslateMessage(&Message);
                    ::DispatchMessage(&Message);
                    if (Message.message == WM_QUIT)
                        break;
                }


                ImGui::GetIO().MouseDrawCursor = Interface.GetMenuOpen();

                if (Interface.ResizeHeight != 0 || Interface.ResizeWidht != 0)
                {
                    M_base::Overlay::dxCleanupRenderTarget();
                    M_base::Overlay::dxGetSwapChain()->ResizeBuffers(0, Interface.ResizeWidht, Interface.ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
                    Interface.ResizeHeight = Interface.ResizeWidht = 0;
                    M_base::Overlay::dxCreateRenderTarget();
                }


                Interface.HandleMenuKey();
                M_base::Overlay::UpdateWindowPos();

                ImGui_ImplDX11_NewFrame();
                ImGui_ImplWin32_NewFrame();
                ImGui::NewFrame();
                

                if (!FontUpdated) {
                    font->update();
                    FontUpdated = true;
                }
                
                {
                    Cheat::ESP::run();
                    Cheat::Radar::run();
                    Cheat::VehicleESP::run();
                    Cheat::VehicleColor::run();
                    
                    Cheat::Aim::DrawBoneLines();
                    Cheat::Silent::DrawBoneLines();
                    Cheat::Triggerbot::DrawBoneLines();
                    
                    Cheat::Player::RenderPeekMarker();
                    
                    if (Interface.GetMenuOpen()) {
                        Interface.RenderGui();
                    }
                    
                    notify->setup_notify();

                    if (Config.Silent.Options.ShowFov) {
                        if (Config.Silent.Options.SilentDynamicFov) {   
                            ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(static_cast<float>(GetSystemMetrics(SM_CXSCREEN)) / 2.0f, static_cast<float>(GetSystemMetrics(SM_CYSCREEN)) / 2.0f), Config.Silent.Options.SilentFOVDynamic, Config.Silent.Options.SilentFovColorU32, 500, 1.5f);
                        }
                        else
                        {
                            ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(static_cast<float>(GetSystemMetrics(SM_CXSCREEN)) / 2.0f, static_cast<float>(GetSystemMetrics(SM_CYSCREEN)) / 2.0f), static_cast<float>(cfg->get<slider_int_t>("Silent FOV").callback), Config.Silent.Options.SilentFovColorU32, 500, 1.5f);
                        }
                    }

                    if (Config.Aimbot.Options.ShowFov)
                        ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(static_cast<float>(GetSystemMetrics(SM_CXSCREEN)) / 2.0f, static_cast<float>(GetSystemMetrics(SM_CYSCREEN)) / 2.0f), static_cast<float>(cfg->get<slider_int_t>("Aimbot FOV").callback), Config.Aimbot.Options.AimbotFovColorU32, 500, 1.5f);

                    if (Config.Triggerbot.Options.ShowFov)
                        ImGui::GetBackgroundDrawList()->AddCircle(ImVec2(static_cast<float>(GetSystemMetrics(SM_CXSCREEN)) / 2.0f, static_cast<float>(GetSystemMetrics(SM_CYSCREEN)) / 2.0f), static_cast<float>(cfg->get<slider_int_t>("Triggerbot FOV").callback), Config.Triggerbot.Options.TriggerbotFovColorU32, 500, 1.5f);

                }
                ImGui::EndFrame();
                ImGui::Render();

                M_base::Overlay::dxRefresh();
                ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
                M_base::Overlay::dxGetSwapChain()->Present(0, 0);

                if (g_Options.General.ShutDown)
                    return;

                std::this_thread::sleep_for(std::chrono::milliseconds(0));
            }
        }
    }

    void C_Stop()
    {
        if (!g_Options.General.ShutDown)
            return;

        M_base::Overlay::ShutDown();
        M_base::Overlay::dxShutDown();
        M_base::mem::DetachProcess();
    }
}
