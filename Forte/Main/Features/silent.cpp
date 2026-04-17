#include "silent.hpp"
#include <Main/Options.hpp>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <Utils/Render/BoneLine.hpp>

namespace Cheat
{
    static Vector3D g_SilentBonePos = Vector3D(0, 0, 0);
    static ImVec2 g_SilentCenter = ImVec2(0, 0);
    static bool g_SilentBoneLineActive = false;
	void RestoreSilent()
	{
		static const std::vector<uint8_t> ReWriteTable =
		{
			0xF3, 0x41, 0x0F, 0x10, 0x19,
			0xF3, 0x41, 0x0F, 0x10, 0x41, 0x04,
			0xF3, 0x41, 0x0F, 0x10, 0x51, 0x08
		};

		static const std::vector<uint8_t> AngleReWriteTable =
		{
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00
		};

		M_base::mem::WriteProcessMemoryImpl(C_Five.GetHandleBullet(), (void*)ReWriteTable.data(), ReWriteTable.size());
		M_base::mem::WriteProcessMemoryImpl(C_Five.GetModuleBase() + 0x34E, (void*)AngleReWriteTable.data(), AngleReWriteTable.size());

	}

    void ApplySilent(const Vector3D& EndBulletPos)
    {
        static uint64_t HandleBulletAddress = C_Five.GetHandleBullet();
        static uint64_t AllocPtr = C_Five.GetModuleBase() + 0x34E;
    
        static auto CalculateRelativeOffset = [](uint64_t CurrentAddress, uint64_t TargetAddress, int Offset = 5)
        {
            return static_cast<uint32_t>(static_cast<intptr_t>(TargetAddress - (CurrentAddress + Offset)));
        };
    
        auto Clamp = [](float v, float minv, float maxv) { return v < minv ? minv : (v > maxv ? maxv : v); };
    
        float x = Clamp(EndBulletPos.x, -10000.f, 10000.f);
        float y = Clamp(EndBulletPos.y, -10000.f, 10000.f);
        float z = Clamp(EndBulletPos.z, -10000.f, 10000.f);
    
        union { float f; uint32_t i; } EndPosX{ x }, EndPosY{ y }, EndPosZ{ z };
    
        std::vector<uint8_t> ReWriteTable = { 0xE9, 0x00, 0x00, 0x00, 0x00 };
        uint32_t JmpOffset = CalculateRelativeOffset(HandleBulletAddress, AllocPtr);
        std::memcpy(&ReWriteTable[1], &JmpOffset, sizeof(JmpOffset));
        M_base::mem::WriteProcessMemoryImpl(HandleBulletAddress, ReWriteTable.data(), ReWriteTable.size());
    
        uint32_t jmpOffset = CalculateRelativeOffset(AllocPtr, HandleBulletAddress, 28);
        std::vector<uint8_t> SilentTable =
        {
            0x41, 0xC7, 0x01, static_cast<uint8_t>(EndPosX.i), static_cast<uint8_t>(EndPosX.i >> 8),
            static_cast<uint8_t>(EndPosX.i >> 16), static_cast<uint8_t>(EndPosX.i >> 24),
            0x41, 0xC7, 0x41, 0x04, static_cast<uint8_t>(EndPosY.i), static_cast<uint8_t>(EndPosY.i >> 8),
            static_cast<uint8_t>(EndPosY.i >> 16), static_cast<uint8_t>(EndPosY.i >> 24),
            0x41, 0xC7, 0x41, 0x08, static_cast<uint8_t>(EndPosZ.i), static_cast<uint8_t>(EndPosZ.i >> 8),
            static_cast<uint8_t>(EndPosZ.i >> 16), static_cast<uint8_t>(EndPosZ.i >> 24),
            0xF3, 0x41, 0x0F, 0x10, 0x19, 0xE9, 0x00, 0x00, 0x00, 0x00
        };
        std::memcpy(&SilentTable[29], &jmpOffset, sizeof(jmpOffset));
        M_base::mem::WriteProcessMemoryImpl(AllocPtr, SilentTable.data(), SilentTable.size());
    }
    

    void ApplyMagic(const Entity& ClosestEntity, const int BoneIndex) 
    {
        auto ped = C_Five.GetLocalPlayerInfo().Ped;
        if (!ped) return;

        auto weaponManager = (uintptr_t)ped->GetWeaponManager();
        if (!weaponManager) return;

        auto weaponObg = M_base::mem::Read<uintptr_t>(weaponManager + 0x78);
        if (!weaponObg) return;

        auto CWeapon = M_base::mem::Read<uintptr_t>(weaponObg + 0x320);
        if (!CWeapon) return;

        Vector3D heading = M_base::mem::Read<Vector3D>(ClosestEntity.StaticInfo.Ped + 0x70);
        float distanceAhead = 5.f;
        Vector3D forwardVector = { 0.0f, 0.0f, distanceAhead };

        Vector3D spawnPosition = C_Five.GetBone(ClosestEntity, BoneIndex) + forwardVector;
        M_base::mem::WriteMemory<Vector3D>(CWeapon + 0x20, spawnPosition);
    }

	static inline ImVec2 GetWindowCenter(HWND hwnd) {
		RECT rc{};
		if (!GetClientRect(hwnd, &rc)) return ImVec2(0.f, 0.f);
		float w = float(rc.right - rc.left);
		float h = float(rc.bottom - rc.top);
		return ImVec2(w * 0.5f, h * 0.5f);
	}

    void Silent::run()
    {
        bool SilentApplied = false;
        HWND hwnd = M_base::Overlay::GetOverlayWindow();
        const ImVec2 Center = GetWindowCenter(hwnd);
        auto GameBase = C_Five.GetModuleBase();

    
        while (!g_Options.General.ShutDown)
        {
            std::this_thread::sleep_for(std::chrono::nanoseconds(Config.Silent.Options.SilentThreadDelay));
    
            if (Config.Silent.Options.Enable && (GetAsyncKeyState(VK_RBUTTON) & 0x8000))
            {
                Entity ClosestEntity;

                if (C_Five.FindClosestEntity(static_cast<float>(Config.Silent.Options.SilentFOV), Config.Silent.Options.SilentDistance, Config.Silent.Options.SilentIgnoreInvisible, Config.Silent.Options.SilentIgnoreFriends, &ClosestEntity, Center))
                {

                    if (Config.Silent.Options.SilentMissChance > rand() % 100)
                    {
                        RestoreSilent();
                        SilentApplied = false;
                        continue;
                    }

                    int BoneIndex = C_Five.GetClosestHitBox(ClosestEntity, Center, Config.Silent.Options.SilentBoneSelection);
                    
                    if (BoneIndex >= 0)
                    {
                        if (Config.Silent.Options.SilentIgnoreInvisible) {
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

                        if (Config.Silent.Options.SilentDynamicFov) {
                            auto localorigin = C_Five.GetLocalPlayerInfo().WorldPos;
                            Vector3D targetOrigin = ClosestEntity.Cordinates;
                        
                            float dx = localorigin.x - targetOrigin.x;
                            float dy = localorigin.y - targetOrigin.y;
                            float dz = localorigin.z - targetOrigin.z;
                            
                            float distance = std::sqrt(dx * dx + dy * dy + dz * dz);
                            
                            if (distance > 0)
                            {
                                float effectiveFov = std::clamp(500.0f / distance, 2.0f, 300.0f);
                                Config.Silent.Options.SilentFOV = static_cast<int>(effectiveFov);
                            }
                        }

                        if (!C_Five.GetAntiCheatData().IsElectronActive && Config.Silent.Options.SilentIgnoreDead) {
                            if (ClosestEntity.Dead || ClosestEntity.Health <= 0 || ClosestEntity.Health == 50) {
                                continue;
                            }
                        }

                        if (Config.Silent.Options.SilentEnableMagic)
                        {
                            ApplyMagic(ClosestEntity, BoneIndex);
                        }

                        Vector3D BonePos = C_Five.GetBone(ClosestEntity, BoneIndex);
                        float spread = 0.05f;
                        Vector3D offset{
                            ((rand() % 100) / 100.f - 0.5f) * spread,
                            ((rand() % 100) / 100.f - 0.5f) * spread,
                            ((rand() % 100) / 100.f - 0.5f) * spread
                        };

                        ApplySilent(BonePos + offset);
                        SilentApplied = true;
                        
                        if (Config.Silent.Options.ShowBoneLine && BoneIndex >= 0 && 
                            !(BonePos.x == 0.0f && BonePos.y == 0.0f && BonePos.z == 0.0f) &&
                            !ClosestEntity.Dead && ClosestEntity.Health > 0) {
                            g_SilentBonePos = BonePos;
                            g_SilentCenter = Center;
                            g_SilentBoneLineActive = true;
                        } else {
                            g_SilentBoneLineActive = false;
                        }
                    }
                    else if (SilentApplied)
                    {
                        RestoreSilent();
                        SilentApplied = false;
                        g_SilentBoneLineActive = false;
                    }
                }
                else if (SilentApplied)
                {
                    RestoreSilent();
                    SilentApplied = false;
                    g_SilentBoneLineActive = false;
                }
            }
            else if (SilentApplied)
            {
                RestoreSilent();
                SilentApplied = false;
                g_SilentBoneLineActive = false;
            }
        }
    }

    void Silent::DrawBoneLines()
    {
        if (g_SilentBoneLineActive && Config.Silent.Options.ShowBoneLine) {
            M_base::BoneLine::DrawBoneLine(g_SilentBonePos, g_SilentCenter, Config.Silent.Options.BoneLineColorU32, Config.Silent.Options.BoneLineThickness, C_Five);
        }
    }
}