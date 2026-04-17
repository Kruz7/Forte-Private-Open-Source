#include "esp.hpp"
#include "tracer.hpp"
#include <cmath>
#include <algorithm>
#include "../FivemSDK/Fivem.hpp"
#include <Main/FivemSDK/GTADefines.hpp>
#include <Main/FivemSDK/Offsets.hpp>
#include <Main/Options.hpp>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <iostream>

namespace Cheat
{
    int HealthMax = 200;

    int bone_positions[][2] = {
        {0, 7},
        {7, 6},
        {7, 5},
        {7, 8},
        {8, 3},
        {8, 4}
    };

    void DrawLineOutline(ImVec2 from, ImVec2 to, ImColor color, float thickness)
    {
        ImDrawList* drawList = ImGui::GetBackgroundDrawList();
        drawList->AddLine(from + ImVec2(1, 1), to + ImVec2(1, 1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from + ImVec2(-1, -1), to + ImVec2(-1, -1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from + ImVec2(1, -1), to + ImVec2(1, -1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from + ImVec2(-1, 1), to + ImVec2(-1, 1), ImColor(0, 0, 0, 120), thickness + 1.f);
        drawList->AddLine(from, to, color, thickness);
    }

    void DrawArrowTriangleOutlined(ImDrawList* drawList, ImVec2 start, ImVec2 end, ImColor color, float thickness = 2.0f) {
        ImVec2 direction = ImVec2(end.x - start.x, end.y - start.y);
        float length = sqrt(direction.x * direction.x + direction.y * direction.y);
        direction.x /= length;
        direction.y /= length;

        float arrowSize = 20.0f;
        float baseWidth = 50.0f;

        ImVec2 tip = end;

        ImVec2 baseLeft = ImVec2(
            end.x - direction.x * arrowSize - direction.y * (baseWidth / 2),
            end.y - direction.y * arrowSize + direction.x * (baseWidth / 2)
        );

        ImVec2 baseRight = ImVec2(
            end.x - direction.x * arrowSize + direction.y * (baseWidth / 2),
            end.y - direction.y * arrowSize - direction.x * (baseWidth / 2)
        );

        ImVec2 shadowOffset = ImVec2(3, 3);
        ImColor shadowColor = ImColor(0, 0, 0, 150);
        drawList->AddTriangleFilled(tip + shadowOffset, baseLeft + shadowOffset, baseRight + shadowOffset, shadowColor);

        drawList->AddTriangleFilled(tip, baseLeft, baseRight, color);

        ImColor outlineColor = ImColor(255, 255, 255, 150);
        drawList->AddLine(tip, baseLeft, outlineColor, thickness);
        drawList->AddLine(tip, baseRight, outlineColor, thickness);
        drawList->AddLine(baseLeft, baseRight, outlineColor, thickness);

        drawList->AddCircleFilled(tip, 4.0f, outlineColor);
    }

    ImColor DarkenColor(ImColor color, float factor) {
        return ImColor(color.Value.x * factor, color.Value.y * factor, color.Value.z * factor, color.Value.w);
    }

    void ESP::run()
    {
        if (!Config.ESP.Options.Enable)
            return;


        auto LocalPlayerInfo = C_Five.GetLocalPlayerInfo();
        if (!LocalPlayerInfo.Ped)
            return;

        
        ImDrawList* DrawList = ImGui::GetBackgroundDrawList();
        std::lock_guard<std::mutex> lock(C_Five.GetLockLists());
        std::vector<Entity> PedList = C_Five.GetEntitiyList();
        if (PedList.empty()) return;


        for (auto& entity : PedList)
        {
            auto EntityPed = entity.StaticInfo;
            if (!EntityPed.Ped)
                continue;

            if (!Config.ESP.Options.ShowLocalPlayer && EntityPed.Ped == LocalPlayerInfo.Ped) continue;

            if (Config.ESP.Options.IgnoreInvisible && !entity.Visible) continue;
            if (Config.ESP.Options.IgnoreFriends && entity.IsFriend) continue;
            if (Config.ESP.Options.IgnoreNPC && EntityPed.bIsNPC) continue;
            if (entity.Distance > Config.ESP.Options.ESPDistance) continue;

            ImVec2 PedLocation = entity.PedLocation;

            ImVec2 Head = entity.HeadPos;
            ImVec2 LeftFoot = entity.LeftFootPos;
            ImVec2 RightFoot = entity.RightFootPos;

            float Height = -Head.y;

            if (LeftFoot.y > RightFoot.y)
                Height += LeftFoot.y;
            else
                Height += RightFoot.y;

            ImVec2 Padding[4] = { ImVec2(0, 0), ImVec2(0, 0), ImVec2(0, 0), ImVec2(0, 0) };


            float Width = Height / 1.8f;
            float PedCenterY = Head.y + Height / 2.f;
            Height *= 1.2f;
            float NewWidth = Width * 1.2f;


            if (Config.ESP.NameESP.Enable) {
                float halfWidth = (NewWidth / 2) * (Config.ESP.Box.BoxSize / 10.0f);
                float pTop = PedCenterY - Height / 2;
                float pBottom = PedCenterY + Height / 2;
            
                std::string name = EntityPed.Name;
                if (name == "Unknown") {
                    name = "NPC";
                }
            
                ImVec2 textSize = ImGui::CalcTextSize(name.c_str());
                ImVec2 textPos;
            
                switch (Config.ESP.NameESP.NamePlacement) {
                    case 0: // Bottom
                        textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom);
                        break;
                    case 1: // Top
                        textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pTop - textSize.y);
                        break;
                    case 2: // Left upper
                        textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pTop);
                        break;
                    case 3: // Right upper
                        textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pTop);
                        break;
                    case 4: // Left lower
                        textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pBottom - 40.f);
                        break;
                    case 5: // Right lower
                        textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pBottom - 40.f);
                        break;
                    default:
                        textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom - textSize.y);
                        break;
                }
            
                DrawList->AddText(textPos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), name.c_str());
                DrawList->AddText(textPos, Config.ESP.NameESP.NameColorU32, name.c_str());
                DrawList->AddText(textPos, Config.ESP.NameESP.NameColorU32, name.c_str());
            }



            if (Config.ESP.HealthBarESP.Enable) {
                float Health = entity.Health;
                ImVec2 BarPos, BarSize, FillPos, FillSize;
                float barWidth = 2.0f;
                float barHeight = Height;
                float spacing = 3.0f;
                float cornerRadius = 3.0f;
                
                float healthPercentage = Health / HealthMax;
                if (healthPercentage > 1.0f) healthPercentage = 1.0f;
                if (healthPercentage < 0.0f) healthPercentage = 0.0f;

                switch (Config.ESP.HealthBarESP.HealthBarPlacement)
                {
                case 0: // Left
                    BarPos = ImVec2(PedLocation.x - NewWidth / 2 - spacing - barWidth, PedCenterY - barHeight / 2);
                    BarSize = ImVec2(barWidth, barHeight);
                    FillSize = ImVec2(barWidth, barHeight * healthPercentage);
                    FillPos = ImVec2(BarPos.x, BarPos.y + barHeight - FillSize.y);
                    break;

                case 1: // Bottom
                    BarPos = ImVec2(PedLocation.x - NewWidth / 2, PedCenterY + Height / 2 + Padding[2].y + 5);
                    BarSize = ImVec2(NewWidth, barWidth);
                    FillSize = ImVec2(NewWidth * healthPercentage, barWidth);
                    FillPos = BarPos;
                    break;

                case 2: // Right
                    BarPos = ImVec2(PedLocation.x + NewWidth / 2 + spacing, PedCenterY - barHeight / 2);
                    BarSize = ImVec2(barWidth, barHeight);
                    FillSize = ImVec2(barWidth, barHeight * healthPercentage);
                    FillPos = ImVec2(BarPos.x, BarPos.y + barHeight - FillSize.y);
                    break;

                case 3: // Top
                    BarPos = ImVec2(PedLocation.x - NewWidth / 2, PedCenterY - Height / 2 - Padding[2].y - 5);
                    BarSize = ImVec2(NewWidth, barWidth);
                    FillSize = ImVec2(NewWidth * healthPercentage, barWidth);
                    FillPos = BarPos;
                    break;

                default:
                    BarSize = ImVec2(0, 0);
                    FillSize = ImVec2(0, 0);
                    break;
                }

                if (BarSize.x > 0 && BarSize.y > 0) {
                    ImU32 backgroundColor = IM_COL32(20, 20, 20, 180);
                    ImU32 borderColor = IM_COL32(60, 60, 60, 255);
                    
                    ImU32 healthColor;
                    if (healthPercentage < 0.2f) {
                        healthColor = IM_COL32(255, 30, 30, 255); // Kırmızı - Kritik
                    } else if (healthPercentage < 0.4f) {
                        healthColor = IM_COL32(255, 100, 20, 255); // Turuncu - Düşük
                    } else if (healthPercentage < 0.7f) {
                        healthColor = IM_COL32(255, 180, 40, 255); // Sarı - Orta
                    } else if (healthPercentage < 0.9f) {
                        healthColor = IM_COL32(100, 255, 100, 255); // Açık Yeşil - İyi
                    } else {
                        healthColor = IM_COL32(40, 255, 80, 255); // Yeşil - Mükemmel
                    }

                    DrawList->AddRectFilled(BarPos, BarPos + BarSize, backgroundColor, cornerRadius);
                    DrawList->AddRect(BarPos, BarPos + BarSize, borderColor, cornerRadius, 0, 0.8f);
                    
                    if (FillSize.x > 0 && FillSize.y > 0) {
                        DrawList->AddRectFilled(FillPos, FillPos + FillSize, healthColor, cornerRadius);
                        
                        float glowIntensity = 0.3f + 0.2f * std::sin(static_cast<float>(ImGui::GetTime()) * 3.0f);
                        ImU32 glowColor = IM_COL32(
                            (int)((healthColor >> IM_COL32_R_SHIFT) & 0xFF),
                            (int)((healthColor >> IM_COL32_G_SHIFT) & 0xFF),
                            (int)((healthColor >> IM_COL32_B_SHIFT) & 0xFF),
                            (int)(glowIntensity * 255)
                        );
                        DrawList->AddRect(FillPos, FillPos + FillSize, glowColor, cornerRadius, 0, 1.2f);
                    }
                }

                if (Config.ESP.HealthBarESP.HealthBarTextEnable) {
                    std::string healthText = std::to_string((int)Health);
                    ImVec2 textSize = ImGui::CalcTextSize(healthText.c_str());
                    ImVec2 textPos;
                    
                    switch (Config.ESP.HealthBarESP.HealthBarTextPlacement) {
                        case 0: // Center of bar - Health değerine göre pozisyon ayarla
                            if (Config.ESP.HealthBarESP.HealthBarPlacement == 1 || Config.ESP.HealthBarESP.HealthBarPlacement == 3) {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2 + healthOffset, BarPos.y + BarSize.y / 2 - textSize.y / 2);
                            } else {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y / 2 - textSize.y / 2 + healthOffset);
                            }
                            break;
                        case 1: // Above bar
                            if (Config.ESP.HealthBarESP.HealthBarPlacement == 1 || Config.ESP.HealthBarESP.HealthBarPlacement == 3) {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y - textSize.y - 5);
                            } else {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y - textSize.y - 5);
                            }
                            break;
                        case 2: // Below bar
                            if (Config.ESP.HealthBarESP.HealthBarPlacement == 1 || Config.ESP.HealthBarESP.HealthBarPlacement == 3) {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y + 5);
                            } else {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y + 5);
                            }
                            break;
                        case 3: // Left of bar - Health değerine göre pozisyon ayarla
                            if (Config.ESP.HealthBarESP.HealthBarPlacement == 1 || Config.ESP.HealthBarESP.HealthBarPlacement == 3) {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x - textSize.x - 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + healthOffset);
                            } else {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x - textSize.x - 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + healthOffset);
                            }
                            break;
                        case 4: // Right of bar - Health değerine göre pozisyon ayarla
                            if (Config.ESP.HealthBarESP.HealthBarPlacement == 1 || Config.ESP.HealthBarESP.HealthBarPlacement == 3) {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x + BarSize.x + 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + healthOffset);
                            } else {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x + BarSize.x + 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + healthOffset);
                            }
                            break;
                        default:
                            if (Config.ESP.HealthBarESP.HealthBarPlacement == 1 || Config.ESP.HealthBarESP.HealthBarPlacement == 3) {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2 + healthOffset, BarPos.y + BarSize.y / 2 - textSize.y / 2);
                            } else {
                                float healthOffset = (1.0f - healthPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y / 2 - textSize.y / 2 + healthOffset);
                            }
                            break;
                    }
                    
                    DrawList->AddText(textPos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), healthText.c_str());
                    DrawList->AddText(textPos, Config.ESP.HealthBarESP.HealthBarTextColorU32, healthText.c_str());
                }
            }

            if (Config.ESP.ArmorBarESP.Enable) {
                float Armor = entity.Armor;
                ImVec2 BarPos, BarSize, FillPos, FillSize;
                float barWidth = 2.0f;
                float barHeight = Height;
                float spacing = 3.0f;
                float cornerRadius = 3.0f;
                
                float armorPercentage = Armor / 100.0f;
                if (armorPercentage > 1.0f) armorPercentage = 1.0f;
                if (armorPercentage < 0.0f) armorPercentage = 0.0f;

                switch (Config.ESP.ArmorBarESP.ArmorBarPlacement)
                {
                case 0: // Left
                    BarPos = ImVec2(PedLocation.x - NewWidth / 2 - spacing - barWidth - 8, PedCenterY - barHeight / 2);
                    BarSize = ImVec2(barWidth, barHeight);
                    FillSize = ImVec2(barWidth, barHeight * armorPercentage);
                    FillPos = ImVec2(BarPos.x, BarPos.y + barHeight - FillSize.y);
                    break;

                case 1: // Bottom
                    BarPos = ImVec2(PedLocation.x - NewWidth / 2, PedCenterY + Height / 2 + Padding[2].y + 15);
                    BarSize = ImVec2(NewWidth, barWidth);
                    FillSize = ImVec2(NewWidth * armorPercentage, barWidth);
                    FillPos = BarPos;
                    break;

                case 2: // Right
                    BarPos = ImVec2(PedLocation.x + NewWidth / 2 + spacing + 8, PedCenterY - barHeight / 2);
                    BarSize = ImVec2(barWidth, barHeight);
                    FillSize = ImVec2(barWidth, barHeight * armorPercentage);
                    FillPos = ImVec2(BarPos.x, BarPos.y + barHeight - FillSize.y);
                    break;

                case 3: // Top
                    BarPos = ImVec2(PedLocation.x - NewWidth / 2, PedCenterY - Height / 2 - Padding[2].y - 15);
                    BarSize = ImVec2(NewWidth, barWidth);
                    FillSize = ImVec2(NewWidth * armorPercentage, barWidth);
                    FillPos = BarPos;
                    break;

                default:
                    BarSize = ImVec2(0, 0);
                    FillSize = ImVec2(0, 0);
                    break;
                }

                if (BarSize.x > 0 && BarSize.y > 0) {
                    ImU32 backgroundColor = IM_COL32(20, 20, 20, 180);
                    ImU32 borderColor = IM_COL32(60, 60, 60, 255);
                    
                    ImU32 armorColor;
                    if (armorPercentage < 0.2f) {
                        armorColor = IM_COL32(80, 40, 120, 255); // Koyu Mor - Kritik
                    } else if (armorPercentage < 0.4f) {
                        armorColor = IM_COL32(120, 60, 180, 255); // Mor - Düşük
                    } else if (armorPercentage < 0.7f) {
                        armorColor = IM_COL32(60, 120, 255, 255); // Mavi - Orta
                    } else if (armorPercentage < 0.9f) {
                        armorColor = IM_COL32(40, 180, 255, 255); // Açık Mavi - İyi
                    } else {
                        armorColor = IM_COL32(0, 255, 255, 255); // Cyan - Mükemmel
                    }

                    DrawList->AddRectFilled(BarPos, BarPos + BarSize, backgroundColor, cornerRadius);
                    DrawList->AddRect(BarPos, BarPos + BarSize, borderColor, cornerRadius, 0, 0.8f);
                    
                    if (FillSize.x > 0 && FillSize.y > 0) {
                        DrawList->AddRectFilled(FillPos, FillPos + FillSize, armorColor, cornerRadius);
                        
                        float glowIntensity = 0.3f + 0.2f * std::sin(static_cast<float>(ImGui::GetTime()) * 3.0f);
                        ImU32 glowColor = IM_COL32(
                            (int)((armorColor >> IM_COL32_R_SHIFT) & 0xFF),
                            (int)((armorColor >> IM_COL32_G_SHIFT) & 0xFF),
                            (int)((armorColor >> IM_COL32_B_SHIFT) & 0xFF),
                            (int)(glowIntensity * 255)
                        );
                        DrawList->AddRect(FillPos, FillPos + FillSize, glowColor, cornerRadius, 0, 1.2f);
                    }
                }

                if (Config.ESP.ArmorBarESP.ArmorBarTextEnable) {
                    std::string armorText = std::to_string((int)Armor);
                    ImVec2 textSize = ImGui::CalcTextSize(armorText.c_str());
                    ImVec2 textPos;
                    
                    switch (Config.ESP.ArmorBarESP.ArmorBarTextPlacement) {
                        case 0: // Center of bar - Armor değerine göre pozisyon ayarla
                            if (Config.ESP.ArmorBarESP.ArmorBarPlacement == 1 || Config.ESP.ArmorBarESP.ArmorBarPlacement == 3) {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2 + armorOffset, BarPos.y + BarSize.y / 2 - textSize.y / 2);
                            } else {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y / 2 - textSize.y / 2 + armorOffset);
                            }
                            break;
                        case 1: // Above bar
                            if (Config.ESP.ArmorBarESP.ArmorBarPlacement == 1 || Config.ESP.ArmorBarESP.ArmorBarPlacement == 3) {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y - textSize.y - 5);
                            } else {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y - textSize.y - 5);
                            }
                            break;
                        case 2: // Below bar
                            if (Config.ESP.ArmorBarESP.ArmorBarPlacement == 1 || Config.ESP.ArmorBarESP.ArmorBarPlacement == 3) {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y + 5);
                            } else {
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y + 5);
                            }
                            break;
                        case 3: // Left of bar - Armor değerine göre pozisyon ayarla
                            if (Config.ESP.ArmorBarESP.ArmorBarPlacement == 1 || Config.ESP.ArmorBarESP.ArmorBarPlacement == 3) {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x - textSize.x - 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + armorOffset);
                            } else {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x - textSize.x - 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + armorOffset);
                            }
                            break;
                        case 4: // Right of bar - Armor değerine göre pozisyon ayarla
                            if (Config.ESP.ArmorBarESP.ArmorBarPlacement == 1 || Config.ESP.ArmorBarESP.ArmorBarPlacement == 3) {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x + BarSize.x + 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + armorOffset);
                            } else {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x + BarSize.x + 5, BarPos.y + BarSize.y / 2 - textSize.y / 2 + armorOffset);
                            }
                            break;
                        default:
                            if (Config.ESP.ArmorBarESP.ArmorBarPlacement == 1 || Config.ESP.ArmorBarESP.ArmorBarPlacement == 3) {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.x;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2 + armorOffset, BarPos.y + BarSize.y / 2 - textSize.y / 2);
                            } else {
                                float armorOffset = (1.0f - armorPercentage) * BarSize.y;
                                textPos = ImVec2(BarPos.x + BarSize.x / 2 - textSize.x / 2, BarPos.y + BarSize.y / 2 - textSize.y / 2 + armorOffset);
                            }
                            break;
                    }
                    
                    DrawList->AddText(textPos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), armorText.c_str());
                    DrawList->AddText(textPos, Config.ESP.ArmorBarESP.ArmorBarTextColorU32, armorText.c_str());
                }
            }
        
            
            if (Config.ESP.DistanceESP.Enable) {
                std::string distancetext = "[" + std::to_string((int)entity.Distance) + xorstr_("m") + "]";
                ImVec2 textSize = ImGui::CalcTextSize(distancetext.c_str());
            
                ImVec2 textPos;
                float halfWidth = (NewWidth / 2) * (Config.ESP.Box.BoxSize / 10.0f);
                float pTop = PedCenterY - Height / 2;
                float pBottom = PedCenterY + Height / 2;
            
                switch (Config.ESP.DistanceESP.DistancePlacement) {
                    case 0: // Bottom
                        textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom + 10.f);
                        break;
                    case 1: // Top
                        textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pTop - textSize.y - 10.f);
                        break;
                    case 2: // Left upper
                        textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pTop - textSize.y);
                        break;
                    case 3: // Right upper
                        textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pTop - textSize.y);
                        break;
                    case 4: // Left lower
                        textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pBottom - 40.f + 10.f);
                        break;
                    case 5: // Right lower
                        textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pBottom - 40.f + 10.f);
                        break;
                    default:
                        textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom + 10.f);
                        break;
                }
            
                DrawList->AddText(textPos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), distancetext.c_str());
                DrawList->AddText(textPos, Config.ESP.DistanceESP.DistanceColorU32, distancetext.c_str());
                DrawList->AddText(textPos, Config.ESP.DistanceESP.DistanceColorU32, distancetext.c_str());

            }

            if (Config.ESP.IDESP.Enable) {
                uint64_t playerInfo = M_base::mem::Read<uint64_t, uint64_t>(reinterpret_cast<uint64_t>(EntityPed.Ped) + PlayerInfo);
                if (playerInfo) {
                    int playerId = M_base::mem::Read<int, uint64_t>(playerInfo + Id);
                    std::string idText = "ID: " + std::to_string(playerId);
                    ImVec2 textSize = ImGui::CalcTextSize(idText.c_str());
                
                    ImVec2 textPos;
                    float halfWidth = (NewWidth / 2) * (Config.ESP.Box.BoxSize / 10.0f);
                    float pTop = PedCenterY - Height / 2;
                    float pBottom = PedCenterY + Height / 2;
                
                    switch (Config.ESP.IDESP.IDPlacement) {
                        case 0: // Bottom
                            textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom + 20.f);
                            break;
                        case 1: // Top
                            textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pTop - textSize.y - 20.f);
                            break;
                        case 2: // Left upper
                            textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pTop);
                            break;
                        case 3: // Right upper
                            textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pTop);
                            break;
                        case 4: // Left lower
                            textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pBottom - 40.f);
                            break;
                        case 5: // Right lower
                            textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pBottom - 40.f);
                            break;
                        default:
                            textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom + 20.f);
                            break;
                    }
                
                    DrawList->AddText(textPos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), idText.c_str());
                    DrawList->AddText(textPos, Config.ESP.IDESP.IDColorU32, idText.c_str());
                }
            }
            
            if (Config.ESP.WeaponESP.Enable) {
                CWeaponManager* WeaponManager = EntityPed.Ped->GetWeaponManager();
                if (WeaponManager) {
                    CWeaponInfo* WeaponInfo = WeaponManager->GetWeaponInfo();
                    if (WeaponInfo) {
                        std::string WeaponName = WeaponInfo->GetWeaponName();
                        if (!WeaponName.empty()) {
                            ImVec2 textSize = ImGui::CalcTextSize(WeaponName.c_str());
            
                            ImVec2 textPos;
                            float halfWidth = (NewWidth / 2) * (Config.ESP.Box.BoxSize / 10.0f);
                            float pTop = PedCenterY - Height / 2;
                            float pBottom = PedCenterY + Height / 2;
            
                            switch (Config.ESP.WeaponESP.WeaponPlacement) {
                                case 0: // Bottom
                                    textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom + 20.f);
                                    break;
                                case 1: // Top
                                    textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pTop - textSize.y - 20.f);
                                    break;
                                case 2: // Left upper
                                    textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pTop - textSize.y - 10.f);
                                    break;
                                case 3: // Right upper
                                    textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pTop - textSize.y - 10.f);
                                    break;
                                case 4: // Left lower
                                    textPos = ImVec2(PedLocation.x - halfWidth - textSize.x - 8.f, pBottom - 40.f + 20.f);
                                    break;
                                case 5: // Right lower
                                    textPos = ImVec2(PedLocation.x + halfWidth + 8.f, pBottom - 40.f + 20.f);
                                    break;
                                default:
                                    textPos = ImVec2(PedLocation.x - textSize.x / 2.f, pBottom + 20.f);
                                    break;
                            }
            
                            DrawList->AddText(textPos + ImVec2(1, 1), IM_COL32(0, 0, 0, 200), WeaponName.c_str());
                            DrawList->AddText(textPos, Config.ESP.WeaponESP.WeaponColorU32, WeaponName.c_str());
                            DrawList->AddText(textPos, Config.ESP.WeaponESP.WeaponColorU32, WeaponName.c_str());

                        }
                    }
                }
            }

            if (Config.ESP.LineESP.Enable)
            {
                ImVec2 LinePos;
                switch (Config.ESP.LineESP.LinePlacement) {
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
                DrawLineOutline(LinePos, PedLocation, Config.ESP.LineESP.LineColorU32, Config.ESP.LineESP.LineThickness);
            }


            if (Config.ESP.OffscreenESP.Enable)   {
                if (entity.Distance <= Config.ESP.OffscreenESP.OffscreenRange)
                {
                    ImVec2 screenCenter = ImVec2(ImGui::GetIO().DisplaySize.x / 2, ImGui::GetIO().DisplaySize.y / 2);
                    ImVec2 screenSize = ImGui::GetIO().DisplaySize;
                    
                    bool isOffScreen = false;
                    ImVec2 directionToPed = ImVec2(0, 0);
                    
                    if (PedLocation.x < 0 || PedLocation.x > screenSize.x || PedLocation.y < 0 || PedLocation.y > screenSize.y)
                    {
                        isOffScreen = true;
                        directionToPed = ImVec2(PedLocation.x - screenCenter.x, PedLocation.y - screenCenter.y);
                        float length = sqrt(directionToPed.x * directionToPed.x + directionToPed.y * directionToPed.y);
                        if (length > 0) {
                            directionToPed.x /= length;
                            directionToPed.y /= length;
                        }
                    }
                    else
                    {
                        float distanceFromCenter = sqrt((PedLocation.x - screenCenter.x) * (PedLocation.x - screenCenter.x) + (PedLocation.y - screenCenter.y) * (PedLocation.y - screenCenter.y));
                        
                        if (distanceFromCenter > Config.ESP.OffscreenESP.OffscreenCenterThreashold)
                        {
                            isOffScreen = true;
                            directionToPed = ImVec2(PedLocation.x - screenCenter.x, PedLocation.y - screenCenter.y);
                            float length = sqrt(directionToPed.x * directionToPed.x + directionToPed.y * directionToPed.y);
                            if (length > 0) {
                                directionToPed.x /= length;
                                directionToPed.y /= length;
                            }
                        }
                    }
                    
                    if (isOffScreen)
                    {
                        ImColor color = Config.ESP.OffscreenESP.OffscreenColorU32;
                        
                        if (!entity.Visible && Config.ESP.Options.IgnoreInvisible) {
                            color = DarkenColor(color, 0.3f);
                        }

                        static float animationTime = 0.0f;
                        animationTime += ImGui::GetIO().DeltaTime * 0.10f;
                        if (animationTime > 1.0f)
                            animationTime = 0.0f;

                        float arrowDistanceFromCenter = 100.0f + sin(animationTime * 3.14f) * 10.0f;
                        ImVec2 arrowPos = ImVec2(screenCenter.x + directionToPed.x * arrowDistanceFromCenter, screenCenter.y + directionToPed.y * arrowDistanceFromCenter);
                        ImVec2 arrowEndPos = ImVec2(screenCenter.x + directionToPed.x * (arrowDistanceFromCenter + 20.0f), screenCenter.y + directionToPed.y * (arrowDistanceFromCenter + 20.0f));
                        
                        ImColor animatedColor = color;
                        if (Config.ESP.OffscreenESP.OffscreenMovementType == 1) {
                            animatedColor.Value.w = 0.8f + sin(animationTime * 6.28f) * 0.2f;
                        }
                        
                        DrawArrowTriangleOutlined(DrawList, arrowPos, arrowEndPos, animatedColor, 2.0f);
                    }
                }
            }


            if (Config.ESP.Box.Enable)
            {
                float halfWidth = (NewWidth / 2) * (Config.ESP.Box.BoxSize / 10.0f);
                float pTop = PedCenterY - Height / 2;
                float pBottom = PedCenterY + Height / 2;
                float cornerScale = Height * 0.25f;
            
                auto DrawBoxLine = [&](ImVec2 from, ImVec2 to) {
                    if (Config.ESP.Box.BoxLineType == 0)
                        DrawLineOutline(from, to, Config.ESP.Box.BoxColor, Config.ESP.Box.BoxLineThickness);
                    else
                        DrawList->AddLine(from, to, Config.ESP.Box.BoxColorU32, Config.ESP.Box.BoxLineThickness);
                };
            
                auto DrawBox = [&](bool cornerBox) {
                    if (!cornerBox)
                    {
                        DrawBoxLine({ PedLocation.x - halfWidth, pTop }, { PedLocation.x + halfWidth, pTop });
                        DrawBoxLine({ PedLocation.x - halfWidth, pTop }, { PedLocation.x - halfWidth, pBottom });
                        DrawBoxLine({ PedLocation.x + halfWidth, pTop }, { PedLocation.x + halfWidth, pBottom });
                        DrawBoxLine({ PedLocation.x - halfWidth, pBottom }, { PedLocation.x + halfWidth, pBottom });
                    }
                    else
                    {
                        DrawBoxLine({ PedLocation.x - halfWidth, pTop }, { PedLocation.x - halfWidth + cornerScale, pTop });
                        DrawBoxLine({ PedLocation.x + halfWidth, pTop }, { PedLocation.x + halfWidth - cornerScale, pTop });
            
                        DrawBoxLine({ PedLocation.x - halfWidth, pTop }, { PedLocation.x - halfWidth, pTop + cornerScale });
                        DrawBoxLine({ PedLocation.x - halfWidth, pBottom }, { PedLocation.x - halfWidth, pBottom - cornerScale });
            
                        DrawBoxLine({ PedLocation.x + halfWidth, pTop }, { PedLocation.x + halfWidth, pTop + cornerScale });
                        DrawBoxLine({ PedLocation.x + halfWidth, pBottom }, { PedLocation.x + halfWidth, pBottom - cornerScale });
            
                        DrawBoxLine({ PedLocation.x - halfWidth, pBottom }, { PedLocation.x - halfWidth + cornerScale, pBottom });
                        DrawBoxLine({ PedLocation.x + halfWidth, pBottom }, { PedLocation.x + halfWidth - cornerScale, pBottom });
                    }
                };
            
                DrawBox(Config.ESP.Box.BoxType == 1); // BoxType 1 = corner box, 0 = full box
            }


            if (Config.ESP.Skeleton.Enable) {

            
                auto DrawSkeletonLine = [&](ImVec2 p1, ImVec2 p2, ImColor col)
                {
                    if (Config.ESP.Skeleton.SkeletonLineType == 0)
                        DrawLineOutline(p1, p2, col, Config.ESP.Skeleton.SkeletonLineThickness);
                    else
                        ImGui::GetBackgroundDrawList()->AddLine(p1, p2, col, Config.ESP.Skeleton.SkeletonLineThickness);
                };
            
                if (Config.ESP.Skeleton.SkeletonType == 0) {
                    for (int i = 0; i < 6; ++i) {
                        Vector3D bone_1 = C_Five.GetBone(entity, bone_positions[i][0]);
                        Vector3D bone_2 = C_Five.GetBone(entity, bone_positions[i][1]);
            
                        if (bone_1.x == 0 && bone_1.y == 0 && bone_1.z == 0) continue;
                        if (bone_2.x == 0 && bone_2.y == 0 && bone_2.z == 0) continue;
            
                        ImVec2 screen_1 = C_Five.WorldToScreen(bone_1);
                        ImVec2 screen_2 = C_Five.WorldToScreen(bone_2);
            
                        if (screen_1.x <= 0 || screen_1.y <= 0 || screen_2.x <= 0 || screen_2.y <= 0) continue;
            
                        DrawSkeletonLine(screen_1, screen_2, Config.ESP.Skeleton.SkeletonColor);
                    }
                }
            
                if (Config.ESP.Skeleton.SkeletonType == 1) {
                    uintptr_t FragInstNMGta = M_base::mem::Read<uintptr_t>((uintptr_t)EntityPed.Ped + 0x1430);
                    uintptr_t v9 = M_base::mem::Read<uintptr_t>(FragInstNMGta + 0x68);
                    if (!v9) return;
            
                    cSkeleton_t Skeleton;
                    Skeleton.m_pSkeleton = M_base::mem::Read<uintptr_t>(v9 + 0x178);
                    Skeleton.crSkeletonData.Ptr = M_base::mem::Read<uintptr_t>(Skeleton.m_pSkeleton);
                    Skeleton.crSkeletonData.m_Used = M_base::mem::Read<unsigned int>(Skeleton.crSkeletonData.Ptr + 0x1A);
                    Skeleton.crSkeletonData.m_NumBones = M_base::mem::Read<unsigned int>(Skeleton.crSkeletonData.Ptr + 0x5E);
                    Skeleton.crSkeletonData.m_BoneIdTable_Slots = M_base::mem::Read<unsigned short>(Skeleton.crSkeletonData.Ptr + 0x18);
                    if (!Skeleton.crSkeletonData.m_BoneIdTable_Slots) return;
                    Skeleton.crSkeletonData.m_BoneIdTable = M_base::mem::Read<uintptr_t>(Skeleton.crSkeletonData.Ptr + 0x10);
                    Skeleton.Arg1 = M_base::mem::Read<D3DXMATRIX>(M_base::mem::Read<uintptr_t>(Skeleton.m_pSkeleton + 0x8));
                    Skeleton.Arg2 = M_base::mem::Read<uintptr_t>(Skeleton.m_pSkeleton + 0x18);
            
                    Vector3D PelvisPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_Pelvis, Skeleton);
                    Vector3D HeadPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_Head, Skeleton);
                    Vector3D NeckPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_Neck_1, Skeleton);
                    Vector3D LeftUperarmPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_L_UpperArm, Skeleton);
                    Vector3D RightUperarmPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_R_UpperArm, Skeleton);
                    Vector3D RightFormArmPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_R_Forearm, Skeleton);
                    Vector3D LeftFormArmPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_L_Forearm, Skeleton);
                    Vector3D RightHandPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_R_Hand, Skeleton);
                    Vector3D LeftHandPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_L_Hand, Skeleton);
                    Vector3D LeftThighPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_L_Thigh, Skeleton);
                    Vector3D LeftCalfPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_L_Calf, Skeleton);
                    Vector3D RightThighPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_R_Thigh, Skeleton);
                    Vector3D RightCalfPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_R_Calf, Skeleton);
                    Vector3D LfootPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_L_Foot, Skeleton);
                    Vector3D RfootPos = C_Five.GetBonePosComplex(EntityPed.Ped, SKEL_R_Foot, Skeleton);
            
                    ImVec2 Pelvis = C_Five.WorldToScreen(PelvisPos);
                    ImVec2 Neck = C_Five.WorldToScreen(NeckPos);
                    ImVec2 LeftUperarm = C_Five.WorldToScreen(LeftUperarmPos);
                    ImVec2 RightUperarm = C_Five.WorldToScreen(RightUperarmPos);
                    ImVec2 RightFormArm = C_Five.WorldToScreen(RightFormArmPos);
                    ImVec2 LeftFormArm = C_Five.WorldToScreen(LeftFormArmPos);
                    ImVec2 RightHand = C_Five.WorldToScreen(RightHandPos);
                    ImVec2 LeftHand = C_Five.WorldToScreen(LeftHandPos);
                    ImVec2 LeftThigh = C_Five.WorldToScreen(LeftThighPos);
                    ImVec2 LeftCalf = C_Five.WorldToScreen(LeftCalfPos);
                    ImVec2 RightThigh = C_Five.WorldToScreen(RightThighPos);
                    ImVec2 RightCalf = C_Five.WorldToScreen(RightCalfPos);
                    ImVec2 Lfoot = C_Five.WorldToScreen(LfootPos);
                    ImVec2 Rfoot = C_Five.WorldToScreen(RfootPos);
                    ImVec2 ScreenHead = C_Five.WorldToScreen(HeadPos);
            
                    auto SkeletonColor = Config.ESP.Skeleton.SkeletonColor;
                    DrawSkeletonLine(ScreenHead, Neck, SkeletonColor);
                    DrawSkeletonLine(LeftUperarm, RightUperarm, SkeletonColor);
                    DrawSkeletonLine(RightUperarm, RightFormArm, SkeletonColor);
                    DrawSkeletonLine(LeftUperarm, LeftFormArm, SkeletonColor);
                    DrawSkeletonLine(RightFormArm, RightHand, SkeletonColor);
                    DrawSkeletonLine(LeftFormArm, LeftHand, SkeletonColor);
                    DrawSkeletonLine(Neck, Pelvis, SkeletonColor);
                    DrawSkeletonLine(Pelvis, LeftThigh, SkeletonColor);
                    DrawSkeletonLine(Pelvis, RightThigh, SkeletonColor);
                    DrawSkeletonLine(LeftThigh, LeftCalf, SkeletonColor);
                    DrawSkeletonLine(RightThigh, RightCalf, SkeletonColor);
                    DrawSkeletonLine(LeftCalf, Lfoot, SkeletonColor);
                    DrawSkeletonLine(RightCalf, Rfoot, SkeletonColor);
                }
            }

            if (Config.ESP.HeadESP.Enable) {
                DrawList->AddCircle(
                    ImVec2(Head.x, Head.y), // Center of the circle
                    Config.ESP.HeadESP.HeadSize,         // Fixed radius
                    Config.ESP.HeadESP.HeadColorU32,           // Color in ImU32 format
                    0,                      // Number of segments (0 = auto)
                    Config.ESP.HeadESP.HeadLineThickness       // Line thickness
                );
            }

        }

        tracerEsp();
    }


    void ESP::tracerEsp()
    {
        if (!Config.ESP.Options.Enable || !Config.ESP.Tracer.Options.Enable)
            return;

        Cheat::Tracer::run();
    }
}
