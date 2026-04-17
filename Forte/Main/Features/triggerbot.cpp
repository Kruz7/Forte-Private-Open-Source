#include "triggerbot.hpp"
#include <Main/Options.hpp>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <Utils/Render/BoneLine.hpp>

namespace Cheat
{
    static Vector3D g_TriggerbotBonePos = Vector3D(0, 0, 0);
    static ImVec2 g_TriggerbotCenter = ImVec2(0, 0);
    static bool g_TriggerbotBoneLineActive = false;

    static inline ImVec2 GetWindowCenter(HWND hwnd) {
        RECT rc{};
        if (!GetClientRect(hwnd, &rc)) return ImVec2(0.f, 0.f);
        float w = float(rc.right - rc.left);
        float h = float(rc.bottom - rc.top);
        return ImVec2(w * 0.5f, h * 0.5f);
    }

    bool Triggerbot::IsTargetInCrosshair(const ImVec2& screenPosition, const ImVec2& center, float tolerance) {
        return (abs(screenPosition.x - center.x) <= tolerance && 
                abs(screenPosition.y - center.y) <= tolerance);
    }

    void Triggerbot::FireWeapon() {
        // Sol tık bas
        mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
        
        // Gecikme bekle
        Sleep(Config.Triggerbot.Options.TriggerbotDelay);
        
        // Sol tık bırak
        mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
    }

    void Triggerbot::run()
    {
        HWND hwnd = M_base::Overlay::GetOverlayWindow();
        const ImVec2 Center = GetWindowCenter(hwnd);
        auto GameBase = C_Five.GetModuleBase();

        while (!g_Options.General.ShutDown)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(Config.Triggerbot.Options.TriggerbotThreadDelay));

            if (Config.Triggerbot.Options.Enable && (GetAsyncKeyState(Config.Triggerbot.Options.Key) & 0x8000)) {
                
                Entity ClosestEntity;
                if (C_Five.FindClosestEntity(static_cast<float>(Config.Triggerbot.Options.TriggerbotFOV), Config.Triggerbot.Options.TriggerbotDistance, Config.Triggerbot.Options.TriggerbotIgnoreInvisible, Config.Triggerbot.Options.TriggerbotIgnoreFriends, &ClosestEntity, Center)) {
                    
                    if (!C_Five.GetAntiCheatData().IsElectronActive && Config.Triggerbot.Options.TriggerbotIgnoreDead) {
                        if (ClosestEntity.Dead || ClosestEntity.Health <= 0 || ClosestEntity.Health == 50) {
                            continue;
                        }
                    }

                    if (Config.Triggerbot.Options.TriggerbotIgnoreInvisible) {
                        if (!ClosestEntity.Visible) {
                            continue;
                        }
                        else {
                            if (!ClosestEntity.StaticInfo.Ped->IsVisible(GameBase))
                            {
                                ClosestEntity.Visible = false;
                                continue;
                            }
                        }
                    }

                    // En yakın kemik indeksini bul
                    int BoneIndex = C_Five.GetClosestHitBox(ClosestEntity, Center, Config.Triggerbot.Options.TriggerbotBoneSelection);

                    if (BoneIndex >= 0) {
                        Vector3D BonePos = C_Five.GetBone(ClosestEntity, BoneIndex);
                        ImVec2 ScreenPos = C_Five.WorldToScreen(BonePos);
                        
                        if (C_Five.IsOnScreen(ScreenPos)) {
                            // Hedef crosshair'ın içinde mi kontrol et
                            if (IsTargetInCrosshair(ScreenPos, Center, Config.Triggerbot.Options.CrosshairTolerance)) {
                                
                                // Bone line gösterimi
                                if (Config.Triggerbot.Options.ShowBoneLine && BoneIndex >= 0 && 
                                    !(BonePos.x == 0.0f && BonePos.y == 0.0f && BonePos.z == 0.0f) &&
                                    !ClosestEntity.Dead && ClosestEntity.Health > 0) {
                                    g_TriggerbotBonePos = BonePos;
                                    g_TriggerbotCenter = Center;
                                    g_TriggerbotBoneLineActive = true;
                                } else {
                                    g_TriggerbotBoneLineActive = false;
                                }

                                // Otomatik ateş et
                                FireWeapon();
                            }
                        }
                    }
                }
            } else {
                g_TriggerbotBoneLineActive = false;
            }
        }
    }

    void Triggerbot::DrawBoneLines()
    {
        if (g_TriggerbotBoneLineActive && Config.Triggerbot.Options.ShowBoneLine) {
            M_base::BoneLine::DrawBoneLine(g_TriggerbotBonePos, g_TriggerbotCenter, Config.Triggerbot.Options.BoneLineColorU32, Config.Triggerbot.Options.BoneLineThickness, C_Five);
        }
    }
}