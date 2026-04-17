#pragma once

#include <Windows.h>
#include <string>
#include <Utils/Dependencies/ImGui/imgui.h>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <chrono>
#include <thread>

namespace Cheat
{
	class Options
	{
	public:
		struct General
		{
			bool ShutDown = false;
			int MenuKey = VK_INSERT;
			float ThreadDelay = 0;
			bool StreamProof = true;
		}General;
		struct Player {
			bool God;
			int GodKey;
			bool NoRecoil;
			float NoRecoilValue;
			bool NoReload;
			int NoReloadValue;
			bool NoSpread;
			float NoSpreadValue;
			bool RangeModify;
			float RangeModifyValue;
			bool DamageBoost;
			float DamageAmount;
			bool SpeedModify;
			float SpeedAmount;
			bool VehicleSpeed;
			float VehicleSpeedAmount;
			bool VehicleGod;
			bool Health;
			float HealthAmmount;
			int HealthKey;
			bool Armor;
			float ArmorAmmount;
			int ArmorKey;
			bool PSpeed;
			float PSpeedAmount;
			bool CamFovModify;
			float CamFovAmount;
			bool SDamageBoost;
			float SDamageBoostValue;
			bool InfiniteAmmo;
			bool bIsSpectatingEntity;
			uint64_t SpectatingEntity;
			bool godtest;
			bool Invisible;
			bool Nocollision;
			bool beastmode;
			bool noclip;
			int NoclipKey;
			float noclipspeed = 100;
			bool Absorption;
			float AbsorptionPercent = 50.0f;
			int FixVehicleKey;
		}Player;
		struct Vehicle {
			bool enablevehicleesp;
			bool drawlocalvehicle;
			bool drawenemyvehicle;
			bool vehiclemarker;
			bool vehiclehealth;
			bool vehiclesnapline;
			bool vehicledistance;
		}Vehicle;
		struct Radar {
			bool enable = false;
			bool showself = false;
			int range = 100;
			int size = 200;
			int position = 0;
			float customPosX = 20.0f;
			float customPosY = 20.0f;
			bool isDragging = false;
			bool useCustomPos = false;
			bool showPlayers = true;
			bool showVehicles = true;
			bool showNames = false;
			bool showDistance = false;
			bool showDirection = true;
			bool circleStyle = false;
			bool showWaves = true;
			bool animateWaves = true;
			float backgroundColor[4] = { 0.2f, 0.2f, 0.2f, 0.6f };
			float borderColor[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
			float playerColor[4] = { 10.f, 1.f, 1.f, 1.f };
			float enemyColor[4] = { 1.f, 0.f, 0.f, 1.f };
			float vehicleColor[4] = { 0.5f, 0.8f, 1.f, 1.f };
			float friendColor[4] = { 0.f, 1.f, 0.f, 1.f };
		}Radar;
		
		
		struct Other {
		}Other;
		struct Aimbot {
			bool enable;
			bool humanizedAim;
			float AimbotFovColor[4] = { 1.f, 1.f, 1.f, 1.f };
			int fov=70;
			float xsmooth=0;
			float ysmooth=0;
			int distance =100;
			bool drawFov;
			int bone=0;
			int key=0;
			bool cVisible;
		}Aimbot;
		struct Silent {
			bool enable;
			int fov = 70;
			int distance = 300;
			bool undetectablesilent = false;
			float SilentFovColor[4] = { 1.f, 1.f, 1.f, 1.f };
			bool drawFov;
			int bone = 0;
			int key = 0;
			int Magic_key = 0;
			bool psltEnabled = false;
			int misschance = 0;
			bool cVisible;
			bool Magic;
		}Silent;
		struct ESP
		{
			bool enable = false;
			bool showself = false;
			bool visible = false;
			int MaxDistance = 200;
			bool ShowFriends = false;
			float FriendColor[4] = { 0.f, 1.f, 0.f, 1.f };


			bool Box = false;
			float BoxColor[4] = { 1.f, 1.f, 1.f, 1.f };
			int Boxbold = 2;
			int BoxSizeIncrease = 2;

			bool CorneredBox = false;
			float CorneredBoxColor[4] = { 1.f, 1.f, 1.f, 1.f };

			struct DrawBox {
				bool Enabled = false;
				float Color[4] = { 1.f, 1.f, 1.f, 1.f };
				float Size = 1.0f;
				int SelectedType = 0;
				const char* Type[2] = { "Full Box", "Corner Box" };
				bool GradientEnabled = false;
				float GradientIntensity = 1.0f;
				bool UseCustomGradient = false;
				float BoxGradientTopColor[4] = { 1.f, 1.f, 1.f, 0.3f };
				float BoxGradientBottomColor[4] = { 0.f, 0.f, 0.f, 0.5f };
			} DrawBox;

			bool Skeleton = false;
			float SkeletonColor[4] = { 1.f, 1.f, 1.f, 1.f };

			bool Name = false;
			float NameColor[4] = { 1.f, 1.f, 1.f, 1.f };

			bool HeadCircle = false;
			float HeadCircleColor[4] = { 1.f, 0.f, 0.f, 1.f };
			float HeadCircleRadius = 15.0f;

			bool HealthBar = false;
			float HealthBarColor[4] = { 0.f, 1.f, 0.f, 1.f };
			bool HealthBarp = false;
			float HealthBarColor2[4] = { 1.f, 1.f, 1.f, 1.f };

			bool ArmorBar = false;
			bool ArmorBarp = false;
			float ArmorBarColor[4] = { 0.f, 0.450f, 1.f, 1.f };
			float ArmorBarColor2[4] = { 1.f, 1.f, 1.f, 1.f };
			int baropt = 0;

			bool WeaponName = false;
			bool Weapon_Misc = false;
			float WeaponNameColor[4] = { 1.f, 1.f, 1.f, 1.f };


			bool Arrow = false;
			float ArrowColor[4] = { 1.f, 1.f, 1.f, 1.f };

			int ArrowRadius = 10;
            
            bool OffscreenESP = false;
            float OffscreenESPColor[4] = { 1.f, 0.f, 0.f, 1.f };
            float OffscreenESPRange = 300.0f;
            bool OffscreenESPPulse = true;

			bool DistanceESP = false;
			float DistanceColor[4] = { 1.f, 1.f, 1.f, 1.f };

			bool SnapLines = false;
			float SnaplinesColor[4] = { 1.f, 1.f, 1.f, 1.f };

			float InvisibleColor[4] = { 1.f, 0.f, 0.f, 1.f };

		}ESP;
	};
}

inline Cheat::Options g_Options;


namespace Cheat
{
	class Configuration
	{
	public:
        struct ESP
        {
            struct Options
            {
                bool Enable = false;
                int ESPDistance = 0;
                bool IgnoreInvisible = false;
                bool IgnoreDead = false;
                bool IgnoreFriends = false;
                bool IgnoreNPC = false; 
                bool ShowLocalPlayer = false;
            }Options;

            struct Box
            {
                bool Enable = false;
                int BoxSize;
                int BoxType = 0;
                int BoxLineType = 0;
                float BoxLineThickness = 1.f;
                ImVec4 BoxColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 BoxColorU32 = ImGui::ColorConvertFloat4ToU32(BoxColor);
            }Box;

            struct Skeleton
            {
                bool Enable = false;
                int SkeletonType = 0;
                int SkeletonLineType = 0;
                float SkeletonLineThickness = 1.f;
                ImVec4 SkeletonColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 SkeletonColorU32 = ImGui::ColorConvertFloat4ToU32(SkeletonColor);
            }Skeleton;

            struct HeadESP
            {
                bool Enable = false;
                float HeadSize = 10.f;
                float HeadLineThickness = 1.f;
                ImVec4 HeadColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 HeadColorU32 = ImGui::ColorConvertFloat4ToU32(HeadColor);
            }HeadESP;
            
            struct NameESP
            {
                bool Enable = false;
                int NamePlacement = 0;
                ImVec4 NameColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 NameColorU32 = ImGui::ColorConvertFloat4ToU32(NameColor);
            }NameESP;
            
            struct DistanceESP
            {
                bool Enable = false;
                int DistancePlacement = 0;
                ImVec4 DistanceColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 DistanceColorU32 = ImGui::ColorConvertFloat4ToU32(DistanceColor);
            }DistanceESP;
            
            struct IDESP
            {
                bool Enable = false;
                int IDPlacement = 0;
                ImVec4 IDColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 IDColorU32 = ImGui::ColorConvertFloat4ToU32(IDColor);
            }IDESP;
            
            struct WeaponESP
            {
                bool Enable = false;
                int WeaponPlacement = 0;
                ImVec4 WeaponColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 WeaponColorU32 = ImGui::ColorConvertFloat4ToU32(WeaponColor);
            }WeaponESP;
            
            
            struct LineESP
            {
                bool Enable = false;
                int LinePlacement = 0;
                float LineThickness = 1.f;
                ImVec4 LineColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 LineColorU32 = ImGui::ColorConvertFloat4ToU32(LineColor);
            }LineESP;
            
            
            struct OffscreenESP
            {
                bool Enable = false;
                int OffscreenMovementType = 0;
                float OffscreenSize = 1.f;
                float OffscreenRange = 100.f;
                float OffscreenCenterThreashold = 50.f;
                ImVec4 OffscreenColor = ImVec4(1.f, 0.f, 0.f, 1.f);
                ImU32 OffscreenColorU32 = ImGui::ColorConvertFloat4ToU32(OffscreenColor);
            }OffscreenESP;
    
            struct HealthBarESP
            {
                bool Enable = false;
                int HealthBarPlacement = 0;
                ImVec4 HealthBarColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 HealthBarColorU32 = ImGui::ColorConvertFloat4ToU32(HealthBarColor);
    
                bool HealthBarTextEnable = false;
                int HealthBarTextPlacement = 0;
                ImVec4 HealthBarTextColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 HealthBarTextColorU32 = ImGui::ColorConvertFloat4ToU32(HealthBarTextColor);
            }HealthBarESP;
    
            struct ArmorBarESP
            {
                bool Enable = false;
                int ArmorBarPlacement = 0;
                ImVec4 ArmorBarColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 ArmorBarColorU32 = ImGui::ColorConvertFloat4ToU32(ArmorBarColor);
    
                bool ArmorBarTextEnable = false;
                int ArmorBarTextPlacement = 0;
                ImVec4 ArmorBarTextColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 ArmorBarTextColorU32 = ImGui::ColorConvertFloat4ToU32(ArmorBarTextColor);
            }ArmorBarESP;



            struct Tracer
            {
                struct Options
                {
                    bool Enable = false;
                    float Duration = 5.0f;
                    float Thickness = 2.0f;
                    ImVec4 TracerColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                    ImU32 TracerColorU32 = ImGui::ColorConvertFloat4ToU32(TracerColor);
                    std::mutex bullet_impacts_mutex;
                }Options;
            }Tracer;
        }ESP;

        struct Silent
        {
            struct Options
            {
                bool Enable = false;

                int SilentDistance = 200;
                int SilentFOV = 70;
                bool ShowFov = false;
                ImVec4 SilentFovColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 SilentFovColorU32 = ImGui::ColorConvertFloat4ToU32(SilentFovColor);
                std::vector<bool> SilentBoneSelection;
                int SilentThreadDelay = 5;
                bool SilentIgnoreDead = true;
                bool SilentIgnoreInvisible = true;
                bool SilentIgnoreFriends = true;
                bool SilentPerfect = false;
                float SilentMissChance = 0.f;
                bool SilentEnableMagic = false;
                bool SilentDynamicFov = false;
                float SilentFOVDynamic = 70.f;
                
                bool ShowBoneLine = false;
                ImVec4 BoneLineColor = ImVec4(1.f, 0.f, 0.f, 1.f);
                ImU32 BoneLineColorU32 = ImGui::ColorConvertFloat4ToU32(BoneLineColor);
                float BoneLineThickness = 2.f;
            }Options;

        }Silent;

        struct Aimbot
        {
            struct Options
            {
                bool Enable = false;

                int AimbotDistance = 200;
                int AimbotFOV = 70;
                bool ShowFov = false;
                ImVec4 AimbotFovColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 AimbotFovColorU32 = ImGui::ColorConvertFloat4ToU32(AimbotFovColor);
                std::vector<bool> AimbotBoneSelection;
                int AimbotThreadDelay = 5;
                int AimbotSmoothness = 10;
                bool AimbotIgnoreDead = true;
                bool AimbotIgnoreInvisible = true;
                bool AimbotIgnoreFriends = true;
                
                bool ShowBoneLine = false;
                ImVec4 BoneLineColor = ImVec4(1.f, 0.f, 0.f, 1.f);
                ImU32 BoneLineColorU32 = ImGui::ColorConvertFloat4ToU32(BoneLineColor);
                float BoneLineThickness = 2.f;

            }Options;
        }Aimbot;

        struct Triggerbot
        {
            struct Options
            {
                bool Enable = false;
                int Key = 0;
                
                int TriggerbotDistance = 200;
                int TriggerbotFOV = 70;
                bool ShowFov = false;
                ImVec4 TriggerbotFovColor = ImVec4(1.f, 0.f, 0.f, 1.f);
                ImU32 TriggerbotFovColorU32 = ImGui::ColorConvertFloat4ToU32(TriggerbotFovColor);
                std::vector<bool> TriggerbotBoneSelection;
                int TriggerbotThreadDelay = 5;
                int TriggerbotDelay = 50;
                float CrosshairTolerance = 15.0f;
                
                bool TriggerbotIgnoreDead = true;
                bool TriggerbotIgnoreInvisible = true;
                bool TriggerbotIgnoreFriends = true;
                bool TriggerbotIgnoreNPC = true;
                bool OnlyVisible = true;
                
                bool ShowBoneLine = false;
                ImVec4 BoneLineColor = ImVec4(1.f, 0.f, 0.f, 1.f);
                ImU32 BoneLineColorU32 = ImGui::ColorConvertFloat4ToU32(BoneLineColor);
                float BoneLineThickness = 2.f;

            }Options;
        }Triggerbot;

        struct VehicleESP
        {
            struct Options
            {
                bool Enable = false;

                int ESPDistance = 0;
                bool VehicleMarker = false;
                ImVec4 VehicleMarkerColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 VehicleMarkerColorU32 = ImGui::ColorConvertFloat4ToU32(VehicleMarkerColor);
                
                bool VehicleHealth = false;
                ImVec4 VehicleHealthColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 VehicleHealthColorU32 = ImGui::ColorConvertFloat4ToU32(VehicleHealthColor);

                bool VehicleSnapline = false;
                int VehicleSnaplinePlacement = 0;
                ImVec4 VehicleSnaplineColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 VehicleSnaplineColorU32 = ImGui::ColorConvertFloat4ToU32(VehicleSnaplineColor);

                bool VehicleDistance = false;
                ImVec4 VehicleDistanceColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 VehicleDistanceColorU32 = ImGui::ColorConvertFloat4ToU32(VehicleDistanceColor);

                bool VehicleName = false;
                ImVec4 VehicleNameColor = ImVec4(1.f, 1.f, 1.f, 1.f);
                ImU32 VehicleNameColorU32 = ImGui::ColorConvertFloat4ToU32(VehicleNameColor);

                bool VehicleLock = false;
                
            }Options;
        }VehicleESP;

        struct PlayerMisc
        {
            struct Options
            {
                bool Enable = false;
                bool SemiGodmode = false;
                bool Godmode = false;
                bool Health = false;
                float HealthAmount = 100.f;
                bool Armor = false;
                float ArmorAmount = 100.f;
                bool CamFov = false;
                float CamFovAmount = 60.f;
                bool Absorption = false;
                float AbsorptionAmount = 50.f;
                bool NoCollision = false;
            }Options;
        }PlayerMisc;    

        struct VehicleMisc
        {
            struct Options
            {
                bool Enable = false;
                bool VehicleSpeed = false;
                float VehicleSpeedAmount = 1.f;
                bool VehicleFix = false;
                bool VehicleGodmode = false;
                bool EngineFix = false;
                bool PetrolTankFix = false;
                bool OilTankFix = false;
                bool WaterTankFix = false;
                bool NeverExplode = false;
                bool VehicleColor = false;
                bool PrimaryColor = false;
                int PrimaryR = 255;
                int PrimaryG = 0;
                int PrimaryB = 0;
                bool SecondaryColor = false;
                int SecondaryR = 0;
                int SecondaryG = 255;
                int SecondaryB = 0;
            }Options;
        }VehicleMisc;

        struct VehicleList
        {
            struct Options
            {
                bool Enable = true;
                int ListDistance = 1000;
                char SearchText[256] = "";
            }Options;
        }VehicleList;

        struct PlayerList
        {
            struct Options
            {
                int ListDistance = 1000;
                char SearchText[256] = "";
            }Options;
        }PlayerList;

        struct WeaponMisc
        {
            struct Options
            {
                bool Enable = false;
                bool NoRecoil = false;
                float NoRecoilAmount = 100.f;
                bool NoReload = false;
                bool NoSpread = false;
                float NoSpreadAmount = 100.f;
                bool RangeModify = false;
                float RangeModifyAmount = 100.f;
                bool DamageBoost = false;
                float DamageBoostAmount = 100.f;
                bool SafeDamageBoost = false;
                float SafeDamageBoostAmount = 100.f;
                bool InfiniteAmmo = false;
                
            }Options;
        }WeaponMisc;

        struct Radar
        {
            bool enable = false;
            int range = 100;
            int size = 200;
            int position = 0;
            float customPosX = 20.0f;
            float customPosY = 20.0f;
            bool useCustomPos = false;
            bool isDragging = false;
            bool showPlayers = true;
            bool showVehicles = true;
            bool showNames = false;
            bool showDistance = false;
            bool showDirection = true;
            bool circleStyle = false;
            bool showWaves = true;
            bool animateWaves = true;
            float backgroundColor[4] = { 0.2f, 0.2f, 0.2f, 0.6f };
            float borderColor[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
            float playerColor[4] = { 1.f, 1.f, 1.f, 1.f };
            float enemyColor[4] = { 1.f, 0.f, 0.f, 1.f };
            float vehicleColor[4] = { 0.5f, 0.8f, 1.f, 1.f };
            float friendColor[4] = { 0.f, 1.f, 0.f, 1.f };
        }Radar;
	};
}

inline Cheat::Configuration Config;

namespace Cheat
{
    void SetConfiguration();
    
    inline void StartConfiguration()
    {
        if (cfg) {
            cfg->init_config();
        }
        
        while (!cfg)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        while (!g_Options.General.ShutDown)
        {
            SetConfiguration();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}