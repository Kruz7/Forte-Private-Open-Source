#include "tracer.hpp"
#include "../FivemSDK/Fivem.hpp"
#include "../FivemSDK/Offsets.hpp"
#include "../Options.hpp"
#include <Utils/Dependencies/ImGui/imgui.h>
#include <Utils/Dependencies/ImGui/framework/headers/functions.h>
#include <Utils/Dependencies/ImGui/framework/headers/widgets.h>
#include <Utils/FrameWork.hpp>
#include <thread>
#include <algorithm>
#include <Windows.h>

extern Cheat::CFiveFramework C_Five;

namespace Cheat
{
    namespace Tracer
    {
        Bullet_impacts_manager bullet_impacts_manager;

        void Bullet_impacts_manager::add_bullet_impact(Vector3D end_pos) {
            for (const auto& existing_bullet_impact : bullet_impacts) {
                if (existing_bullet_impact.end_pos.x == end_pos.x && 
                    existing_bullet_impact.end_pos.y == end_pos.y && 
                    existing_bullet_impact.end_pos.z == end_pos.z) {
                    return;
                }
            }
            bullet_impact new_bullet_impact{ end_pos, std::chrono::steady_clock::now() };
            bullet_impacts.push_back(new_bullet_impact);
        }

        void Bullet_impacts_manager::update_bullet_impact() {
            auto now = std::chrono::steady_clock::now();
            for (auto& bullet_impact : bullet_impacts) {
                auto elapsed = std::chrono::duration<float>(now - bullet_impact.start_time).count();
                if (elapsed > (Config.ESP.Tracer.Options.Duration - .4f)) {
                    float time_since_fade = elapsed - (Config.ESP.Tracer.Options.Duration - .4f);
                    bullet_impact.current_alpha = bullet_impact.initial_alpha * (Config.ESP.Tracer.Options.Duration - (time_since_fade / 0.2f));
                    if (bullet_impact.current_alpha < 0.0f) {
                        bullet_impact.current_alpha = 0.0f;
                    }
                }
            }
            bullet_impacts.erase(
                std::remove_if(bullet_impacts.begin(), bullet_impacts.end(), [&](const bullet_impact& bullet_impact) {
                    return bullet_impact.current_alpha == 0.0f;
                    }),
                bullet_impacts.end()
            );
        }

        std::vector<bullet_impact> Bullet_impacts_manager::get_bullet_impacts()
        {
            return bullet_impacts;
        }

        void bullet_impacts()
        {
            static Vector3D last_impact;

            while (true)
            {
                Sleep(100);

                if (!C_Five.GetLocalPlayerInfo().Ped)
                    continue;

                std::lock_guard<std::mutex> lock(Config.ESP.Tracer.Options.bullet_impacts_mutex);

                bullet_impacts_manager.update_bullet_impact();

                auto* ped = C_Five.GetLocalPlayerInfo().Ped;
                if (!ped)
                    continue;

                auto* weaponManager = ped->GetWeaponManager();
                if (!weaponManager)
                    continue;

                auto* weaponInfo = weaponManager->GetWeaponInfo();
                if (!weaponInfo)
                    continue;

                Vector3D end_pos = M_base::mem::Read<Vector3D>(reinterpret_cast<uintptr_t>(weaponManager) + 0x1B0);

                if (end_pos.x == last_impact.x && end_pos.y == last_impact.y && end_pos.z == last_impact.z)
                    continue;

                bullet_impacts_manager.add_bullet_impact(end_pos);

                last_impact = end_pos;
            }
        }

        void run()
        {
            if (!Config.ESP.Tracer.Options.Enable)
                return;

            auto LocalPlayerInfo = C_Five.GetLocalPlayerInfo();
            if (!LocalPlayerInfo.Ped)
                return;

            ImDrawList* DrawList = ImGui::GetBackgroundDrawList();
            std::lock_guard<std::mutex> lock(Config.ESP.Tracer.Options.bullet_impacts_mutex);
            
            auto impacts = bullet_impacts_manager.get_bullet_impacts();
            
            for (const auto& impact : impacts)
            {
                // Sağ üst kol pozisyonunu al - sabit pozisyon
                Vector3D start_pos = M_base::mem::Read<Vector3D>(reinterpret_cast<uintptr_t>(LocalPlayerInfo.Ped) + 0x90);
                
                // Skeleton bilgilerini al
                uintptr_t FragInstNMGta = M_base::mem::Read<uintptr_t>(reinterpret_cast<uintptr_t>(LocalPlayerInfo.Ped) + 0x1430);
                if (FragInstNMGta != 0)
                {
                    uintptr_t v9 = M_base::mem::Read<uintptr_t>(FragInstNMGta + 0x68);
                    if (v9 != 0)
                    {
                        cSkeleton_t Skeleton;
                        Skeleton.m_pSkeleton = M_base::mem::Read<uintptr_t>(v9 + 0x178);
                        Skeleton.crSkeletonData.Ptr = M_base::mem::Read<uintptr_t>(Skeleton.m_pSkeleton);
                        Skeleton.crSkeletonData.m_Used = M_base::mem::Read<unsigned int>(Skeleton.crSkeletonData.Ptr + 0x1A);
                        Skeleton.crSkeletonData.m_NumBones = M_base::mem::Read<unsigned int>(Skeleton.crSkeletonData.Ptr + 0x5E);
                        Skeleton.crSkeletonData.m_BoneIdTable_Slots = M_base::mem::Read<unsigned short>(Skeleton.crSkeletonData.Ptr + 0x18);
                        
                        // Sağ el pozisyonunu al - mermi çıkış noktası
                        Vector3D rightHandPos = C_Five.GetBonePosComplex(LocalPlayerInfo.Ped, SKEL_R_Hand, Skeleton);
                        if (rightHandPos.x != 0 || rightHandPos.y != 0 || rightHandPos.z != 0)
                        {
                            start_pos = rightHandPos;
                        }
                        else
                        {
                            // Sağ el bulunamazsa sağ ön kol dene
                            Vector3D rightForearmPos = C_Five.GetBonePosComplex(LocalPlayerInfo.Ped, SKEL_R_Forearm, Skeleton);
                            if (rightForearmPos.x != 0 || rightForearmPos.y != 0 || rightForearmPos.z != 0)
                            {
                                start_pos = rightForearmPos;
                            }
                            else
                            {
                                // Sağ ön kol da bulunamazsa sağ üst kol dene
                                Vector3D rightUpperArmPos = C_Five.GetBonePosComplex(LocalPlayerInfo.Ped, SKEL_R_UpperArm, Skeleton);
                                if (rightUpperArmPos.x != 0 || rightUpperArmPos.y != 0 || rightUpperArmPos.z != 0)
                                {
                                    start_pos = rightUpperArmPos;
                                }
                                else
                                {
                                    // Hiçbiri bulunamazsa gövde + sağ taraf kullan
                                    start_pos.z += 0.3f;
                                    float heading = M_base::mem::Read<float>(reinterpret_cast<uintptr_t>(LocalPlayerInfo.Ped) + 0x70);
                                    float right_offset_x = 0.3f * cos(heading + 1.5708f);
                                    float right_offset_y = 0.3f * sin(heading + 1.5708f);
                                    start_pos.x += right_offset_x;
                                    start_pos.y += right_offset_y;
                                }
                            }
                        }
                    }
                    else
                    {
                        // Skeleton bulunamazsa gövde + sağ taraf kullan
                        start_pos.z += 0.3f;
                        float heading = M_base::mem::Read<float>(reinterpret_cast<uintptr_t>(LocalPlayerInfo.Ped) + 0x70);
                        float right_offset_x = 0.3f * cos(heading + 1.5708f);
                        float right_offset_y = 0.3f * sin(heading + 1.5708f);
                        start_pos.x += right_offset_x;
                        start_pos.y += right_offset_y;
                    }
                }
                else
                {
                    // Skeleton bulunamazsa gövde + sağ taraf kullan
                    start_pos.z += 0.3f;
                    float heading = M_base::mem::Read<float>(reinterpret_cast<uintptr_t>(LocalPlayerInfo.Ped) + 0x70);
                    float right_offset_x = 0.3f * cos(heading + 1.5708f);
                    float right_offset_y = 0.3f * sin(heading + 1.5708f);
                    start_pos.x += right_offset_x;
                    start_pos.y += right_offset_y;
                }
                
                ImVec2 start_screen = C_Five.WorldToScreen(start_pos);
                ImVec2 end_screen = C_Five.WorldToScreen(impact.end_pos);

                if (start_screen.x > 0 && start_screen.y > 0 && end_screen.x > 0 && end_screen.y > 0)
                {
                    ImU32 color = Config.ESP.Tracer.Options.TracerColorU32;
                    color = (color & 0x00FFFFFF) | (static_cast<ImU32>(impact.current_alpha) << 24);
                    
                    DrawList->AddLine(start_screen, end_screen, color, Config.ESP.Tracer.Options.Thickness);
                }
            }
        }
    }
}
