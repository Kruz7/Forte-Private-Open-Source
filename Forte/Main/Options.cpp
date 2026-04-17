#include "Options.hpp"
#include <Utils/Dependencies/ImGui/framework/headers/config.h>
#include <Utils/Dependencies/ImGui/framework/headers/widgets.h>
#include <chrono>
#include <thread>
#include <iostream>

namespace Cheat
{
    void SetConfiguration()
    {
        Config.ESP.Options.Enable = cfg->get<checkbox_t>("Enable ESP").callback;
        if (Config.ESP.Options.Enable) 
        {
            Config.ESP.Options.ESPDistance = cfg->get<slider_int_t>("ESP Distance").callback;
            Config.ESP.Options.IgnoreInvisible = cfg->get<checkbox_t>("ESP Ignore Invisible").callback;
            Config.ESP.Options.IgnoreDead = cfg->get<checkbox_t>("ESP Ignore Dead").callback;
            Config.ESP.Options.IgnoreFriends = cfg->get<checkbox_t>("ESP Ignore Friends").callback;
            Config.ESP.Options.IgnoreNPC = cfg->get<checkbox_t>("ESP Ignore NPC").callback;
            Config.ESP.Options.ShowLocalPlayer = cfg->get<checkbox_t>("ESP Show Local Player").callback;
            
            Config.ESP.Skeleton.Enable = cfg->get<color_checkbox_t>("Enable Skeleton ESP").callback;
            if (Config.ESP.Skeleton.Enable) 
            {
                Config.ESP.Skeleton.SkeletonType = cfg->get<dropdown_t>("Skeleton Type").callback;
                Config.ESP.Skeleton.SkeletonLineType = cfg->get<dropdown_t>("Skeleton Line Type").callback;
                Config.ESP.Skeleton.SkeletonLineThickness = cfg->get<slider_float_t>("Skeleton Line Thickness").callback;
                auto SkeletonColorCFG = cfg->get<color_checkbox_t>("Enable Skeleton ESP");
                Config.ESP.Skeleton.SkeletonColor = ImVec4(SkeletonColorCFG.color[0], SkeletonColorCFG.color[1], SkeletonColorCFG.color[2], 1.f);
                Config.ESP.Skeleton.SkeletonColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.Skeleton.SkeletonColor);
            }

            Config.ESP.Box.Enable = cfg->get<color_checkbox_t>("Enable Box ESP").callback;
            if (Config.ESP.Box.Enable) 
            {
                Config.ESP.Box.BoxType = cfg->get<dropdown_t>("Box Type").callback;
                Config.ESP.Box.BoxSize = cfg->get<slider_int_t>("Box Size").callback;
                auto BoxColorCFG = cfg->get<color_checkbox_t>("Enable Box ESP");
                Config.ESP.Box.BoxColor = ImVec4(BoxColorCFG.color[0], BoxColorCFG.color[1], BoxColorCFG.color[2], 1.f);
                Config.ESP.Box.BoxColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.Box.BoxColor);
                Config.ESP.Box.BoxLineType = cfg->get<dropdown_t>("Box Line Type").callback;
                Config.ESP.Box.BoxLineThickness = cfg->get<slider_float_t>("Box Line Thickness").callback;
            }
        
            Config.ESP.HeadESP.Enable = cfg->get<color_checkbox_t>("Enable Head ESP").callback;
            if (Config.ESP.HeadESP.Enable) 
            {
                Config.ESP.HeadESP.HeadSize = cfg->get<slider_float_t>("Head Size").callback;
                Config.ESP.HeadESP.HeadLineThickness = cfg->get<slider_float_t>("Head Line Thickness").callback;
                Config.ESP.HeadESP.HeadColor = ImVec4(cfg->get<color_checkbox_t>("Enable Head ESP").color[0], cfg->get<color_checkbox_t>("Enable Head ESP").color[1], cfg->get<color_checkbox_t>("Enable Head ESP").color[2], 1.f);
                Config.ESP.HeadESP.HeadColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.HeadESP.HeadColor);    
            }

            Config.ESP.NameESP.Enable = cfg->get<color_checkbox_t>("Enable Name ESP").callback;
            if (Config.ESP.NameESP.Enable) 
            {
                Config.ESP.NameESP.NamePlacement = cfg->get<dropdown_t>("Name Placement").callback;
                auto NameColorCFG = cfg->get<color_checkbox_t>("Enable Name ESP");
                Config.ESP.NameESP.NameColor = ImVec4(NameColorCFG.color[0], NameColorCFG.color[1], NameColorCFG.color[2], 1.f);
                Config.ESP.NameESP.NameColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.NameESP.NameColor);
            }
            
            Config.ESP.DistanceESP.Enable = cfg->get<color_checkbox_t>("Enable Distance ESP").callback;
            if (Config.ESP.DistanceESP.Enable) 
            {
                Config.ESP.DistanceESP.DistancePlacement = cfg->get<dropdown_t>("Distance Placement").callback;
                auto DistanceColorCFG = cfg->get<color_checkbox_t>("Enable Distance ESP");
                Config.ESP.DistanceESP.DistanceColor = ImVec4(DistanceColorCFG.color[0], DistanceColorCFG.color[1], DistanceColorCFG.color[2], 1.f);
                Config.ESP.DistanceESP.DistanceColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.DistanceESP.DistanceColor);
            }
            
            Config.ESP.IDESP.Enable = cfg->get<color_checkbox_t>("Enable ID ESP").callback;
            if (Config.ESP.IDESP.Enable) 
            {
                Config.ESP.IDESP.IDPlacement = cfg->get<dropdown_t>("ID Placement").callback;
                auto IDColorCFG = cfg->get<color_checkbox_t>("Enable ID ESP");
                Config.ESP.IDESP.IDColor = ImVec4(IDColorCFG.color[0], IDColorCFG.color[1], IDColorCFG.color[2], 1.f);
                Config.ESP.IDESP.IDColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.IDESP.IDColor);
            }
            
            Config.ESP.WeaponESP.Enable = cfg->get<color_checkbox_t>("Enable Weapon ESP").callback;
            if (Config.ESP.WeaponESP.Enable) 
            {
                Config.ESP.WeaponESP.WeaponPlacement = cfg->get<dropdown_t>("Weapon Placement").callback;
                auto WeaponColorCFG = cfg->get<color_checkbox_t>("Enable Weapon ESP");
                Config.ESP.WeaponESP.WeaponColor = ImVec4(WeaponColorCFG.color[0], WeaponColorCFG.color[1], WeaponColorCFG.color[2], 1.f);
                Config.ESP.WeaponESP.WeaponColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.WeaponESP.WeaponColor);
            }
            
            Config.ESP.LineESP.Enable = cfg->get<color_checkbox_t>("Enable Line ESP").callback;
            if (Config.ESP.LineESP.Enable) 
            {
                Config.ESP.LineESP.LinePlacement = cfg->get<dropdown_t>("Line Placement").callback;
                Config.ESP.LineESP.LineThickness = cfg->get<slider_float_t>("Line Thickness").callback;
                auto LineColorCFG = cfg->get<color_checkbox_t>("Enable Line ESP");
                Config.ESP.LineESP.LineColor = ImVec4(LineColorCFG.color[0], LineColorCFG.color[1], LineColorCFG.color[2], 1.f);
                Config.ESP.LineESP.LineColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.LineESP.LineColor);
            }
            
            Config.ESP.OffscreenESP.Enable = cfg->get<color_checkbox_t>("Enable Offscreen ESP").callback;
            if (Config.ESP.OffscreenESP.Enable) 
            {
                Config.ESP.OffscreenESP.OffscreenMovementType = cfg->get<dropdown_t>("Offscreen Movement Type").callback;
                Config.ESP.OffscreenESP.OffscreenSize = cfg->get<slider_float_t>("Offscreen Size").callback;
                Config.ESP.OffscreenESP.OffscreenRange = cfg->get<slider_float_t>("Offscreen Range").callback;
                Config.ESP.OffscreenESP.OffscreenCenterThreashold = cfg->get<slider_float_t>("Offscreen Center Threashold").callback;
                auto OffscreenColorCFG = cfg->get<color_checkbox_t>("Enable Offscreen ESP");
                Config.ESP.OffscreenESP.OffscreenColor = ImVec4(OffscreenColorCFG.color[0], OffscreenColorCFG.color[1], OffscreenColorCFG.color[2], 1.f);
                Config.ESP.OffscreenESP.OffscreenColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.OffscreenESP.OffscreenColor);
            }
    
            Config.ESP.HealthBarESP.Enable = cfg->get<color_checkbox_t>("Enable Health Bar ESP").callback;
            if (Config.ESP.HealthBarESP.Enable) 
            {
                Config.ESP.HealthBarESP.HealthBarPlacement = cfg->get<dropdown_t>("Health Bar Placement").callback;
                auto HealthBarColorCFG = cfg->get<color_checkbox_t>("Enable Health Bar ESP");
                Config.ESP.HealthBarESP.HealthBarColor = ImVec4(HealthBarColorCFG.color[0], HealthBarColorCFG.color[1], HealthBarColorCFG.color[2], 1.f);
                Config.ESP.HealthBarESP.HealthBarColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.HealthBarESP.HealthBarColor);
    
                Config.ESP.HealthBarESP.HealthBarTextEnable = cfg->get<color_checkbox_t>("Enable Health Text").callback;
                if (Config.ESP.HealthBarESP.HealthBarTextEnable) 
                {
                    Config.ESP.HealthBarESP.HealthBarTextPlacement = cfg->get<dropdown_t>("Health Text Placement").callback;
                    auto HealthBarTextColorCFG = cfg->get<color_checkbox_t>("Enable Health Text");
                    Config.ESP.HealthBarESP.HealthBarTextColor = ImVec4(HealthBarTextColorCFG.color[0], HealthBarTextColorCFG.color[1], HealthBarTextColorCFG.color[2], 1.f);
                    Config.ESP.HealthBarESP.HealthBarTextColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.HealthBarESP.HealthBarTextColor);
                }
            }
    
            Config.ESP.ArmorBarESP.Enable = cfg->get<color_checkbox_t>("Enable Armor Bar ESP").callback;
            if (Config.ESP.ArmorBarESP.Enable) 
            {
                Config.ESP.ArmorBarESP.ArmorBarPlacement = cfg->get<dropdown_t>("Armor Bar Placement").callback;
                auto ArmorBarColorCFG = cfg->get<color_checkbox_t>("Enable Armor Bar ESP");
                Config.ESP.ArmorBarESP.ArmorBarColor = ImVec4(ArmorBarColorCFG.color[0], ArmorBarColorCFG.color[1], ArmorBarColorCFG.color[2], 1.f);
                Config.ESP.ArmorBarESP.ArmorBarColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.ArmorBarESP.ArmorBarColor);
            }
    
            Config.ESP.ArmorBarESP.ArmorBarTextEnable = cfg->get<color_checkbox_t>("Enable Armor Text").callback;
            if (Config.ESP.ArmorBarESP.ArmorBarTextEnable) 
            {
                Config.ESP.ArmorBarESP.ArmorBarTextPlacement = cfg->get<dropdown_t>("Armor Text Placement").callback;
                auto ArmorBarTextColorCFG = cfg->get<color_checkbox_t>("Enable Armor Text");
                Config.ESP.ArmorBarESP.ArmorBarTextColor = ImVec4(ArmorBarTextColorCFG.color[0], ArmorBarTextColorCFG.color[1], ArmorBarTextColorCFG.color[2], 1.f);
                Config.ESP.ArmorBarESP.ArmorBarTextColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.ArmorBarESP.ArmorBarTextColor);
            }



            Config.ESP.Tracer.Options.Enable = cfg->get<color_checkbox_t>("Enable Tracer ESP").callback;
            if (Config.ESP.Tracer.Options.Enable) 
            {
                Config.ESP.Tracer.Options.Duration = cfg->get<slider_float_t>("Tracer Duration").callback;
                Config.ESP.Tracer.Options.Thickness = cfg->get<slider_float_t>("Tracer Thickness").callback;
                auto TracerColorCFG = cfg->get<color_checkbox_t>("Enable Tracer ESP");
                Config.ESP.Tracer.Options.TracerColor = ImVec4(TracerColorCFG.color[0], TracerColorCFG.color[1], TracerColorCFG.color[2], 1.f);
                Config.ESP.Tracer.Options.TracerColorU32 = ImGui::ColorConvertFloat4ToU32(Config.ESP.Tracer.Options.TracerColor);
            }
        }

        Config.Silent.Options.Enable = cfg->get<checkbox_t>("Enable Silent").callback;
        if (Config.Silent.Options.Enable) 
        {
            Config.Silent.Options.SilentDistance = cfg->get<slider_int_t>("Silent Distance").callback;
            Config.Silent.Options.SilentFOV = cfg->get<slider_int_t>("Silent FOV").callback;
            Config.Silent.Options.ShowFov = cfg->get<color_checkbox_t>("Show Silent FOV").callback;
            auto SilentFovColorCFG = cfg->get<color_checkbox_t>("Show Silent FOV");
            Config.Silent.Options.SilentFovColor = ImVec4(SilentFovColorCFG.color[0], SilentFovColorCFG.color[1], SilentFovColorCFG.color[2], 1.f);
            Config.Silent.Options.SilentFovColorU32 = ImGui::ColorConvertFloat4ToU32(Config.Silent.Options.SilentFovColor);
            Config.Silent.Options.SilentBoneSelection = cfg->get<multi_dropdown_t>("Silent Bone selection").callback;
            Config.Silent.Options.SilentThreadDelay = cfg->get<slider_int_t>("Silent Thread Delay").callback;
            Config.Silent.Options.SilentIgnoreDead = cfg->get<checkbox_t>("Silent Ignore Dead").callback;
            Config.Silent.Options.SilentIgnoreInvisible = cfg->get<checkbox_t>("Silent Ignore Invisible").callback;
            Config.Silent.Options.SilentIgnoreFriends = cfg->get<checkbox_t>("Silent Ignore Friends").callback;
            Config.Silent.Options.SilentPerfect = cfg->get<checkbox_t>("Enable Magic").callback;
            Config.Silent.Options.SilentMissChance = cfg->get<slider_float_t>("Miss Chance").callback;
            Config.Silent.Options.SilentEnableMagic = cfg->get<checkbox_t>("Enable Magic").callback;
            static bool last_magic_state = false;
            if (Config.Silent.Options.SilentEnableMagic && !last_magic_state) {
                notify->add_notify("Enable Magic", notify_type::error);
            }
            last_magic_state = Config.Silent.Options.SilentEnableMagic;
            Config.Silent.Options.SilentDynamicFov = cfg->get<checkbox_t>("Silent Dynamic FOV").callback;
            Config.Silent.Options.SilentFOVDynamic = cfg->get<slider_int_t>("Silent FOV").callback;
            
            Config.Silent.Options.ShowBoneLine = cfg->get<color_checkbox_t>("Show Silent Bone Line").callback;
            auto SilentBoneLineColorCFG = cfg->get<color_checkbox_t>("Show Silent Bone Line");
            Config.Silent.Options.BoneLineColor = ImVec4(SilentBoneLineColorCFG.color[0], SilentBoneLineColorCFG.color[1], SilentBoneLineColorCFG.color[2], 1.f);
            Config.Silent.Options.BoneLineColorU32 = ImGui::ColorConvertFloat4ToU32(Config.Silent.Options.BoneLineColor);
            Config.Silent.Options.BoneLineThickness = cfg->get<slider_float_t>("Silent Bone Line Thickness").callback;
        }

        Config.Aimbot.Options.Enable = cfg->get<checkbox_t>("Enable Aimbot").callback;
        if (Config.Aimbot.Options.Enable) 
        {
            Config.Aimbot.Options.AimbotDistance = cfg->get<slider_int_t>("Aimbot Distance").callback;
            Config.Aimbot.Options.AimbotFOV = cfg->get<slider_int_t>("Aimbot FOV").callback;
            Config.Aimbot.Options.ShowFov = cfg->get<color_checkbox_t>("Show Aimbot FOV").callback;
            auto AimbotFovColorCFG = cfg->get<color_checkbox_t>("Show Aimbot FOV");
            Config.Aimbot.Options.AimbotFovColor = ImVec4(AimbotFovColorCFG.color[0], AimbotFovColorCFG.color[1], AimbotFovColorCFG.color[2], 1.f);
            Config.Aimbot.Options.AimbotFovColorU32 = ImGui::ColorConvertFloat4ToU32(Config.Aimbot.Options.AimbotFovColor);
            Config.Aimbot.Options.AimbotBoneSelection = cfg->get<multi_dropdown_t>("Aimbot Bone selection").callback;
            Config.Aimbot.Options.AimbotThreadDelay = cfg->get<slider_int_t>("Aimbot Thread Delay").callback;
            Config.Aimbot.Options.AimbotSmoothness = cfg->get<slider_int_t>("Aimbot Smoothness").callback;
            Config.Aimbot.Options.AimbotIgnoreDead = cfg->get<checkbox_t>("Aimbot Ignore Dead").callback;
            Config.Aimbot.Options.AimbotIgnoreInvisible = cfg->get<checkbox_t>("Aimbot Ignore Invisible").callback;
            Config.Aimbot.Options.AimbotIgnoreFriends = cfg->get<checkbox_t>("Aimbot Ignore Friends").callback;
            
        Config.Aimbot.Options.ShowBoneLine = cfg->get<color_checkbox_t>("Show Aimbot Bone Line").callback;
        auto AimbotBoneLineColorCFG = cfg->get<color_checkbox_t>("Show Aimbot Bone Line");
        Config.Aimbot.Options.BoneLineColor = ImVec4(AimbotBoneLineColorCFG.color[0], AimbotBoneLineColorCFG.color[1], AimbotBoneLineColorCFG.color[2], 1.f);
        Config.Aimbot.Options.BoneLineColorU32 = ImGui::ColorConvertFloat4ToU32(Config.Aimbot.Options.BoneLineColor);
        Config.Aimbot.Options.BoneLineThickness = cfg->get<slider_float_t>("Aimbot Bone Line Thickness").callback;
    }

    Config.Triggerbot.Options.Enable = cfg->get<checkbox_t>("Enable Triggerbot").callback;
    if (Config.Triggerbot.Options.Enable) 
    {
        Config.Triggerbot.Options.Key = cfg->get<checkbox_t>("Triggerbot Key").state.key;
        Config.Triggerbot.Options.TriggerbotDistance = cfg->get<slider_int_t>("Triggerbot Distance").callback;
        Config.Triggerbot.Options.TriggerbotFOV = cfg->get<slider_int_t>("Triggerbot FOV").callback;
        Config.Triggerbot.Options.ShowFov = cfg->get<color_checkbox_t>("Show Triggerbot FOV").callback;
        auto TriggerbotFovColorCFG = cfg->get<color_checkbox_t>("Show Triggerbot FOV");
        Config.Triggerbot.Options.TriggerbotFovColor = ImVec4(TriggerbotFovColorCFG.color[0], TriggerbotFovColorCFG.color[1], TriggerbotFovColorCFG.color[2], 1.f);
        Config.Triggerbot.Options.TriggerbotFovColorU32 = ImGui::ColorConvertFloat4ToU32(Config.Triggerbot.Options.TriggerbotFovColor);
        Config.Triggerbot.Options.TriggerbotBoneSelection = cfg->get<multi_dropdown_t>("Triggerbot Bone selection").callback;
        Config.Triggerbot.Options.TriggerbotThreadDelay = cfg->get<slider_int_t>("Triggerbot Thread Delay").callback;
        Config.Triggerbot.Options.TriggerbotDelay = cfg->get<slider_int_t>("Triggerbot Delay").callback;
        Config.Triggerbot.Options.CrosshairTolerance = cfg->get<slider_float_t>("Crosshair Tolerance").callback;
        Config.Triggerbot.Options.TriggerbotIgnoreDead = cfg->get<checkbox_t>("Triggerbot Ignore Dead").callback;
        Config.Triggerbot.Options.TriggerbotIgnoreInvisible = cfg->get<checkbox_t>("Triggerbot Ignore Invisible").callback;
        Config.Triggerbot.Options.TriggerbotIgnoreFriends = cfg->get<checkbox_t>("Triggerbot Ignore Friends").callback;
        Config.Triggerbot.Options.TriggerbotIgnoreNPC = cfg->get<checkbox_t>("Triggerbot Ignore NPC").callback;
        Config.Triggerbot.Options.OnlyVisible = cfg->get<checkbox_t>("Triggerbot Only Visible").callback;
        
        Config.Triggerbot.Options.ShowBoneLine = cfg->get<color_checkbox_t>("Show Triggerbot Bone Line").callback;
        auto TriggerbotBoneLineColorCFG = cfg->get<color_checkbox_t>("Show Triggerbot Bone Line");
        Config.Triggerbot.Options.BoneLineColor = ImVec4(TriggerbotBoneLineColorCFG.color[0], TriggerbotBoneLineColorCFG.color[1], TriggerbotBoneLineColorCFG.color[2], 1.f);
        Config.Triggerbot.Options.BoneLineColorU32 = ImGui::ColorConvertFloat4ToU32(Config.Triggerbot.Options.BoneLineColor);
        Config.Triggerbot.Options.BoneLineThickness = cfg->get<slider_float_t>("Triggerbot Bone Line Thickness").callback;
    }

        Config.VehicleESP.Options.Enable = cfg->get<checkbox_t>("Enable Vehicle ESP").callback;
        if (Config.VehicleESP.Options.Enable) 
        {
            Config.VehicleESP.Options.ESPDistance = cfg->get<slider_int_t>("Vehicle ESP Render Distance").callback;
            Config.VehicleESP.Options.VehicleMarker = cfg->get<color_checkbox_t>("Vehicle ESP Marker").callback;
            auto VehicleMarkerColorCFG = cfg->get<color_checkbox_t>("Vehicle ESP Marker");
            Config.VehicleESP.Options.VehicleMarkerColor = ImVec4(VehicleMarkerColorCFG.color[0], VehicleMarkerColorCFG.color[1], VehicleMarkerColorCFG.color[2], 1.f);
            Config.VehicleESP.Options.VehicleMarkerColorU32 = ImGui::ColorConvertFloat4ToU32(Config.VehicleESP.Options.VehicleMarkerColor);
            
            Config.VehicleESP.Options.VehicleHealth = cfg->get<color_checkbox_t>("Vehicle ESP Health").callback;
            auto VehicleHealthColorCFG = cfg->get<color_checkbox_t>("Vehicle ESP Health");
            Config.VehicleESP.Options.VehicleHealthColor = ImVec4(VehicleHealthColorCFG.color[0], VehicleHealthColorCFG.color[1], VehicleHealthColorCFG.color[2], 1.f);
            Config.VehicleESP.Options.VehicleHealthColorU32 = ImGui::ColorConvertFloat4ToU32(Config.VehicleESP.Options.VehicleHealthColor);

            Config.VehicleESP.Options.VehicleSnapline = cfg->get<color_checkbox_t>("Vehicle ESP Snapline").callback;
            Config.VehicleESP.Options.VehicleSnaplinePlacement = cfg->get<dropdown_t>("Vehicle ESP Snapline Placement").callback;
            auto VehicleSnaplineColorCFG = cfg->get<color_checkbox_t>("Vehicle ESP Snapline");
            Config.VehicleESP.Options.VehicleSnaplineColor = ImVec4(VehicleSnaplineColorCFG.color[0], VehicleSnaplineColorCFG.color[1], VehicleSnaplineColorCFG.color[2], 1.f);
            Config.VehicleESP.Options.VehicleSnaplineColorU32 = ImGui::ColorConvertFloat4ToU32(Config.VehicleESP.Options.VehicleSnaplineColor);

            Config.VehicleESP.Options.VehicleDistance = cfg->get<color_checkbox_t>("Vehicle ESP Distance").callback;
            auto VehicleDistanceColorCFG = cfg->get<color_checkbox_t>("Vehicle ESP Distance");
            Config.VehicleESP.Options.VehicleDistanceColor = ImVec4(VehicleDistanceColorCFG.color[0], VehicleDistanceColorCFG.color[1], VehicleDistanceColorCFG.color[2], 1.f);
            Config.VehicleESP.Options.VehicleDistanceColorU32 = ImGui::ColorConvertFloat4ToU32(Config.VehicleESP.Options.VehicleDistanceColor);

            Config.VehicleESP.Options.VehicleName = cfg->get<color_checkbox_t>("Vehicle ESP Name").callback;
            auto VehicleNameColorCFG = cfg->get<color_checkbox_t>("Vehicle ESP Name");
            Config.VehicleESP.Options.VehicleNameColor = ImVec4(VehicleNameColorCFG.color[0], VehicleNameColorCFG.color[1], VehicleNameColorCFG.color[2], 1.f);
            Config.VehicleESP.Options.VehicleNameColorU32 = ImGui::ColorConvertFloat4ToU32(Config.VehicleESP.Options.VehicleNameColor);

            Config.VehicleESP.Options.VehicleLock = cfg->get<checkbox_t>("Vehicle ESP Lock").callback;
        }

        Config.PlayerMisc.Options.Enable = cfg->get<checkbox_t>("Enable Player Options").callback;
        if (Config.PlayerMisc.Options.Enable) 
        {
            Config.PlayerMisc.Options.SemiGodmode = cfg->get<checkbox_t>("Enable Semi Godmode").callback;
            static bool last_semigod_state = false;
            if (Config.PlayerMisc.Options.SemiGodmode && !last_semigod_state) {
                notify->add_notify("Semigod Mode", notify_type::error);
            }
            last_semigod_state = Config.PlayerMisc.Options.SemiGodmode;
            Config.PlayerMisc.Options.Godmode = cfg->get<checkbox_t>("Enable God Mode").callback;
            static bool last_godmode_state = false;
            if (Config.PlayerMisc.Options.Godmode && !last_godmode_state) {
                notify->add_notify("Enable Godmode", notify_type::error);
            }
            last_godmode_state = Config.PlayerMisc.Options.Godmode;
            Config.PlayerMisc.Options.Health = cfg->get<checkbox_t>("Set Health").callback;
            Config.PlayerMisc.Options.HealthAmount = cfg->get<slider_float_t>("Health Amount").callback;
            Config.PlayerMisc.Options.Armor = cfg->get<checkbox_t>("Set Armor").callback;
            Config.PlayerMisc.Options.ArmorAmount = cfg->get<slider_float_t>("Armor Amount").callback;
            Config.PlayerMisc.Options.CamFov = cfg->get<checkbox_t>("Enable Cam Fov").callback;
            Config.PlayerMisc.Options.CamFovAmount = cfg->get<slider_float_t>("Cam Fov Amount").callback;
            Config.PlayerMisc.Options.Absorption = cfg->get<checkbox_t>("Enable Absorption").callback;
            static bool last_absorption_state = false;
            if (Config.PlayerMisc.Options.Absorption && !last_absorption_state) {
                notify->add_notify("Absorption", notify_type::error);
            }
            last_absorption_state = Config.PlayerMisc.Options.Absorption;
            Config.PlayerMisc.Options.AbsorptionAmount = cfg->get<slider_float_t>("Absorption Percent").callback;
            Config.PlayerMisc.Options.NoCollision = cfg->get<checkbox_t>("Enable No Collision").callback;
        }

        Config.VehicleMisc.Options.Enable = cfg->get<checkbox_t>("Enable Vehicle Options").callback;
        if (Config.VehicleMisc.Options.Enable) 
        {
            Config.VehicleMisc.Options.VehicleSpeed = cfg->get<checkbox_t>("Enable Vehicle Speed").callback;
            Config.VehicleMisc.Options.VehicleSpeedAmount = cfg->get<slider_float_t>("Vehicle Speed Amount").callback;
            Config.VehicleMisc.Options.VehicleFix = cfg->get<checkbox_t>("Enable Vehicle Fix").callback;
            Config.VehicleMisc.Options.VehicleGodmode = cfg->get<checkbox_t>("Enable Vehicle Godmode").callback;
            static bool last_vehicle_godmode_state = false;
            if (Config.VehicleMisc.Options.VehicleGodmode && !last_vehicle_godmode_state) {
                notify->add_notify("Vehicle Godmode", notify_type::error);
            }
            last_vehicle_godmode_state = Config.VehicleMisc.Options.VehicleGodmode;
            Config.VehicleMisc.Options.EngineFix = cfg->get<checkbox_t>("Enable Engine Fix").callback;
            Config.VehicleMisc.Options.PetrolTankFix = cfg->get<checkbox_t>("Enable Petrol Tank Fix").callback;
            Config.VehicleMisc.Options.OilTankFix = cfg->get<checkbox_t>("Enable Oil Tank Fix").callback;
            Config.VehicleMisc.Options.WaterTankFix = cfg->get<checkbox_t>("Enable Water Tank Fix").callback;
            Config.VehicleMisc.Options.NeverExplode = cfg->get<checkbox_t>("Enable Never Explode").callback;
            
            Config.VehicleMisc.Options.VehicleColor = cfg->get<checkbox_t>("Enable Vehicle Color").callback;
            if (Config.VehicleMisc.Options.VehicleColor) 
            {
                Config.VehicleMisc.Options.PrimaryColor = cfg->get<checkbox_t>("Enable Primary Color").callback;
                Config.VehicleMisc.Options.PrimaryR = cfg->get<slider_int_t>("Primary Color R").callback;
                Config.VehicleMisc.Options.PrimaryG = cfg->get<slider_int_t>("Primary Color G").callback;
                Config.VehicleMisc.Options.PrimaryB = cfg->get<slider_int_t>("Primary Color B").callback;
                
                Config.VehicleMisc.Options.SecondaryColor = cfg->get<checkbox_t>("Enable Secondary Color").callback;
                Config.VehicleMisc.Options.SecondaryR = cfg->get<slider_int_t>("Secondary Color R").callback;
                Config.VehicleMisc.Options.SecondaryG = cfg->get<slider_int_t>("Secondary Color G").callback;
                Config.VehicleMisc.Options.SecondaryB = cfg->get<slider_int_t>("Secondary Color B").callback;
            }
        }

        Config.WeaponMisc.Options.Enable = cfg->get<checkbox_t>("Enable Weapon Options").callback;
        if (Config.WeaponMisc.Options.Enable) 
        {
            Config.WeaponMisc.Options.NoRecoil = cfg->get<checkbox_t>("Enable No Recoil").callback;
            Config.WeaponMisc.Options.NoRecoilAmount = cfg->get<slider_float_t>("No Recoil Value").callback;
            Config.WeaponMisc.Options.NoReload = cfg->get<checkbox_t>("Enable No Reload").callback;
            Config.WeaponMisc.Options.NoSpread = cfg->get<checkbox_t>("Enable No Spread").callback;
            Config.WeaponMisc.Options.NoSpreadAmount = cfg->get<slider_float_t>("No Spread Value").callback;
            Config.WeaponMisc.Options.RangeModify = cfg->get<checkbox_t>("Enable Range Modify").callback;
            Config.WeaponMisc.Options.RangeModifyAmount = cfg->get<slider_float_t>("Range Modify Value").callback;
            Config.WeaponMisc.Options.DamageBoost = cfg->get<checkbox_t>("Enable Damage Boost").callback;
            static bool last_damage_boost_state = false;
            if (Config.WeaponMisc.Options.DamageBoost && !last_damage_boost_state) {
                notify->add_notify("Damage Boost", notify_type::error);
            }
            last_damage_boost_state = Config.WeaponMisc.Options.DamageBoost;
            Config.WeaponMisc.Options.DamageBoostAmount = cfg->get<slider_float_t>("Damage Boost Value").callback;
            Config.WeaponMisc.Options.SafeDamageBoost = cfg->get<checkbox_t>("Enable Safe Damage Boost").callback;
            static bool last_safe_damage_boost_state = false;
            if (Config.WeaponMisc.Options.SafeDamageBoost && !last_safe_damage_boost_state) {
                notify->add_notify("Safe Damage boost", notify_type::error);
            }
            last_safe_damage_boost_state = Config.WeaponMisc.Options.SafeDamageBoost;
            Config.WeaponMisc.Options.SafeDamageBoostAmount = cfg->get<slider_float_t>("Safe Damage Boost Value").callback;
            Config.WeaponMisc.Options.InfiniteAmmo = cfg->get<checkbox_t>("Enable Infinite Ammo").callback;
        }

        Config.Radar.enable = cfg->get<checkbox_t>("Enable Radar").callback;
        if (Config.Radar.enable) 
        {
            Config.Radar.range = cfg->get<slider_int_t>("Radar Range").callback;
            Config.Radar.size = cfg->get<slider_int_t>("Radar Size").callback;
            Config.Radar.position = cfg->get<dropdown_t>("Radar Position").callback;
            Config.Radar.showPlayers = cfg->get<checkbox_t>("Radar Show Players").callback;
            Config.Radar.showVehicles = cfg->get<checkbox_t>("Radar Show Vehicles").callback;
            Config.Radar.showNames = cfg->get<checkbox_t>("Radar Show Names").callback;
            Config.Radar.showDistance = cfg->get<checkbox_t>("Radar Show Distance").callback;
            Config.Radar.showDirection = cfg->get<checkbox_t>("Radar Show Direction").callback;
            Config.Radar.circleStyle = cfg->get<checkbox_t>("Radar Circle Style").callback;
            Config.Radar.showWaves = cfg->get<checkbox_t>("Radar Show Waves").callback;
            Config.Radar.animateWaves = cfg->get<checkbox_t>("Radar Animate Waves").callback;
            
            auto RadarBackgroundColorCFG = cfg->get<color_checkbox_t>("Radar Background Color");
            Config.Radar.backgroundColor[0] = RadarBackgroundColorCFG.color[0];
            Config.Radar.backgroundColor[1] = RadarBackgroundColorCFG.color[1];
            Config.Radar.backgroundColor[2] = RadarBackgroundColorCFG.color[2];
            Config.Radar.backgroundColor[3] = RadarBackgroundColorCFG.color[3];
            
            auto RadarBorderColorCFG = cfg->get<color_checkbox_t>("Radar Border Color");
            Config.Radar.borderColor[0] = RadarBorderColorCFG.color[0];
            Config.Radar.borderColor[1] = RadarBorderColorCFG.color[1];
            Config.Radar.borderColor[2] = RadarBorderColorCFG.color[2];
            Config.Radar.borderColor[3] = RadarBorderColorCFG.color[3];
            
            auto RadarPlayerColorCFG = cfg->get<color_checkbox_t>("Radar Player Color");
            Config.Radar.playerColor[0] = RadarPlayerColorCFG.color[0];
            Config.Radar.playerColor[1] = RadarPlayerColorCFG.color[1];
            Config.Radar.playerColor[2] = RadarPlayerColorCFG.color[2];
            Config.Radar.playerColor[3] = RadarPlayerColorCFG.color[3];
            
            auto RadarEnemyColorCFG = cfg->get<color_checkbox_t>("Radar Enemy Color");
            Config.Radar.enemyColor[0] = RadarEnemyColorCFG.color[0];
            Config.Radar.enemyColor[1] = RadarEnemyColorCFG.color[1];
            Config.Radar.enemyColor[2] = RadarEnemyColorCFG.color[2];
            Config.Radar.enemyColor[3] = RadarEnemyColorCFG.color[3];
            
            auto RadarVehicleColorCFG = cfg->get<color_checkbox_t>("Radar Vehicle Color");
            Config.Radar.vehicleColor[0] = RadarVehicleColorCFG.color[0];
            Config.Radar.vehicleColor[1] = RadarVehicleColorCFG.color[1];
            Config.Radar.vehicleColor[2] = RadarVehicleColorCFG.color[2];
            Config.Radar.vehicleColor[3] = RadarVehicleColorCFG.color[3];
            
            auto RadarFriendColorCFG = cfg->get<color_checkbox_t>("Radar Friend Color");
            Config.Radar.friendColor[0] = RadarFriendColorCFG.color[0];
            Config.Radar.friendColor[1] = RadarFriendColorCFG.color[1];
            Config.Radar.friendColor[2] = RadarFriendColorCFG.color[2];
            Config.Radar.friendColor[3] = RadarFriendColorCFG.color[3];
        }

        Config.VehicleList.Options.Enable = cfg->get<checkbox_t>("Enable Vehicle List").callback;
        if (Config.VehicleList.Options.Enable) 
        {
            Config.VehicleList.Options.ListDistance = cfg->get<slider_int_t>("Vehicle List Distance").callback;
        }

        Config.PlayerList.Options.ListDistance = cfg->get<slider_int_t>("Player List Distance").callback;
        
        strcpy_s(Config.PlayerList.Options.SearchText, sizeof(Config.PlayerList.Options.SearchText), cfg->get<text_field_t>("Player List Search").callback.c_str());
        strcpy_s(Config.VehicleList.Options.SearchText, sizeof(Config.VehicleList.Options.SearchText), cfg->get<text_field_t>("Vehicle List Search").callback.c_str());
    }
}