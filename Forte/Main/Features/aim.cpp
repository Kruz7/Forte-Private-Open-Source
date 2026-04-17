#include "aim.hpp"
#include <Main/Options.hpp>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <Utils/Render/BoneLine.hpp>

namespace Cheat
{
    static Vector3D g_AimbotBonePos = Vector3D(0, 0, 0);
    static ImVec2 g_AimbotCenter = ImVec2(0, 0);
    static bool g_AimbotBoneLineActive = false;
}


namespace Cheat
{
    static inline ImVec2 GetWindowCenter(HWND hwnd) {
		RECT rc{};
		if (!GetClientRect(hwnd, &rc)) return ImVec2(0.f, 0.f);
		float w = float(rc.right - rc.left);
		float h = float(rc.bottom - rc.top);
		return ImVec2(w * 0.5f, h * 0.5f);
	}


    void Aim::run()
    {
        HWND hwnd = M_base::Overlay::GetOverlayWindow();
        const ImVec2 Center = GetWindowCenter(hwnd);
        auto GameBase = C_Five.GetModuleBase();

        while (!g_Options.General.ShutDown)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(Config.Aimbot.Options.AimbotThreadDelay));

            if (Config.Aimbot.Options.Enable && (GetAsyncKeyState(VK_RBUTTON) & 0x8000)) {
    
                Entity ClosestEntity;
                if (C_Five.FindClosestEntity(static_cast<float>(Config.Aimbot.Options.AimbotFOV), Config.Aimbot.Options.AimbotDistance, Config.Aimbot.Options.AimbotIgnoreInvisible, Config.Aimbot.Options.AimbotIgnoreFriends, &ClosestEntity, Center)) {
        
                    int BoneIndex = C_Five.GetClosestHitBox(ClosestEntity, Center, Config.Aimbot.Options.AimbotBoneSelection);

                    if (BoneIndex >= 0) {

                        if (!C_Five.GetAntiCheatData().IsElectronActive && Config.Aimbot.Options.AimbotIgnoreDead) {
                            if (ClosestEntity.Dead || ClosestEntity.Health <= 0 || ClosestEntity.Health == 50) {
                                continue;
                            }
                        }

                        if (Config.Aimbot.Options.AimbotIgnoreInvisible) {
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

                        Vector3D BonePos = C_Five.GetBone(ClosestEntity, BoneIndex);
                        float spread = 0.4f;
                        Vector3D offset{
                            ((rand() % 100) / 100.f - 0.5f) * spread,
                            ((rand() % 100) / 100.f - 0.5f) * spread,
                            ((rand() % 100) / 100.f - 0.5f) * spread
                        };
                        
                        C_Five.CameraMove(BonePos + offset, Config.Aimbot.Options.AimbotSmoothness, Config.Aimbot.Options.AimbotSmoothness * 3);
                        
                        if (Config.Aimbot.Options.ShowBoneLine && BoneIndex >= 0 && 
                            !(BonePos.x == 0.0f && BonePos.y == 0.0f && BonePos.z == 0.0f) &&
                            !ClosestEntity.Dead && ClosestEntity.Health > 0) {
                            g_AimbotBonePos = BonePos;
                            g_AimbotCenter = Center;
                            g_AimbotBoneLineActive = true;
                        } else {
                            g_AimbotBoneLineActive = false;
                        }
                        
                    }
                }
            } else {
                g_AimbotBoneLineActive = false;
            }
            
            if (!(GetAsyncKeyState(VK_RBUTTON) & 0x8000)) {
                g_AimbotBoneLineActive = false;
            }

        }
    }

    void Aim::DrawBoneLines()
    {
        if (g_AimbotBoneLineActive && Config.Aimbot.Options.ShowBoneLine) {
            M_base::BoneLine::DrawBoneLine(g_AimbotBonePos, g_AimbotCenter, Config.Aimbot.Options.BoneLineColorU32, Config.Aimbot.Options.BoneLineThickness, C_Five);
        }
    }
}