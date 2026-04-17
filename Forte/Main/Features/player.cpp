#define NOMINMAX
#include "player.hpp"
#include "tracer.hpp"
#include <Main/Options.hpp>
#include <Main/FivemSDK/Fivem.hpp>
#include <Main/FivemSDK/Classes.hpp>
#include <Main/FivemSDK/Offsets.hpp>
#include <thread>
#include <vector>
#include <algorithm>
#include <Utils/Dependencies/ImGui/imgui.h>
#include <Utils/Dependencies/ImGui/framework/headers/functions.h>
#include <Utils/Dependencies/ImGui/framework/headers/widgets.h>
#include <Utils/FrameWork.hpp> 

bool TPVehicle = false;
uint64_t TPModelInfo = 0;
uint64_t TPObject = 0;
uint64_t TPNavigation = 0;
Vector3D TPPosition = Vector3D(0, 0, 0);

Vector3D SavedPeekPosition = Vector3D(0, 0, 0);
bool ShowPeekMarker = false;
float MarkerStartTime = 0.0f;

extern Cheat::CFiveFramework C_Five;

class CCamGameplayDirector
{
public:
    uint64_t GetCamera() { return 0; }
};

namespace Cheat
{
    void Player::TeleportToWaypoint() {

        for (int i = 0; i < 2000; ++i) {
            uint64_t Blip = M_base::mem::Read<uint64_t>(C_Five.GetBlipListAddress() + (i * 8));
            if (!Blip) continue;

            int BlipIcon = M_base::mem::Read<int>(Blip + 0x40);
            int BlipColor = M_base::mem::Read<int>(Blip + 0x48);

            if (BlipColor != BlipColor::ColorWaypoint || BlipIcon != BlipSprite::SpriteWaypoint) continue;

            Vector2D WaypointPos = M_base::mem::Read<Vector2D>(Blip + 0x10);
            if (WaypointPos.x == 0 || WaypointPos.y == 0) continue;

            auto teleportData = GetTeleportTarget();
            auto Object = std::get<0>(teleportData);
            auto Navigation = std::get<1>(teleportData);
            auto ModelInfo = std::get<2>(teleportData);
            if (!Object || !Navigation || !ModelInfo) continue;

            Vector3D TeleportPos(WaypointPos.x, WaypointPos.y, -210.f);
            C_Five.TeleportFunc(Object, Navigation, ModelInfo, TeleportPos, TeleportPos, true);
            break; // Exit after finding the first valid waypoint
        }
    }

    void Player::TeleportToCoord(Vector3D Coord) {

        auto teleportData = GetTeleportTarget();
        auto Object = std::get<0>(teleportData);
        auto Navigation = std::get<1>(teleportData);
        auto ModelInfo = std::get<2>(teleportData);
        if (!Object || !Navigation || !ModelInfo) return;

        C_Five.TeleportFunc(Object, Navigation, ModelInfo, Coord, Coord, true);
    }

    void Player::FixVehicle() {
        if (!Config.VehicleMisc.Options.Enable || !Config.VehicleMisc.Options.VehicleFix) return;

        if (auto* CurrentVehicle = C_Five.GetLocalPlayerInfo().Ped->GetLastVehicle()) {
            CurrentVehicle->FixVehicle();
        }
    }

    std::tuple<uint64_t, uint64_t, uint64_t> Player::GetTeleportTarget() {
        uint64_t Object = 0, Navigation = 0, ModelInfo = 0;
        auto* Ped = C_Five.GetLocalPlayerInfo().Ped;
        if (!Ped) return {0, 0, 0};

        if (Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
            if (auto* Vehicle = Ped->GetLastVehicle()) {
                Object = reinterpret_cast<uint64_t>(Vehicle);
                Navigation = Vehicle->GetNavigation();
                ModelInfo = Vehicle->GetModelInfo();
            }
        } else {
            Object = reinterpret_cast<uint64_t>(Ped);
            Navigation = Ped->GetNavigation();
            ModelInfo = Ped->GetModelInfo();
        }
        return {Object, Navigation, ModelInfo};
    }

    void Player::MainFeatureLoop() {
        static float originalCamDistance = 0.0f;
        static uint64_t currentModelInfo = 0;
        static CVehicle* lastVehicle = nullptr;
        static float accel_t1 = 0, accel_t2 = 0, accel_t3 = 0, accel_t4 = 0;
        static bool nocollisionActive = false;
        static float previousHealth = 0.0f, previousArmor = 0.0f;
        static bool absorptionInitialized = false;
        static CWeaponInfo* lastWeaponInfo = nullptr;
        static float originalDamage = 0.0f;
        static uint32_t lastSafeDamageVal = 0;
        static bool safeDamageActive = false;

        while (!g_Options.General.ShutDown) {
            if (!Config.PlayerMisc.Options.Enable && !Config.VehicleMisc.Options.Enable && !Config.WeaponMisc.Options.Enable) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            auto lplayer = C_Five.GetLocalPlayerInfo();
            if (!lplayer.Ped) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                continue;
            }

            // Godmode and Semi-Godmode
            if (Config.PlayerMisc.Options.Godmode) {
                if (lplayer.Ped->GetHealth() < 197) lplayer.Ped->SetHealth(199);
                if (lplayer.Ped->GetArmor() < 97) lplayer.Ped->SetArmor(99);
            } else if (Config.PlayerMisc.Options.SemiGodmode && lplayer.Ped->GetHealth() < 195) {
                lplayer.Ped->SetHealth(199);
            }

            // Health and Armor
            if (Config.PlayerMisc.Options.Health) {
                lplayer.Ped->SetHealth(Config.PlayerMisc.Options.HealthAmount + 100);
            }
            if (Config.PlayerMisc.Options.Armor) {
                lplayer.Ped->SetArmor(Config.PlayerMisc.Options.ArmorAmount);
            }

            // Absorption
            if (Config.PlayerMisc.Options.Absorption) {
                float currentHealth = lplayer.Ped->GetHealth();
                float currentArmor = lplayer.Ped->GetArmor();
                float maxHealth = lplayer.Ped->GetMaxHealth();
                float maxArmor = 100.0f;
                float absorptionPercent = Config.PlayerMisc.Options.AbsorptionAmount;

                if (!absorptionInitialized || currentHealth > previousHealth + 50.0f) {
                    previousHealth = currentHealth;
                    previousArmor = currentArmor;
                    absorptionInitialized = true;
                } else {
                    bool damageTaken = false;
                    if (currentHealth < previousHealth) {
                        float healthDamage = previousHealth - currentHealth;
                        float healthAbsorption = healthDamage * (absorptionPercent / 100.0f);
                        float newHealth = std::min(currentHealth + healthAbsorption, maxHealth);
                        lplayer.Ped->SetHealth(newHealth);
                        previousHealth = newHealth;
                        damageTaken = true;
                    }
                    if (currentArmor < previousArmor) {
                        float armorDamage = previousArmor - currentArmor;
                        float armorAbsorption = armorDamage * (absorptionPercent / 100.0f);
                        float newArmor = std::min(currentArmor + armorAbsorption, maxArmor);
                        lplayer.Ped->SetArmor(newArmor);
                        previousArmor = newArmor;
                        damageTaken = true;
                    }
                    if (!damageTaken) {
                        previousHealth = currentHealth;
                        previousArmor = currentArmor;
                    }
                }
            } else if (absorptionInitialized) {
                previousHealth = lplayer.Ped->GetHealth();
                previousArmor = lplayer.Ped->GetArmor();
            }

            // Weapon Modifications
            if (Config.WeaponMisc.Options.Enable) {
                if (auto* WeaponManager = lplayer.Ped->GetWeaponManager()) {
                    if (auto* WeaponInfo = WeaponManager->GetWeaponInfo()) {
                        if (Config.WeaponMisc.Options.NoRecoil) {
                            M_base::mem::WriteMemory<float>(WeaponInfo + 0x2F4, Config.WeaponMisc.Options.NoRecoilAmount);
                        }
                        if (Config.WeaponMisc.Options.NoReload) {
                            M_base::mem::WriteMemory<float>(WeaponInfo + 0x134, 1000);
                        }
                        if (Config.WeaponMisc.Options.NoSpread) {
                            M_base::mem::WriteMemory<float>(WeaponInfo + 0x84, Config.WeaponMisc.Options.NoSpreadAmount);
                        }
                        if (Config.WeaponMisc.Options.RangeModify) {
                            M_base::mem::WriteMemory<float>(WeaponInfo + 0x28, Config.WeaponMisc.Options.RangeModifyAmount);
                        }
                        if (Config.WeaponMisc.Options.InfiniteAmmo) {
                            if (auto AmmoInfo = M_base::mem::Read<uintptr_t>(WeaponInfo + 0x60)) {
                                if (auto AmmoCount = M_base::mem::Read<uintptr_t>(AmmoInfo + 0x8)) {
                                    if (auto AmmoCount2 = M_base::mem::Read<uintptr_t>(AmmoCount + 0x0)) {
                                        M_base::mem::WriteMemory<float>(AmmoCount2 + 0x18, 30);
                                    }
                                }
                            }
                        }
                        if (Config.WeaponMisc.Options.DamageBoost) {
                            if (WeaponInfo != lastWeaponInfo) {
                                originalDamage = M_base::mem::Read<float>(WeaponInfo + 0xB0);
                                lastWeaponInfo = WeaponInfo;
                            }
                            M_base::mem::WriteMemory<float>(WeaponInfo + 0xB0, Config.WeaponMisc.Options.DamageBoostAmount);
                        } else if (lastWeaponInfo == WeaponInfo && originalDamage != 0) {
                            M_base::mem::WriteMemory<float>(WeaponInfo + 0xB0, originalDamage);
                        }
                        if (Config.WeaponMisc.Options.SafeDamageBoost) {
                            uint32_t safeDamageVal = static_cast<uint32_t>(Config.WeaponMisc.Options.SafeDamageBoostAmount);
                            if (WeaponInfo != lastWeaponInfo || safeDamageVal != lastSafeDamageVal) {
                                M_base::mem::WriteMemory<uint32_t>(WeaponInfo + 0x120, safeDamageVal);
                                lastSafeDamageVal = safeDamageVal;
                                lastWeaponInfo = WeaponInfo;
                                safeDamageActive = true;
                            } else if (safeDamageActive) {
                                uint32_t currentDamage = M_base::mem::Read<uint32_t>(WeaponInfo + 0x120);
                                if (currentDamage != safeDamageVal) {
                                    M_base::mem::WriteMemory<uint32_t>(WeaponInfo + 0x120, safeDamageVal);
                                }
                            }
                        } else if (safeDamageActive && lastWeaponInfo == WeaponInfo) {
                            M_base::mem::WriteMemory<uint32_t>(WeaponInfo + 0x120, 1);
                            safeDamageActive = false;
                        }
                    }
                }
            }

            // Vehicle Speed
            if (Config.VehicleMisc.Options.Enable && Config.VehicleMisc.Options.VehicleSpeed && lplayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
                auto* CurrentVehicle = lplayer.Ped->GetLastVehicle();
                if (CurrentVehicle) {
                    if (CurrentVehicle != lastVehicle) {
                        lastVehicle = CurrentVehicle;
                        accel_t1 = static_cast<float>(CurrentVehicle->Get_Acceleration_t1(reinterpret_cast<uint64_t>(CurrentVehicle)));
                        accel_t2 = static_cast<float>(CurrentVehicle->Get_Acceleration_t2(reinterpret_cast<uint64_t>(CurrentVehicle)));
                        accel_t3 = static_cast<float>(CurrentVehicle->Get_Acceleration_t3(reinterpret_cast<uint64_t>(CurrentVehicle)));
                        accel_t4 = static_cast<float>(CurrentVehicle->Get_Acceleration_t4(reinterpret_cast<uint64_t>(CurrentVehicle)));
                        CurrentVehicle->set_acceleration(reinterpret_cast<uint64_t>(CurrentVehicle), Config.VehicleMisc.Options.VehicleSpeedAmount);
                    }
                }
            } else if (lastVehicle && lplayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
                auto* CurrentVehicle = lplayer.Ped->GetLastVehicle();
                if (CurrentVehicle == lastVehicle) {
                    if (accel_t1 != 0 && accel_t2 != 0 && accel_t3 != 0 && accel_t4 != 0) {
                        CurrentVehicle->set_acceleration_t1(reinterpret_cast<uint64_t>(CurrentVehicle), accel_t1);
                        CurrentVehicle->set_acceleration_t2(reinterpret_cast<uint64_t>(CurrentVehicle), accel_t2);
                        CurrentVehicle->set_acceleration_t3(reinterpret_cast<uint64_t>(CurrentVehicle), accel_t3);
                        CurrentVehicle->set_acceleration_t4(reinterpret_cast<uint64_t>(CurrentVehicle), accel_t4);
                    }
                }
            }

            // Vehicle Godmode
            if (Config.VehicleMisc.Options.Enable && Config.VehicleMisc.Options.VehicleGodmode && lplayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
                auto* CurrentVehicle = lplayer.Ped->GetLastVehicle();
                if (CurrentVehicle) {
                    CurrentVehicle->SetInvencible(true);
                    float maxHealth = (std::max)(CurrentVehicle->GetMaxHealth(), 1000.0f);
                    CurrentVehicle->SetHealth(maxHealth);
                }
            } else if (lplayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
                auto* CurrentVehicle = lplayer.Ped->GetLastVehicle();
                if (CurrentVehicle) {
                    CurrentVehicle->SetInvencible(false);
                }
            }

            // Engine Fix (motor health only)
            if (Config.VehicleMisc.Options.Enable && Config.VehicleMisc.Options.EngineFix && lplayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
                auto* CurrentVehicle = lplayer.Ped->GetLastVehicle();
                if (CurrentVehicle) {
                    if (CurrentVehicle->GetEngineHealth() < 1000.0f) {
                        CurrentVehicle->SetEngineHealth(1000.0f);
                    }
                }
            }

            // Tank fixes and explosion control
            if (Config.VehicleMisc.Options.Enable && lplayer.Ped->HasConfigFlag(CPED_CONFIG_FLAG_InVehicle)) {
                auto* CurrentVehicle = lplayer.Ped->GetLastVehicle();
                if (CurrentVehicle) {
                    if (Config.VehicleMisc.Options.PetrolTankFix) {
                        CurrentVehicle->SetPetrolTankHealth(1000.0f);
                    }
                    if (Config.VehicleMisc.Options.OilTankFix) {
                        CurrentVehicle->SetOilTankHealth(1000.0f);
                    }
                    if (Config.VehicleMisc.Options.WaterTankFix) {
                        CurrentVehicle->SetWaterTankHealth(1000.0f);
                    }
                    if (Config.VehicleMisc.Options.NeverExplode) {
                        CurrentVehicle->SetNeverExplode(true);
                    } else {
                        CurrentVehicle->SetNeverExplode(false);
                    }
                }
            }

            // Camera FOV
            if (Config.PlayerMisc.Options.CamFov) {
                auto ModelInfo = lplayer.Ped->GetModelInfo();
                if (ModelInfo != currentModelInfo) {
                    currentModelInfo = ModelInfo;
                    originalCamDistance = M_base::mem::Read<float>(ModelInfo + 0x38);
                }
                float finalValue = -5.f + (Config.PlayerMisc.Options.CamFovAmount / 100.f) * (1.f - -5.f);
                M_base::mem::WriteMemory(currentModelInfo + 0x38, finalValue);
            } else if (currentModelInfo != 0) {
                M_base::mem::WriteMemory(currentModelInfo + 0x38, originalCamDistance);
            }

            // No Collision
            if (Config.PlayerMisc.Options.NoCollision) {
                auto navig = M_base::mem::Read<uint64_t>(reinterpret_cast<uint64_t>(lplayer.Ped) + 0x30);
                if (navig) {
                    if (auto addr2 = M_base::mem::Read<uint64_t>(navig + 0x10)) {
                        if (auto addr3 = M_base::mem::Read<uint64_t>(addr2 + 0x20)) {
                            if (auto addr4 = M_base::mem::Read<uint64_t>(addr3 + 0x70)) {
                                if (auto addr5 = M_base::mem::Read<uint64_t>(addr4 + 0x0)) {
                                    M_base::mem::WriteMemory<float>(addr5 + 0x2C, -1.0f);
                                    nocollisionActive = true;
                                }
                            }
                        }
                    }
                }
            } else if (nocollisionActive) {
                auto navig = M_base::mem::Read<uint64_t>(reinterpret_cast<uint64_t>(lplayer.Ped) + 0x30);
                if (navig) {
                    if (auto addr2 = M_base::mem::Read<uint64_t>(navig + 0x10)) {
                        if (auto addr3 = M_base::mem::Read<uint64_t>(addr2 + 0x20)) {
                            if (auto addr4 = M_base::mem::Read<uint64_t>(addr3 + 0x70)) {
                                if (auto addr5 = M_base::mem::Read<uint64_t>(addr4 + 0x0)) {
                                    M_base::mem::WriteMemory<float>(addr5 + 0x2C, 0.25f);
                                    nocollisionActive = false;
                                }
                            }
                        }
                    }
                }
            }

            // Vehicle Fix
            FixVehicle();


            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }

    void Player::MapTeleport() {
        static int selected_location = -1;
        
        static const char* locations[] = {
            "Legion Square", "Paleto Bay", "Main LS Customs", "IAA Roof", "FIB Roof",
            "Maze Bank", "Mount Chiliad", "Casino", "Prison", "Military Base", "Void",
            "Central Los Santos Hospital", "Pillbox Hill Medical Center", "Mount Zonah Medical Center",
            "Sandy Shores Medical Center", "Paleto Bay Medical Center",
            "Rockford Hills Medical Center", "Vinewood Medical Center", "Eclipse Medical Tower",
            "Davis Medical Center", "El Burro Heights Hospital", "Hawick Avenue Clinic",
            "Bayview Lodge Hospital", "Thomson Scrapyard Clinic", "Grapeseed Medical Clinic",
            "Torture Room X", "Trevor's Meth Lab", "Pacific Standard Bank Vault",
            "Lester's House", "Strip Club DJ Booth", "Blaine County Savings Bank",
            "Police Station", "Humane Labs Entrance", "Burnt FIB Building",
            "10 Car Garage Back Room", "Humane Labs Tunnel", "Floyd's Apartment"
        };

        static const Vector3D teleportLocations[] = {
            { 190.52f, -873.23f, 31.5f },
            { -138.52f, 6356.99f, 31.49f },
            { -365.425f, -131.809f, 37.873f },
            { 134.085f, -637.859f, 262.851f },
            { -150.126f, -754.591f, 262.865f },
            { -75.015f, -818.215f, 326.176f },
            { 495.0f, 5589.0f, 795.0f },
            { 911.957f, 38.3382f, 80.7207f },
            { 1702.08f, 2650.51f, 45.5649f },
            { -2751.12f, 3316.4f, 32.8117f },
            { 15000.0f, 15000.0f, 0.0f },
            { 339.85f, -1394.56f, 32.51f },
            { 307.87f, -595.55f, 43.28f },
            { -450.99f, -340.91f, 34.50f },
            { 1839.6f, 3672.93f, 34.28f },
            { -247.76f, 6325.57f, 32.43f },
            { -874.51f, -307.55f, 39.58f },
            { 639.11f, 1.12f, 82.79f },
            { -691.28f, 293.03f, 83.16f },
            { 360.65f, -582.14f, 28.82f },
            { 1154.02f, -1520.58f, 34.84f },
            { 305.24f, -1434.0f, 29.8f },
            { -245.18f, 6229.42f, 31.49f },
            { 2487.47f, 4960.48f, 44.37f },
            { 1826.9f, 3685.8f, 34.27f },
            { 147.170f, -2201.804f, 4.688f },
            { 1391.773f, 3608.716f, 38.942f },
            { 255.851f, 217.030f, 101.683f },
            { 1273.898f, -1719.304f, 54.771f },
            { 126.135f, -1278.583f, 29.270f },
            { -109.299f, 6464.035f, 31.627f },
            { 436.491f, -982.172f, 30.699f },
            { 3619.749f, 2742.740f, 28.690f },
            { 160.868f, -745.831f, 250.063f },
            { 223.193f, -967.322f, 99.000f },
            { 3525.495f, 3705.301f, 20.992f },
            { -1150.703f, -1520.713f, 10.633f }
        };

        gui->begin_group();
        {
            widgets->begin_child("Predefined Locations");
            {
                for (int i = 0; i < IM_ARRAYSIZE(locations); i++) {
                    if (widgets->selectable(locations[i], selected_location == i)->value_changed) {
                        selected_location = i;
                    }
                    if (selected_location == i && ImGui::IsItemClicked() && ImGui::IsMouseDoubleClicked(0)) {
                        if (selected_location >= 0 && selected_location < IM_ARRAYSIZE(teleportLocations)) {
                            auto teleportData = GetTeleportTarget();
                            auto Object = std::get<0>(teleportData);
                            auto Navigation = std::get<1>(teleportData);
                            auto ModelInfo = std::get<2>(teleportData);
                            if (Object && Navigation && ModelInfo) {
                                Vector3D targetPos = teleportLocations[selected_location];
                                C_Five.TeleportFunc(Object, Navigation, ModelInfo, targetPos, targetPos, true);
                            }
                        }
                    }
                }
            }
            widgets->end_child();
        }
        gui->end_group();
        
        gui->sameline();
        
        gui->begin_group();
        {
            widgets->begin_child("Teleport Options");
            {
                if (widgets->button("Teleport to Waypoint")->value_changed) {
                    TeleportToWaypoint();
                }
            }
            widgets->end_child();
            
            
            widgets->begin_child("Peek Assist Location");
            {
                if (widgets->button("Save Peek Position")->value_changed) {
                    SavePeekPosition();
                }
                
                widgets->key_select("Save Peek Position Key", &cfg->get<checkbox_t>("Save Peek Position Key").state.key);
            }
            widgets->end_child();
            
            widgets->begin_child("Peek Assist Teleport");
            {
                float savedX = cfg->get<slider_float_t>("Peek Assist Location X").callback;
                float savedY = cfg->get<slider_float_t>("Peek Assist Location Y").callback;
                float savedZ = cfg->get<slider_float_t>("Peek Assist Location Z").callback;
                
                if (savedX != 0.0f || savedY != 0.0f || savedZ != 0.0f) {
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Peek Position: X: %.2f, Y: %.2f, Z: %.2f", savedX, savedY, savedZ);
                } else {
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "No peek position saved");
                }
                
                if (widgets->button("Teleport to Peek Position")->value_changed) {
                    TeleportToPeekPosition();
                }
                
                widgets->key_select("Teleport to Peek Position Key", &cfg->get<checkbox_t>("Teleport to Peek Position Key").state.key);
            }
            widgets->end_child();
        }
        gui->end_group();
    }

    void Player::Locations() {
        static std::vector<std::pair<std::string, Vector3D>> savedLocations;
        static int selectedLocation = -1;
        static char locationName[256] = "";
        
        gui->begin_group();
        {
            widgets->begin_child("Saved Locations");
            {
                for (int i = 0; i < savedLocations.size(); i++) {
                    if (widgets->selectable(savedLocations[i].first.c_str(), selectedLocation == i)->value_changed) {
                        selectedLocation = i;
                    }
                    
                    if (selectedLocation == i && ImGui::IsItemClicked() && ImGui::IsMouseDoubleClicked(0)) {
                        if (selectedLocation >= 0 && selectedLocation < savedLocations.size()) {
                            auto teleportData = GetTeleportTarget();
                            auto Object = std::get<0>(teleportData);
                            auto Navigation = std::get<1>(teleportData);
                            auto ModelInfo = std::get<2>(teleportData);
                            if (Object && Navigation && ModelInfo) {
                                Vector3D targetPos = savedLocations[selectedLocation].second;
                                C_Five.TeleportFunc(Object, Navigation, ModelInfo, targetPos, targetPos, true);
                            }
                        }
                    }
                }
                
                if (savedLocations.empty()) {
                    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "No saved locations yet");
                }
            }
            widgets->end_child();
        }
        gui->end_group();
        
        gui->sameline();
        
        gui->begin_group();
        {
            widgets->begin_child("Location Management");
            {
                widgets->config_field("Location Name", locationName, sizeof(locationName));
                
                if (widgets->button("Save Current Location")->value_changed) {
                    auto lplayer = C_Five.GetLocalPlayerInfo();
                    if (lplayer.Ped) {
                        Vector3D currentPos = M_base::mem::Read<Vector3D>(reinterpret_cast<uint64_t>(lplayer.Ped) + 0x90);
                        std::string name = std::string(locationName);
                        if (name.empty()) {
                            name = "Location " + std::to_string(savedLocations.size() + 1);
                        }
                        savedLocations.push_back({name, currentPos});
                        memset(locationName, 0, sizeof(locationName));
                    }
                }
                
                if (widgets->button("Delete Selected Location")->value_changed) {
                    if (selectedLocation >= 0 && selectedLocation < savedLocations.size()) {
                        savedLocations.erase(savedLocations.begin() + selectedLocation);
                        selectedLocation = -1;
                    }
                }
                
                if (widgets->button("Clear All Locations")->value_changed) {
                    savedLocations.clear();
                    selectedLocation = -1;
                }
            }
            widgets->end_child();
            
            widgets->begin_child("Selected Location Info");
            {
                if (selectedLocation >= 0 && selectedLocation < savedLocations.size()) {
                    auto& location = savedLocations[selectedLocation];
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Name: %s", location.first.c_str());
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "X: %.2f", location.second.x);
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Y: %.2f", location.second.y);
                    ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Z: %.2f", location.second.z);
                    
                    if (widgets->button("Teleport to Location")->value_changed) {
                        auto teleportData = GetTeleportTarget();
                        auto Object = std::get<0>(teleportData);
                        auto Navigation = std::get<1>(teleportData);
                        auto ModelInfo = std::get<2>(teleportData);
                        if (Object && Navigation && ModelInfo) {
                            C_Five.TeleportFunc(Object, Navigation, ModelInfo, location.second, location.second, true);
                        }
                    }
                } else {
                    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Select a location");
                }
            }
            widgets->end_child();
        }
        gui->end_group();
    }

    int Player::GetId() {
        auto lplayer = C_Five.GetLocalPlayerInfo();
        if (!lplayer.Ped) return -1;
        
        uint64_t playerInfo = M_base::mem::Read<uint64_t, uint64_t>(reinterpret_cast<uint64_t>(lplayer.Ped) + PlayerInfo);
        if (!playerInfo) return -1;
        
        return M_base::mem::Read<int, uint64_t>(playerInfo + Id);
    }

    void Player::copyclothes(CPed* Ped) {
        uint64_t drawhandler = M_base::mem::Read<uint64_t>(Ped + 0x48);

        uint64_t shoes  = M_base::mem::Read<uint64_t>(drawhandler + 0xF0);
        uint64_t leg    = M_base::mem::Read<uint64_t>(drawhandler + 0xF8);
        uint64_t body   = M_base::mem::Read<uint64_t>(drawhandler + 0x100);
        uint64_t tshirt = M_base::mem::Read<uint64_t>(drawhandler + 0x108);
        uint64_t mask   = M_base::mem::Read<uint64_t>(drawhandler + 0x110);
        uint64_t hand   = M_base::mem::Read<uint64_t>(drawhandler + 0xF4);
        uint64_t bag    = M_base::mem::Read<uint64_t>(drawhandler + 0xFC);
        uint64_t armor  = M_base::mem::Read<uint64_t>(drawhandler + 0x10C);

        uintptr_t localPlayerAddr = reinterpret_cast<uintptr_t>(C_Five.GetLocalPlayerInfo().Ped);
        uint64_t local_drawhandler = M_base::mem::Read<uint64_t>(localPlayerAddr + 0x48);

        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0xF0,  shoes);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0xF8,  leg);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0x100, body);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0x108, tshirt);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0x110, mask);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0xF4,  hand);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0xFC,  bag);
        M_base::mem::WriteMemory<uint64_t>(local_drawhandler + 0x10C, armor);

        M_base::mem::WriteMemory(C_Five.GetLocalPlayerInfo().Ped + 0xAC, 0);
    }

    void Player::StartFeatureThreads() {
        std::thread mainThread(&Player::MainFeatureLoop);
        mainThread.detach();

        std::thread tracerThread(&Cheat::Tracer::bullet_impacts);
        tracerThread.detach();
        
        std::thread peekAssistKeyThread(&Player::PeekAssistKeyLoop);
        peekAssistKeyThread.detach();
    }

    void Player::SavePeekPosition() {
        auto lplayer = C_Five.GetLocalPlayerInfo();
        if (lplayer.Ped) {
            Vector3D currentPos = M_base::mem::Read<Vector3D>(reinterpret_cast<uint64_t>(lplayer.Ped) + 0x90);
            SavedPeekPosition = currentPos;
            
            cfg->get<slider_float_t>("Peek Assist Location X").callback = currentPos.x;
            cfg->get<slider_float_t>("Peek Assist Location Y").callback = currentPos.y;
            cfg->get<slider_float_t>("Peek Assist Location Z").callback = currentPos.z;
            
            ShowPeekMarker = true;
            MarkerStartTime = static_cast<float>(ImGui::GetTime());
            
            notify->add_notify("Peek position saved!", warning);
        }
    }

    void Player::TeleportToPeekPosition() {
        float savedX = cfg->get<slider_float_t>("Peek Assist Location X").callback;
        float savedY = cfg->get<slider_float_t>("Peek Assist Location Y").callback;
        float savedZ = cfg->get<slider_float_t>("Peek Assist Location Z").callback;
        
        if (savedX == 0.0f && savedY == 0.0f && savedZ == 0.0f) {
            notify->add_notify("No peek position saved!", error);
            return;
        }
        
        TeleportToCoord(Vector3D(savedX, savedY, savedZ));
        notify->add_notify("Teleported to peek position!", warning);
    }

    void Player::RenderPeekMarker() {
        if (!ShowPeekMarker) return;
        
        float currentTime = static_cast<float>(ImGui::GetTime());
        float elapsedTime = currentTime - MarkerStartTime;
        
        if (elapsedTime > 5.0f) {
            ShowPeekMarker = false;
            return;
        }
        
        ImVec2 screenPos = C_Five.WorldToScreen(SavedPeekPosition);
        if (screenPos.x == 0.0f && screenPos.y == 0.0f) {
            return;
        }
        
        float alpha = 1.0f - (elapsedTime / 5.0f);
        float pulse = sin(currentTime * 10.0f) * 0.3f + 0.7f;
        
        ImDrawList* drawList = ImGui::GetBackgroundDrawList();
        
        ImVec2 center = screenPos;
        float radius = 15.0f + (pulse * 3.0f);
        
        ImU32 outerColor = IM_COL32(0, 255, 0, (int)(alpha * 255));
        ImU32 innerColor = IM_COL32(255, 255, 255, (int)(alpha * 200));
        ImU32 textColor = IM_COL32(0, 0, 0, (int)(alpha * 255));
        
        drawList->AddCircleFilled(center, radius, outerColor);
        drawList->AddCircle(center, radius, IM_COL32(0, 0, 0, (int)(alpha * 255)), 0, 2.0f);
        drawList->AddCircleFilled(center, radius - 3.0f, innerColor);
        
        ImVec2 textSize = ImGui::CalcTextSize("PEEK");
        ImVec2 textPos = ImVec2(center.x - textSize.x * 0.5f, center.y - textSize.y * 0.5f);
        drawList->AddText(textPos, textColor, "PEEK");
    }

    void Player::PeekAssistKeyLoop() {
        static bool savePeekKeyPressed = false;
        static bool teleportPeekKeyPressed = false;
        
        while (!g_Options.General.ShutDown) {
            if (cfg->get<checkbox_t>("Save Peek Position Key").state.key != 0) {
                if (GetAsyncKeyState(cfg->get<checkbox_t>("Save Peek Position Key").state.key) & 0x8000) {
                    if (!savePeekKeyPressed) {
                        SavePeekPosition();
                        savePeekKeyPressed = true;
                    }
                } else {
                    savePeekKeyPressed = false;
                }
            }
            
            if (cfg->get<checkbox_t>("Teleport to Peek Position Key").state.key != 0) {
                if (GetAsyncKeyState(cfg->get<checkbox_t>("Teleport to Peek Position Key").state.key) & 0x8000) {
                    if (!teleportPeekKeyPressed) {
                        TeleportToPeekPosition();
                        teleportPeekKeyPressed = true;
                    }
                } else {
                    teleportPeekKeyPressed = false;
                }
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}