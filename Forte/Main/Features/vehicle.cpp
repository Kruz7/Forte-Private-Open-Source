#include "vehicle.hpp"
#include <cmath>
#include <algorithm>
#include <cstdint>
#include "../FivemSDK/Fivem.hpp"
#include <Main/FivemSDK/GTADefines.hpp>
#include <Main/Options.hpp>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <Utils/Utilities/Memory.hpp>
#include <iostream>

namespace Cheat
{
    void DrawLineOutlines(ImVec2 from, ImVec2 to, ImColor color, float thickness)
    {
        ImDrawList* drawList = ImGui::GetBackgroundDrawList();
        drawList->AddLine(from + ImVec2(1, 1), to + ImVec2(1, 1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from + ImVec2(-1, -1), to + ImVec2(-1, -1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from + ImVec2(1, -1), to + ImVec2(1, -1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from + ImVec2(-1, 1), to + ImVec2(-1, 1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from, to, color, thickness);
    }

    void AddArc(ImDrawList* drawList, ImVec2 center, float radius, float startAngle, float endAngle, ImU32 col, float thickness = 1.0f, int numSegments = 32)
    {
        float step = (endAngle - startAngle) / numSegments;
        for (int i = 0; i < numSegments; i++)
        {
            float a0 = startAngle + step * i;
            float a1 = startAngle + step * (i + 1);
            ImVec2 p0(center.x + cosf(a0) * radius, center.y + sinf(a0) * radius);
            ImVec2 p1(center.x + cosf(a1) * radius, center.y + sinf(a1) * radius);
            drawList->AddLine(p0, p1, col, thickness);
        }
    }

    void VehicleESP::run()
    {
        if (!Config.VehicleESP.Options.Enable)
            return;

        try {
            auto LocalPlayerInfo = C_Five.GetLocalPlayerInfo();
            if (!LocalPlayerInfo.Ped)
                return;

            ImDrawList* DrawList = ImGui::GetBackgroundDrawList();
            if (!DrawList)
                return;

            std::lock_guard<std::mutex> lock(C_Five.GetLockLists2());
            std::vector<VehicleInfo> VehicleLists = C_Five.GetVehicleLists();
            if (VehicleLists.empty()) 
                return;

            auto localpos = LocalPlayerInfo.WorldPos;
            for (auto& vehicle : VehicleLists)
            {
                try {
                    auto Vehicle = vehicle.Vehicle;
                    if (!Vehicle) 
                        continue;

                    auto VehicleLocation = vehicle.Cordinates;
                    auto VehicleHealth = vehicle.Health;
                    auto VehicleLockState = vehicle.LockState;
                    auto VehicleDriver = vehicle.Driver;
                    auto VehicleName = vehicle.Name;

                    if (Config.VehicleESP.Options.ESPDistance < VehicleLocation.DistTo(localpos)) 
                        continue;

                    ImVec2 screenPos = C_Five.WorldToScreen(VehicleLocation);
                    if (screenPos.x == 0 && screenPos.y == 0)
                        continue;

                    if (!C_Five.IsOnScreen(screenPos))
                        continue;


                    if (Config.VehicleESP.Options.VehicleMarker)
                    {
                        DrawList->AddCircleFilled(screenPos + ImVec2(1, 1), 3, IM_COL32(0, 0, 0, 120));
                        DrawList->AddCircleFilled(screenPos + ImVec2(-1, -1), 3, IM_COL32(0, 0, 0, 120));
                        DrawList->AddCircleFilled(screenPos + ImVec2(1, -1), 3, IM_COL32(0, 0, 0, 120));
                        DrawList->AddCircleFilled(screenPos + ImVec2(-1, 1), 3, IM_COL32(0, 0, 0, 120));
                        DrawList->AddCircleFilled(screenPos, 3, IM_COL32(0, 0, 0, 120));
                        DrawList->AddCircleFilled(screenPos, 1, Config.VehicleESP.Options.VehicleMarkerColorU32);
                    }
                    
                    if (Config.VehicleESP.Options.VehicleHealth) {
                        float maxHealth = 1000.0f;
                        float health = std::clamp(VehicleHealth, 0.0f, maxHealth);
                        float barWidth = 40.0f;
                        float barHeight = 5.0f;
                        float filled = (health / maxHealth) * barWidth;
                        ImVec2 barPos = ImVec2(screenPos.x - barWidth / 2, screenPos.y + 7);

                        DrawList->AddRectFilled(barPos, ImVec2(barPos.x + barWidth, barPos.y + barHeight), IM_COL32(30, 30, 30, 200), 2.0f);
                        DrawList->AddRectFilled(barPos, ImVec2(barPos.x + filled, barPos.y + barHeight), ImGui::ColorConvertFloat4ToU32(Config.VehicleESP.Options.VehicleHealthColor), 2.0f);
                        DrawList->AddRect(barPos, ImVec2(barPos.x + barWidth, barPos.y + barHeight), IM_COL32(0, 0, 0, 255), 2.0f, 0, 1.0f);
                    }

                    if (Config.VehicleESP.Options.VehicleSnapline) {
                        ImVec2 LinePos;
                        switch (Config.VehicleESP.Options.VehicleSnaplinePlacement) {
                            case 0: // Bottom
                                LinePos = ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y);
                                break;
                            case 1: // Top
                                LinePos = ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2);
                            break;
                            case 2: // Center
                                LinePos = ImVec2(ImGui::GetIO().DisplaySize.x / 2, 0);
                                break;
                            default:
                                LinePos = ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y);
                                break;
                        }
                        DrawLineOutlines(screenPos, LinePos, Config.VehicleESP.Options.VehicleSnaplineColorU32, 1.f);
                    }


                    

                    if (Config.VehicleESP.Options.VehicleName && !VehicleName.empty()) {
                        float distance = VehicleLocation.DistTo(localpos);
                        std::string displayText = ">>> ";
                        
                        if (VehicleDriver) {
                            displayText += "[D] ";
                        } else if (VehicleLockState) {
                            displayText += "[K] ";
                        }
                        
                        displayText += VehicleName + " (" + std::to_string((int)distance) + "m) <<<";
                        
                        ImVec2 textSize = ImGui::CalcTextSize(displayText.c_str());
                        ImVec2 textPos = ImVec2(screenPos.x - textSize.x / 2.f, screenPos.y + 20.f);
                        
                        ImU32 textColor = Config.VehicleESP.Options.VehicleNameColorU32;
                        if (VehicleDriver) {
                            textColor = IM_COL32(255, 165, 0, 255);
                        } else if (VehicleLockState) {
                            textColor = IM_COL32(255, 0, 0, 255);
                        }
                        
                        DrawList->AddText(ImVec2(textPos.x + 1.f, textPos.y + 1.f), IM_COL32(0, 0, 0, 200), displayText.c_str());
                        DrawList->AddText(textPos, textColor, displayText.c_str());
                    }
                }
                catch (...) {
                    continue;
                }
            }
        }
        catch (...) {
            return;
        }
    }

    namespace VehicleColor
    {
        uint64_t get_vehicle_draw_handler(uint64_t c_vehicle)
        {
            return M_base::mem::Read<uint64_t>(c_vehicle + 0x48);
        }

        uint64_t get_custom_shader_effect_vehicle(uint64_t c_vehicle)
        {
            return M_base::mem::Read<uint64_t>(get_vehicle_draw_handler(c_vehicle) + 0x20);
        }

        void set_primary_vehicle_color(uint64_t c_vehicle, int r, int g, int b) 
        {
            if (!c_vehicle)
                return;

            uint64_t custom_shader_effect_vehicle = get_custom_shader_effect_vehicle(c_vehicle);

            M_base::mem::WriteMemory<int>(custom_shader_effect_vehicle + 0xA4, 0xFF000000 | (r << 16) | (g << 8) | b);
        }

        void set_secondary_vehicle_color(uint64_t c_vehicle, int r, int g, int b) 
        {
            if (!c_vehicle)
                return;

            uint64_t custom_shader_effect_vehicle = get_custom_shader_effect_vehicle(c_vehicle);

            M_base::mem::WriteMemory<int>(custom_shader_effect_vehicle + 0xA8, 0xFF000000 | (r << 16) | (g << 8) | b);
        }

        void run()
        {
            if (!Config.VehicleMisc.Options.VehicleColor)
                return;

            try {
                auto lplayer = C_Five.GetLocalPlayerInfo();
                if (!lplayer.Ped)
                    return;

                auto c_vehicle = lplayer.Ped->GetLastVehicle();
                if (!c_vehicle)
                    return;

                if (Config.VehicleMisc.Options.PrimaryColor) {
                    set_primary_vehicle_color(
                        (uint64_t)c_vehicle, 
                        Config.VehicleMisc.Options.PrimaryR, 
                        Config.VehicleMisc.Options.PrimaryG, 
                        Config.VehicleMisc.Options.PrimaryB
                    );
                }

                if (Config.VehicleMisc.Options.SecondaryColor) {
                    set_secondary_vehicle_color(
                        (uint64_t)c_vehicle, 
                        Config.VehicleMisc.Options.SecondaryR, 
                        Config.VehicleMisc.Options.SecondaryG, 
                        Config.VehicleMisc.Options.SecondaryB
                    );
                }
            }
            catch (...) {
                return;
            }
        }
    }
}