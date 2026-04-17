#include <algorithm>
#include <windows.h>
#include <tlhelp32.h>
#include "Fivem.hpp"
#include <fstream>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <psapi.h>
#include <regex>
#include <thread>
#include <chrono>
#include <Utils/Dependencies/DirectX/Include/d3dx9.h>
#include <Utils/Math/Vectors/Vector3D.hpp>
#include "simplemath.h"
#include "GTADefines.hpp"
#include <Main/Features/esp.hpp>
#include <cmath>
#include <iostream>
#include <Main/Options.hpp>
#include <unordered_set>
#include <wininet.h>
#include <Main/Features/playernames.hpp>
#include <Utils/Dependencies/ImGui/framework/headers/config.h>

#pragma comment(lib, "wininet.lib")

struct PedBarFix {
	int id;
	float health;
	float armor;
};

std::vector<PedBarFix> pedBarFix;


namespace Cheat
{
	uint64_t EntityType;
	uint64_t Armor;
	uint64_t BoneManager;
	uint64_t PlayerInfo;
	uint64_t PlayerNetID;
	uint64_t Id;
	uint64_t WeaponManager;
	uint64_t FragInsNmGTA;
	uint64_t ConfigFlags;
	uint64_t MaxHealth;
	uint64_t LastVehicle;
	uint64_t Driver;
	uint64_t DoorLock;
	uint64_t Handling;
	uint64_t VehicleState;
	uint64_t Stamina;
	uint64_t VisibleFlag;
	uint64_t PlayerSpeed;
	uint64_t SyncTree;


	int initializetime = 0;

	int ModuleBase = 0;

	void CFiveFramework::Initialize()
	{
		if (Build_Found)
			return;

		int ppid = GetGTAPID();

		int buildNumber = GetBuild(ppid);

	    if (buildNumber == 2944)
		{
			Pid = GetGTAPID();
			if (Pid)
			{
				Pid = Pid;
				GameBuild = GAME_VERSION_GTA_b2944;
				ModuleName = GetProcessName(Pid);
			}

			ModuleBase = M_base::mem::GetModuleBaseByName(Pid, M_base::Misc::String2WString(ModuleName));
			if (ModuleBase)
			{
				World = ModuleBase + 0x257BEA0;
				ReplayInterface = ModuleBase + 0x1F42068;
				ViewPort = ModuleBase + 0x1FEAAC0;
				Camera = ModuleBase + 0x1FEB968;
				bIsPlayerAiming = ModuleBase + 0x2CE2A94;
				PlayerAimingAt = ModuleBase + 0x1FF8AF0;
				HandleBullet = ModuleBase + 0x1003F80;
				BlipList = ModuleBase + 0x1FF3130;
                Freecam = 0x27B367;


				EntityType = 0x1098;
				Armor = 0x150C;
				BoneManager = 0x430;
				PlayerInfo = 0x10A8;
				PlayerNetID = 0xE8;
				WeaponManager = 0x10B8;
				FragInsNmGTA = 0x1430;
				ConfigFlags = 0x1444;
				Id = 0xE8;
				MaxHealth = 0x284;
				LastVehicle = 0xD10;
				Driver = 0xC48;
				DoorLock = 0x1370;
				Handling = 0x918;
				VehicleState = 0x92A;
				Stamina = 0xCF4;
				VisibleFlag = 0x145C;
				PlayerSpeed = 0x0D40;


				SyncTree = 0x118786C;

				buildNumber = 2944;
				Build_Found = true;
			}
		}
		else if (buildNumber == 3095)
		{
			Pid = GetGTAPID();
			if (Pid)
			{
				Pid = Pid;
				GameBuild = GAME_VERSION_GTA_b3095;
				ModuleName = GetProcessName(Pid);
			}

			ModuleBase = M_base::mem::GetModuleBaseByName(Pid, M_base::Misc::String2WString(ModuleName));
			if (ModuleBase)
			{
				World = ModuleBase + 0x2593320;
				ReplayInterface = ModuleBase + 0x1F58B58;
				ViewPort = ModuleBase + 0x20019E0;
				Camera = ModuleBase + 0x2002888;
				bIsPlayerAiming = ModuleBase + 0x2D3839C;
				PlayerAimingAt = ModuleBase + 0x200FA10;
				HandleBullet = ModuleBase + 0x100F5A4;
				BlipList = ModuleBase + 0x2002FA0;
                Freecam = 0x27B367;

				EntityType = 0x1098;
				Armor = 0x150C;
				BoneManager = 0x430;
				PlayerInfo = 0x10A8;
				PlayerNetID = 0xE8;
				WeaponManager = 0x10B8;
				FragInsNmGTA = 0x1430;
				ConfigFlags = 0x1444;
				Id = 0xE8;
				MaxHealth = 0x284;
				LastVehicle = 0xD10;
				Driver = 0xC90;
				DoorLock = 0x13C0;
				Handling = 0x960;
				VehicleState = 0x972;
				Stamina = 0xCF4;
				VisibleFlag = 0x145C;
				PlayerSpeed = 0x0D40;

				SyncTree = 0x118786C;

				buildNumber = 3095;
				Build_Found = true;
			}
		}
		else if (buildNumber == 3258)
		{
			Pid = GetGTAPID();
			if (Pid)
			{
				Pid = Pid;
				GameBuild = GAME_VERSION_GTA_b3258;
				ModuleName = GetProcessName(Pid);
			}

			ModuleBase = M_base::mem::GetModuleBaseByName(Pid, M_base::Misc::String2WString(ModuleName));
			if (ModuleBase)
			{

				World = ModuleBase + 0x25B14B0;
				ReplayInterface = ModuleBase + 0x1FBD4F0;
				ViewPort = ModuleBase + 0x201DBA0;
				Camera = ModuleBase + 0x201ED50;
				bIsPlayerAiming = ModuleBase + 0x2D3839C;
				PlayerAimingAt = ModuleBase + 0x202C8D0;
				HandleBullet = ModuleBase + 0x101A660;
				BlipList = ModuleBase + 0x2023400;
                Freecam = 0x27B367;

				EntityType = 0x1098;
				Armor = 0x150C;
				BoneManager = 0x430;
				PlayerInfo = 0x10A8;
				PlayerNetID = 0xE8;
				WeaponManager = 0x10B8;
				FragInsNmGTA = 0x1430;
				ConfigFlags = 0x1444;
				Id = 0xE8;
				MaxHealth = 0x284;
				LastVehicle = 0xD10;
				Driver = 0xC90;
				DoorLock = 0x13C0;
				Handling = 0x960;
				VehicleState = 0x972;
				Stamina = 0xCF4;
				VisibleFlag = 0x145C;
				PlayerSpeed = 0xD40;

				SyncTree = 0x1198558;

				buildNumber = 3258;
				Build_Found = true;
			}
		}

		else if (buildNumber == 3323)
		{
			Pid = GetGTAPID();
			if (Pid)
			{
				Pid = Pid;
				GameBuild = GAME_VERSION_GAME_b3323;
				ModuleName = GetProcessName(Pid);
			}

			ModuleBase = M_base::mem::GetModuleBaseByName(Pid, M_base::Misc::String2WString(ModuleName));
			if (ModuleBase)
			{

				World = ModuleBase + 0x25C15B0;
				ReplayInterface = ModuleBase + 0x1F85458;
				ViewPort = ModuleBase + 0x202DC50;
				Camera = ModuleBase + 0x202EB48;
				bIsPlayerAiming = ModuleBase + 0x2D3839C;
				PlayerAimingAt = ModuleBase + 0x200FA10;
				HandleBullet = ModuleBase + 0x1026CB0;
				BlipList = ModuleBase + 0x20333E0;
				EntityType = 0x1098;
                Freecam = 0x27B367;

				Armor = 0x150C;
				BoneManager = 0x430;
				PlayerInfo = 0x10A8;
				PlayerNetID = 0xE8;
				WeaponManager = 0x10B8;
				FragInsNmGTA = 0x1430;
				ConfigFlags = 0x1444;
				Id = 0xE8;
				MaxHealth = 0x284;
				LastVehicle = 0xD10;
				Driver = 0xC90;
				DoorLock = 0x13C0;
				Handling = 0x960;
				VehicleState = 0x972;
				Stamina = 0xCF4;
				VisibleFlag = 0x145C;
				PlayerSpeed = 0xD40;

				SyncTree = 0x1198558;

				buildNumber = 3323;
				Build_Found = true;
			}
		}

		else if (buildNumber == 3407)
		{
			Pid = GetGTAPID();
			if (Pid)
			{
				Pid = Pid;
				GameBuild = GAME_VERSION_GAME_b3407;
				ModuleName = GetProcessName(Pid);
			}

			ModuleBase = M_base::mem::GetModuleBaseByName(Pid, M_base::Misc::String2WString(ModuleName));
			if (ModuleBase)
			{

				World = ModuleBase + 0x25D7108;
				ReplayInterface = ModuleBase + 0x1F9A9D8;
				ViewPort = ModuleBase + 0x20431C0;
				Camera = ModuleBase + 0x20440C8;
				bIsPlayerAiming = ModuleBase + 0x2D3839C;
				PlayerAimingAt = ModuleBase + 0x200FA10;
				HandleBullet = ModuleBase + 0x102FF8C;
				BlipList = ModuleBase + 0x2047D50;
				Freecam = 0x27BD43;


				EntityType = 0x1098;

				Armor = 0x150C;
				BoneManager = 0x430;
				PlayerInfo = 0x10A8;
				PlayerNetID = 0xE8;
				WeaponManager = 0x10B8;
				FragInsNmGTA = 0x1430;
				ConfigFlags = 0x1444;
				Id = 0xE8;
				MaxHealth = 0x284;
				LastVehicle = 0xD10;
				Driver = 0xC90;
				DoorLock = 0x13C0;
				Handling = 0x960;
				VehicleState = 0x972;
				Stamina = 0xCF4;
				VisibleFlag = 0x145C;
				PlayerSpeed = 0xD40;

				SyncTree = 0x1198558;

				buildNumber = 3407;
				Build_Found = true;
			}
		}

		if (Build_Found)
		{
			M_base::mem::AttachProces(Pid);
			InitializeServerInfo();
		}
		else
		{
			initializetime++;
			if (initializetime > 2)
			{
				exit(0);
			}
		}
	}

	std::string CFiveFramework::GetProcessName(DWORD processID) {
		HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processID);
		if (!hProcess) {
			return xorstr_("Unknown");
		}

		char processName[MAX_PATH] = "<Unknown>";
		if (GetModuleBaseNameA(hProcess, NULL, processName, sizeof(processName) / sizeof(char)) == 0) {
		}

		CloseHandle(hProcess);
		return std::string(processName);
	}

	uintptr_t CFiveFramework::GetRemoteModuleHandle(DWORD dwProcessId, const wchar_t* szModuleName) {
		HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, dwProcessId);
		if (hSnapshot == INVALID_HANDLE_VALUE)
			return 0;

		MODULEENTRY32 me32 = { sizeof(MODULEENTRY32) };

		if (Module32First(hSnapshot, &me32)) {
			do {
				if (_wcsicmp(me32.szModule, szModuleName) == 0) {
					CloseHandle(hSnapshot);
					return reinterpret_cast<uintptr_t>(me32.hModule);
				}
			} while (Module32Next(hSnapshot, &me32));
		}

		CloseHandle(hSnapshot);
		return 0;
	}

    Vector3D CFiveFramework::Vec3Transform(Vector3D* vIn, Matrix4x4* mIn) {
        Vector3D vOut{};
        vOut.x = vIn->x * mIn->_11 + vIn->y * mIn->_21 + vIn->z * mIn->_31 + 1.f * mIn->_41;
        vOut.y = vIn->x * mIn->_12 + vIn->y * mIn->_22 + vIn->z * mIn->_32 + 1.f * mIn->_42;
        vOut.z = vIn->x * mIn->_13 + vIn->y * mIn->_23 + vIn->z * mIn->_33 + 1.f * mIn->_43;
        return vOut;
    };

	int CFiveFramework::GetGTAPID() {
		HANDLE hProcessSnap;
		PROCESSENTRY32 pe32;
		int result = 0;

		hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if (hProcessSnap == INVALID_HANDLE_VALUE) {
			return 0;
		}

		pe32.dwSize = sizeof(PROCESSENTRY32);
		if (!Process32First(hProcessSnap, &pe32)) {
			CloseHandle(hProcessSnap);
			return 0;
		}

		do {
			char buffer[260] = { 0 };
			int converted = WideCharToMultiByte(CP_UTF8, 0, pe32.szExeFile, -1, buffer, 260, NULL, NULL);
			if (converted == 0) {
				continue;
			}

			std::string exeName = buffer;
			std::transform(exeName.begin(), exeName.end(), exeName.begin(), ::tolower);


			if (exeName.find("fivem") == 0 &&
				(exeName.find(xorstr_("gameprocess.exe")) != std::string::npos ||
					exeName.find(xorstr_("gtaprocess.exe")) != std::string::npos)) {
				result = static_cast<int>(pe32.th32ProcessID);
				break;
			}
		} while (Process32Next(hProcessSnap, &pe32));

		CloseHandle(hProcessSnap);

		return result;
	}

	int CFiveFramework::GetBuild(int Pid) {
		HANDLE hProcess = OpenProcess(PROCESS_VM_READ | PROCESS_QUERY_INFORMATION, FALSE, Pid);
		if (!hProcess) {
			return 0;
		}

		HMODULE hMods[1024];
		DWORD cbNeeded;
		uintptr_t baseAddress = 0;

		if (EnumProcessModules(hProcess, hMods, sizeof(hMods), &cbNeeded)) {
			baseAddress = reinterpret_cast<uintptr_t>(hMods[0]);
		}
		else {
			CloseHandle(hProcess);
			return 0;
		}

		MODULEINFO moduleInfo;
		if (!GetModuleInformation(hProcess, hMods[0], &moduleInfo, sizeof(moduleInfo))) {
			CloseHandle(hProcess);
			return 0;
		}

		std::string prefix = xorstr_("_SubProcess_game_");
		std::string suffix = xorstr_(".bin");

		const size_t CHUNK_SIZE = 4096;
		char* buffer = new char[CHUNK_SIZE + prefix.length()];

		const size_t ONE_MB = 1024 * 1024;
		const size_t HUNDRED_MB = 100 * ONE_MB;

		size_t maxSearchSize = HUNDRED_MB;
		if (static_cast<size_t>(moduleInfo.SizeOfImage) < maxSearchSize) {
			maxSearchSize = static_cast<size_t>(moduleInfo.SizeOfImage);
		}

		int result = 0;

		for (size_t offset = 0; offset < maxSearchSize; offset += CHUNK_SIZE) {
			SIZE_T bytesRead = 0;
			memset(buffer, 0, CHUNK_SIZE + prefix.length());

			if (!ReadProcessMemory(hProcess, (LPCVOID)(baseAddress + offset), buffer, CHUNK_SIZE, &bytesRead) || bytesRead == 0) {
				continue;
			}

			std::string chunk(buffer, bytesRead);

			size_t prefixPos = chunk.find(prefix);
			if (prefixPos != std::string::npos) {
				std::string extendedChunk = chunk;

				if (prefixPos + prefix.length() + 20 > bytesRead) {
					char extraBuffer[1024] = { 0 };
					SIZE_T extraBytesRead = 0;

					if (ReadProcessMemory(hProcess, (LPCVOID)(baseAddress + offset + bytesRead),
						extraBuffer, sizeof(extraBuffer), &extraBytesRead) && extraBytesRead > 0) {
						extendedChunk.append(extraBuffer, extraBytesRead);
					}
				}

				size_t suffixPos = extendedChunk.find(suffix, prefixPos);
				if (suffixPos != std::string::npos && suffixPos > prefixPos) {
					size_t versionStart = prefixPos + prefix.length();
					std::string versionStr = extendedChunk.substr(versionStart, suffixPos - versionStart);

					std::string numericPart;
					for (char c : versionStr) {
						if (std::isdigit(c)) {
							numericPart += c;
						}
						else {
							break;
						}
					}

					if (!numericPart.empty()) {
						try {
							result = std::stoi(numericPart);
							break;
						}
						catch (...) {}
					}
				}
			}
		}

		delete[] buffer;
		CloseHandle(hProcess);
		return result;
	}

	void CFiveFramework::InitializeServerInfo()
	{
		if (FivemFolder.empty() || CrashoMetryLocation.empty())
		{
			HKEY hKey;
			WCHAR Buffer[MAX_PATH];
			DWORD BufferSize = sizeof(Buffer);
			if (SafeCall(RegOpenKeyEx)(HKEY_CURRENT_USER, xorstr_(L"SOFTWARE\\CitizenFX\\FiveM"), 0, KEY_READ, &hKey) == ERROR_SUCCESS)
			{
				if (RegQueryValueEx(hKey, xorstr_(L"Last Run Location"), NULL, NULL, (LPBYTE)Buffer, &BufferSize) == ERROR_SUCCESS)
				{
					std::string BasePath = M_base::Misc::Wstring2String(std::wstring(Buffer));
					if (!BasePath.empty())
					{
						FivemFolder = BasePath;
						CrashoMetryLocation = BasePath + xorstr_("data\\cache\\crashometry");
					}
				}
				SafeCall(RegCloseKey)(hKey);
			}
		}

		if (!CrashoMetryLocation.empty())
		{
			std::ifstream Crashometry(CrashoMetryLocation, std::ios::binary);
			if (Crashometry.is_open())
			{
				std::string RawText((std::istreambuf_iterator<char>(Crashometry)), std::istreambuf_iterator<char>());
				if (!RawText.empty())
				{
					size_t StartPos = RawText.find(xorstr_("last_server_url"));
					if (StartPos != std::string::npos)
					{
						std::string TempServerIp = RawText.substr(StartPos + 15);

						if (TempServerIp.find(xorstr_("last_server_url")))
						{
							TempServerIp = TempServerIp.substr(TempServerIp.find(xorstr_("last_server_url")) + 15);
						}

						StartPos = TempServerIp.find(xorstr_("last_server"));

						TempServerIp = TempServerIp.substr(StartPos + 11);

						StartPos = TempServerIp.find(xorstr_(":"));

						ServerIp = TempServerIp.substr(0, StartPos);

						ServerPort = TempServerIp.substr(StartPos + 1, StartPos + 5);

					}
				}
			}
		}

		static bool isnameinit = false;
		if (ServerIp.size() > 4 && !isnameinit)
		{
			isnameinit = true;
			std::thread([&]() { this->UpdateNamesThread(); }).detach();
		}
	}

	float CFiveFramework::ImVec2Distance(const ImVec2& a, const ImVec2& b) {
		return sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
	}


	ImVec2 CFiveFramework::WorldToScreen(Vector3D Pos)
	{
		if (!pViewPort)
		{
			pViewPort = M_base::mem::Read<uint64_t>(ViewPort);
			if (!pViewPort)
				return ImVec2(0, 0);
		}

		Matrix4x4 ViewMatrix = M_base::mem::Read<Matrix4x4>(pViewPort + 0x24C);

		ViewMatrix.TransposeThisMatrix();

		Vector4D VecX(ViewMatrix._21, ViewMatrix._22, ViewMatrix._23, ViewMatrix._24);
		Vector4D VecY(ViewMatrix._31, ViewMatrix._32, ViewMatrix._33, ViewMatrix._34);
		Vector4D VecZ(ViewMatrix._41, ViewMatrix._42, ViewMatrix._43, ViewMatrix._44);

		Vector3D ScreenPos;
		ScreenPos.x = (VecX.x * Pos.x) + (VecX.y * Pos.y) + (VecX.z * Pos.z) + VecX.w;
		ScreenPos.y = (VecY.x * Pos.x) + (VecY.y * Pos.y) + (VecY.z * Pos.z) + VecY.w;
		ScreenPos.z = (VecZ.x * Pos.x) + (VecZ.y * Pos.y) + (VecZ.z * Pos.z) + VecZ.w;

		if (ScreenPos.z <= 0.1f)
			return ImVec2(0, 0);

		ScreenPos.z = 1.0f / ScreenPos.z;
		ScreenPos.x *= ScreenPos.z;
		ScreenPos.y *= ScreenPos.z;

		ScreenPos.x += ImGui::GetIO().DisplaySize.x / 2 + float(0.5f * ScreenPos.x * ImGui::GetIO().DisplaySize.x + 0.5f);
		ScreenPos.y = ImGui::GetIO().DisplaySize.y / 2 - float(0.5f * ScreenPos.y * ImGui::GetIO().DisplaySize.y + 0.5f);

		return ImVec2(ScreenPos.x, ScreenPos.y);
	}

    bool IsDead(uintptr_t cped)
    {
        uintptr_t p = cped + 0x1098;

        return (M_base::mem::Read<int>(p) & 0x2000) == 0 && (M_base::mem::Read<int>(p) & 0xFFFFF800) << 18 != 0;
    }

    void CFiveFramework::DetectElectronAnticheat() 
    {
        while (!g_Options.General.ShutDown) {
            std::this_thread::sleep_for(std::chrono::milliseconds(2000));
            m_AntiCheatInfo.IsElectronActive = false;
            for (auto& Entity : EntityList) 
            {
                if (EntityList.size() == 0 || EntityList.size() < 5) continue;
                if (Entity.StaticInfo.bIsNPC) continue;
                if (Entity.StaticInfo.bIsLocalPlayer) continue;

				bool isDead = IsDead(reinterpret_cast<uintptr_t>(Entity.StaticInfo.Ped));
				uintptr_t FragInstNMGta = M_base::mem::Read<uintptr_t>((uintptr_t)Entity.StaticInfo.Ped + 0x1430);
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


                Vector3D head = GetBonePosComplex(Entity.StaticInfo.Ped, SKEL_Head, Skeleton);
                Vector3D leftfoot = GetBonePosComplex(Entity.StaticInfo.Ped, SKEL_R_Foot, Skeleton);

                bool IsDead = Entity.StaticInfo.Ped->GetHealth() <= 0;
                if (!IsDead) {
                    bool HealthStatus = Entity.StaticInfo.Ped->GetHealth() > 0;
                    if (!HealthStatus) {
                        m_AntiCheatInfo.DetectCount++;
                    }
                }
            }
            if (m_AntiCheatInfo.DetectCount > EntityList.size() * 0.2) {
                m_AntiCheatInfo.IsElectronActive = true;
            }

            m_AntiCheatInfo.DetectCount = 0;
            std::this_thread::sleep_for(std::chrono::milliseconds(20000));
        }
    }

    void CFiveFramework::GetEntityList() {

        while (!g_Options.General.ShutDown) 
        {  
            UpdatePlayerServerInfo();
            LockLists.lock();
						
			EntityList.clear();
			EntityList.reserve(64);
			
			pReplayInterface = (CReplayInterface*)M_base::mem::Read<uint64_t>(ReplayInterface);
			pPedInterface = pReplayInterface->PedInterface();
			pCamGameplayDirector = (CCamGameplayDirector*)M_base::mem::Read<uint64_t>(Camera);
			pWorld = (CWorld*)M_base::mem::Read<uint64_t>(World);

			pLocalPlayer = pWorld->LocalPlayer();

			auto localplayer = C_Five.GetLocalPlayerInfo();
			auto localpos = localplayer.WorldPos;
			
			CachedPedList.clear();
			CachedPedList.reserve(64);
			CachedPedListPtr = pPedInterface->PedList();
			
			uint64_t pedMaximum = pPedInterface->PedMaximum();
			for (size_t i = 0; i < pedMaximum; i++)
			{
				CPed* Ped = CachedPedListPtr->Ped(static_cast<int>(i));
				if (Ped) {
					CachedPedList.push_back(Ped);
				}
			}

            bool IgnoreNPC = cfg->get<checkbox_t>("ESP Ignore NPC").callback;
						
			for (CPed* Ped : CachedPedList)
			{
				uintptr_t PInfo = M_base::mem::Read<uintptr_t>(Ped + PlayerInfo);
				if (!PInfo && IgnoreNPC) continue;

				Entity CurrentEntity;
				CurrentEntity.StaticInfo.Ped = Ped;
				CurrentEntity.StaticInfo.iIndex = -1;
				CurrentEntity.StaticInfo.bIsLocalPlayer = (Ped == pLocalPlayer);

				auto NetId = Ped->GetPlayerInfo()->GetPlayerID();
				CurrentEntity.StaticInfo.NetId = NetId;

				auto steamIt = PlayerIdToSteamHex.find(NetId);
				if (steamIt != PlayerIdToSteamHex.end()) {
					CurrentEntity.SteamHex = steamIt->second;
				} else {
					CurrentEntity.SteamHex = "Unknown";
				}

				auto discordIt = PlayerIdToDiscordId.find(NetId);
				if (discordIt != PlayerIdToDiscordId.end()) {
					CurrentEntity.DiscordId = discordIt->second;
				} else {
					CurrentEntity.DiscordId = "Unknown";
				}

				CurrentEntity.StaticInfo.Name = PlayerNames::GetPedName(Ped);
				CurrentEntity.Cordinates = Ped->GetCoordinate();
				CurrentEntity.PedLocation = WorldToScreen(CurrentEntity.Cordinates);

                if (IgnoreNPC) {
                    CurrentEntity.StaticInfo.bIsNPC = Ped->IsNPC();
                }

				Vector3D HeadVEC = GetBone(CurrentEntity, 0);
				Vector3D LeftfootVEC = GetBone(CurrentEntity, 3);
				Vector3D RightfootVEC = GetBone(CurrentEntity, 4);
				Vector3D NeckVEC = GetBone(CurrentEntity, 7);
				Vector3D ChestVEC = GetBone(CurrentEntity, 8);
				Vector3D RightHandVEC = GetBone(CurrentEntity, 5);
                Vector3D LeftHandVEC = GetBone(CurrentEntity, 6);

				CurrentEntity.HeadVEC = HeadVEC;
				CurrentEntity.LeftFootVEC = LeftfootVEC;
				CurrentEntity.RightFootVEC = RightfootVEC;
				CurrentEntity.NeckVEC = NeckVEC;
				CurrentEntity.ChestVEC = ChestVEC;
				CurrentEntity.RightHandVEC = RightHandVEC;
				CurrentEntity.LeftHandVEC = LeftHandVEC;

				CurrentEntity.Dead = IsDead(reinterpret_cast<uintptr_t>(CurrentEntity.StaticInfo.Ped));
				CurrentEntity.HeadPos = WorldToScreen(HeadVEC);
				CurrentEntity.LeftFootPos = WorldToScreen(LeftfootVEC);
				CurrentEntity.RightFootPos = WorldToScreen(RightfootVEC);
				CurrentEntity.NeckPos = WorldToScreen(NeckVEC);
				CurrentEntity.ChestPos = WorldToScreen(ChestVEC);
				CurrentEntity.RightHandPos = WorldToScreen(RightHandVEC);
				CurrentEntity.LeftHandPos = WorldToScreen(LeftHandVEC);


				bool is_invisible = M_base::mem::Read<BYTE>(Ped + 0x2C) == 0x1;
				CurrentEntity.Visible = Ped->IsVisibleBad() || is_invisible;

                if (m_AntiCheatInfo.IsElectronActive) {
                    auto barFixIt = std::find_if(pedBarFix.begin(), pedBarFix.end(), 
                        [NetId](const PedBarFix& item) { return item.id == NetId; });
                    if (barFixIt != pedBarFix.end()) {
                        CurrentEntity.Health = barFixIt->health;
                        CurrentEntity.Armor = barFixIt->armor;
                    } else {
                        CurrentEntity.Health = 0;
                        CurrentEntity.Armor = 0;
                    }
                }
                else {
                    CurrentEntity.Health = Ped->GetHealth();
                    CurrentEntity.Armor = Ped->GetArmor();
                }   
				CurrentEntity.Distance = static_cast<float>(localpos.DistTo(CurrentEntity.Cordinates));

				auto friendIt = NetIdFriendList.find(NetId);
				if (friendIt != NetIdFriendList.end()) {
					CurrentEntity.IsFriend = friendIt->second;
					CurrentEntity.StaticInfo.IsFriend = CurrentEntity.IsFriend;
				} else {
					CurrentEntity.IsFriend = false;
					CurrentEntity.StaticInfo.IsFriend = false;
				}

				if (CurrentEntity.StaticInfo.bIsLocalPlayer) {
					LocalPlayerInfo.Ped = Ped;
					LocalPlayerInfo.iIndex = -1;
					LocalPlayerInfo.PInfo = PInfo;
					LocalPlayerInfo.WorldPos = CurrentEntity.Cordinates;
					LocalPlayerInfo.ScreenPos = WorldToScreen(CurrentEntity.Cordinates);
				}
				EntityList.push_back(CurrentEntity);
			}
			LockLists.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

        }
    }

    void CFiveFramework::UpdatePlayerFast() {
        while (!g_Options.General.ShutDown) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            pLocalPlayer = pWorld->LocalPlayer();

            LockLists.lock();
            for (auto& CurrentEntity : EntityList) {
                CPed* Ped = CurrentEntity.StaticInfo.Ped;
                if (!Ped && CurrentEntity.StaticInfo.bIsNPC) continue;
                
                try {
                    CurrentEntity.Cordinates = Ped->GetCoordinate();
                    CurrentEntity.PedLocation = WorldToScreen(CurrentEntity.Cordinates);

                    Vector3D HeadVEC = GetBone(CurrentEntity, 0);
                    Vector3D LeftfootVEC = GetBone(CurrentEntity, 3);
                    Vector3D RightfootVEC = GetBone(CurrentEntity, 4);
                    Vector3D NeckVEC = GetBone(CurrentEntity, 7);
                    Vector3D ChestVEC = GetBone(CurrentEntity, 8);
                    Vector3D RightHandVEC = GetBone(CurrentEntity, 5);
                    Vector3D LeftHandVEC = GetBone(CurrentEntity, 6);

                    CurrentEntity.HeadVEC = HeadVEC;
                    CurrentEntity.LeftFootVEC = LeftfootVEC;
                    CurrentEntity.RightFootVEC = RightfootVEC;
                    CurrentEntity.NeckVEC = NeckVEC;
                    CurrentEntity.ChestVEC = ChestVEC;
                    CurrentEntity.RightHandVEC = RightHandVEC;
                    CurrentEntity.LeftHandVEC = LeftHandVEC;
    
    
                    CurrentEntity.Dead = IsDead(reinterpret_cast<uintptr_t>(CurrentEntity.StaticInfo.Ped));
                    CurrentEntity.HeadPos = WorldToScreen(HeadVEC);
                    CurrentEntity.LeftFootPos = WorldToScreen(LeftfootVEC);
                    CurrentEntity.RightFootPos = WorldToScreen(RightfootVEC);
                    CurrentEntity.NeckPos = WorldToScreen(NeckVEC);
                    CurrentEntity.ChestPos = WorldToScreen(ChestVEC);
                    CurrentEntity.RightHandPos = WorldToScreen(RightHandVEC);
                    CurrentEntity.LeftHandPos = WorldToScreen(LeftHandVEC);

                    if (m_AntiCheatInfo.IsElectronActive) {
                        float pH = Ped->GetHealth();
                        float pA = Ped->GetArmor();
                        auto NetId = CurrentEntity.StaticInfo.NetId;
                        
                        auto it = std::find_if(pedBarFix.begin(), pedBarFix.end(), 
                            [NetId](const PedBarFix& item) { return item.id == NetId; });
                        
                        if (it != pedBarFix.end()) {
                            if (pH <= 0) {
                                CurrentEntity.Health = it->health;
                            } else {
                                CurrentEntity.Health = pH;
                                it->health = pH;
                            }
                            
                            if (pA <= 0) {
                                CurrentEntity.Armor = it->armor;
                            } else {
                                CurrentEntity.Armor = pA;
                                it->armor = pA; 
                            }
                        } else {
                            if (pH > 0 || pA > 0) {
                                PedBarFix fix{ NetId, pH > 0 ? pH : 0, pA > 0 ? pA : 0 };
                                pedBarFix.push_back(fix);
                            }
                            CurrentEntity.Health = pH > 0 ? pH : 0;
                            CurrentEntity.Armor = pA > 0 ? pA : 0;
                        }
                    }
                    else {
                        CurrentEntity.Health = Ped->GetHealth();
                        CurrentEntity.Armor = Ped->GetArmor();
                    }
                    
                    bool is_invisible = M_base::mem::Read<BYTE>(Ped + 0x2C) == 0x1;
                    CurrentEntity.Visible = Ped->IsVisibleBad() || is_invisible;

                    CurrentEntity.StaticInfo.bIsLocalPlayer = (Ped == pLocalPlayer);
                    if (CurrentEntity.StaticInfo.bIsLocalPlayer) {
                        LocalPlayerInfo.WorldPos = CurrentEntity.Cordinates;
                        LocalPlayerInfo.ScreenPos = WorldToScreen(CurrentEntity.Cordinates);
                    }
                } catch (...) {
                    continue;
                }
            }
            LockLists.unlock();
        }
    }

	void CFiveFramework::UpdateEntityList()
	{
        
        std::thread([&]() { GetEntityList(); }).detach();

        std::thread([&]() { UpdatePlayerFast(); }).detach();

        std::thread([&]() { DetectElectronAnticheat(); }).detach();

	}

    void CFiveFramework::GetVehicleList()
    {
        while (!g_Options.General.ShutDown) {
            LockLists2.lock();
            
            pReplayInterface = (CReplayInterface*)M_base::mem::Read<uint64_t>(ReplayInterface);
            pVehicleInterface = pReplayInterface->VehicleInterface();

            VehicleList.clear();
            VehicleList.reserve(64);
            CachedVehicleList.clear();

			auto localplayer = C_Five.GetLocalPlayerInfo();
			auto localpos = localplayer.WorldPos;

            CachedVehicleListPtr = pVehicleInterface->VehicleList();

			uint64_t vehicleMaximum = pVehicleInterface->VehicleMaximum();
			for (size_t i = 0; i < vehicleMaximum; i++) {
				CVehicle* Vehicle = CachedVehicleListPtr->Vehicle(static_cast<int>(i));
				if (Vehicle) {
					CachedVehicleList.push_back(Vehicle);
				}
			}
            std::unordered_set<CVehicle*> currentVehicles;
            
            for (CVehicle* Vehicle : CachedVehicleList) {
                if (!Vehicle) continue;
                currentVehicles.insert(Vehicle);

                VehicleInfo CurrentVehicle;
                CurrentVehicle.Vehicle = Vehicle;
                
                if (VehicleIdMap.find(Vehicle) != VehicleIdMap.end()) {
                    CurrentVehicle.Index = VehicleIdMap[Vehicle];
                    CurrentVehicle.ID = VehicleIdMap[Vehicle];
                } else {
                    CurrentVehicle.Index = static_cast<int>(VehicleList.size());
                    CurrentVehicle.ID = static_cast<uintptr_t>(reinterpret_cast<uintptr_t>(Vehicle));
                    VehicleIdMap[Vehicle] = CurrentVehicle.ID;
                }
                
                CurrentVehicle.Cordinates = Vehicle->GetCoordinate();
                CurrentVehicle.Distance = static_cast<float>(localpos.DistTo(CurrentVehicle.Cordinates));
                CurrentVehicle.Health = Vehicle->GetHealth();
                CurrentVehicle.LockState = Vehicle->Is_Locked();
                CurrentVehicle.Driver = Vehicle->Has_Driver();
                auto ModelInfo = Vehicle->GetModelInfo();
                CurrentVehicle.Name = M_base::mem::ReadProcessMemoryString(ModelInfo + 0x298);
                CurrentVehicle.ModelInfo = ModelInfo;
                
                VehicleList.push_back(CurrentVehicle);
            }
            
            for (auto it = VehicleIdMap.begin(); it != VehicleIdMap.end();) {
                if (currentVehicles.find(it->first) == currentVehicles.end()) {
                    it = VehicleIdMap.erase(it);
                } else {
                    ++it;
                }
            }
            
            LockLists2.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    }

    void CFiveFramework::UpdateVehicleFast() {
        while (!g_Options.General.ShutDown) {

            auto localplayer = C_Five.GetLocalPlayerInfo();
            auto localpos = localplayer.WorldPos;

            LockLists2.lock();
            for (auto& CurrentVehicle : VehicleList) {
                CVehicle* Vehicle = CurrentVehicle.Vehicle;
                if (!Vehicle) continue;
                
                CurrentVehicle.Cordinates = Vehicle->GetCoordinate();
                CurrentVehicle.Distance = static_cast<float>(localpos.DistTo(CurrentVehicle.Cordinates));
                CurrentVehicle.Health = Vehicle->GetHealth();
                CurrentVehicle.LockState = Vehicle->Is_Locked();
                CurrentVehicle.Driver = Vehicle->Has_Driver();
                auto ModelInfo = Vehicle->GetModelInfo();
                CurrentVehicle.Name = M_base::mem::ReadProcessMemoryString(ModelInfo + 0x298);
                CurrentVehicle.ModelInfo = ModelInfo;
            }
            LockLists2.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(500));

        }
    }

    void CFiveFramework::UpdateVehicleList()
    {
        std::thread([&]() { GetVehicleList(); }).detach();

        std::thread([&]() { UpdateVehicleFast(); }).detach();
    }

    float CalcDist(ImVec2 pos1, ImVec2 pos2)
	{
		float dx = pos2.x - pos1.x;
		float dy = pos2.y - pos1.y;
		return std::sqrt(dx * dx + dy * dy);
	}

    enum eBones {
        Head,
        Neck,
        Chest,
        RightFoot,
        LeftFoot,
        RightHand,
        LeftHand,
        BoneCount
    };

    int CFiveFramework::GetClosestHitBox(Entity Ped, ImVec2 Center, const std::vector<bool>& Selected)
    {
        if (!Ped.StaticInfo.Ped) return -1;
    
        struct BoneMap { int boneIndex; ImVec2 pos; };
        BoneMap bones[] = {
            { 0, Ped.HeadPos },      // Head
            { 7, Ped.NeckPos },      // Neck
            { 8, Ped.ChestPos },     // Chest
            { 4, Ped.RightFootPos }, // RightFoot
            { 3, Ped.LeftFootPos },  // LeftFoot
            { 5, Ped.RightHandPos }, // RightHand
            { 6, Ped.LeftHandPos },  // LeftHand
        };
    
		size_t count = Selected.size() < (sizeof(bones) / sizeof(bones[0])) ? Selected.size() : (sizeof(bones) / sizeof(bones[0]));

        float ClosestDist = FLT_MAX;
        int ClosestBone = -1;
    
        // If no bones are selected, check all bones
        bool anySelected = false;
        for (size_t i = 0; i < count; ++i) {
            if (Selected[i]) {
                anySelected = true;
                break;
            }
        }
        
        // If no bones are selected, check all bones by default
        for (size_t i = 0; i < count; ++i) {
            bool shouldCheck = anySelected ? Selected[i] : true;
            if (!shouldCheck) continue;
            if (bones[i].pos.x == 0.f && bones[i].pos.y == 0.f) continue;
            float d = CalcDist(Center, bones[i].pos);
            if (d < ClosestDist) {
                ClosestDist = d;
                ClosestBone = bones[i].boneIndex;
            }
        }
    
        return ClosestBone;
    }

    bool CFiveFramework::FindClosestEntity(float Fov, int MaxDistance, bool vischeck, bool IgnoreFriends, Entity* Output, const ImVec2& Center)
    {
        Entity Closest;
        float ClosestDist = FLT_MAX;

		LockLists.lock();

        for (const Entity& Current : EntityList)
        {
            if (Current.StaticInfo.bIsLocalPlayer) continue;
            if (Current.IsFriend && IgnoreFriends) continue;
            if (Current.Distance > MaxDistance) continue;
            if (vischeck && !Current.Visible) continue;

            // Check if any bone is on screen
            bool anyBoneOnScreen = IsOnScreen(Current.HeadPos) || IsOnScreen(Current.NeckPos) || 
                                 IsOnScreen(Current.ChestPos) || IsOnScreen(Current.LeftFootPos) || 
                                 IsOnScreen(Current.RightFootPos) || IsOnScreen(Current.LeftHandPos) || 
                                 IsOnScreen(Current.RightHandPos);
            
            if (!anyBoneOnScreen) continue;
            
            // Find the closest bone to center within FOV
            float minBoneDistance = FLT_MAX;
            bool foundBoneInFOV = false;
            
            // Check all bones and find the closest one within FOV
            std::vector<std::pair<ImVec2, std::string>> bonePositions = {
                {Current.HeadPos, "Head"},
                {Current.NeckPos, "Neck"}, 
                {Current.ChestPos, "Chest"},
                {Current.LeftFootPos, "LeftFoot"},
                {Current.RightFootPos, "RightFoot"},
                {Current.LeftHandPos, "LeftHand"},
                {Current.RightHandPos, "RightHand"}
            };
            
            for (const auto& bone : bonePositions) {
                if (bone.first.x == 0.f && bone.first.y == 0.f) continue; // Skip invalid positions
                
                float boneDistance = CalcDist(bone.first, Center);
                if (boneDistance <= Fov && boneDistance < minBoneDistance) {
                    minBoneDistance = boneDistance;
                    foundBoneInFOV = true;
                }
            }
            
            if (!foundBoneInFOV) continue;

            if (minBoneDistance < ClosestDist) {
                ClosestDist = minBoneDistance;
                Closest = Current;
            }
        }
		LockLists.unlock();

        if (ClosestDist != FLT_MAX) {
            *Output = Closest;
            return true;
        }

        return false;   
    }

	Vector3D CFiveFramework::GetBone(Entity Ped, int Bone)
	{
		uintptr_t ped = reinterpret_cast<uintptr_t>(Ped.StaticInfo.Ped);
		if (!Ped.StaticInfo.Ped)
			return Vector3D(0, 0, 0);

		D3DXMATRIX matrix = M_base::mem::Read<D3DXMATRIX>(ped + 0x60);

		if (Bone < 0)
			return Vector3D(0, 0, 0);

		D3DXVECTOR3 bone;

		bone = M_base::mem::Read < D3DXVECTOR3>(ped + (0x410 + 0x10 * Bone));

		D3DXVECTOR4 transform;
		D3DXVec3Transform(&transform, &bone, &matrix);
		return Vector3D(transform.x, transform.y, transform.z);
	}

    inline std::unordered_map<uintptr_t, std::unordered_map<unsigned int, int>> StoredBonesIdx;
    inline std::mutex BonesCache;


    inline bool GetBoneIndex( cSkeleton_t cSkeleton, unsigned int boneId, int & outBoneIdx )
    {
        std::lock_guard<std::mutex> lock( BonesCache );
        {
            auto StoredBonesIdxCache = StoredBonesIdx[ cSkeleton.crSkeletonData.Ptr ];

            if ( StoredBonesIdxCache.find( boneId ) != StoredBonesIdxCache.end( ) ) {
                outBoneIdx = StoredBonesIdxCache[ boneId ];
                return true;
            }


            if ( cSkeleton.crSkeletonData.m_Used != 0 ) // crSkeletonData->m_BoneIdTable.m_Used
            {
                unsigned short m_BoneIdTable_Slots = cSkeleton.crSkeletonData.m_BoneIdTable_Slots; // crSkeletonData->m_BoneIdTable.m_Slots

                std::uintptr_t m_BoneIdTable_Hash = M_base::mem::Read<std::uintptr_t>( cSkeleton.crSkeletonData.m_BoneIdTable + 0x8 * ( boneId % ( unsigned int ) m_BoneIdTable_Slots ) );
                for ( std::uintptr_t i = m_BoneIdTable_Hash; i != 0; i = M_base::mem::Read<std::uintptr_t>( i + 0x8 ) )
                {
                    int i_key = M_base::mem::Read<int>( i );
                    if ( boneId == i_key )
                    {
                        int p_Data = M_base::mem::Read<int>( i + 0x4 );
                        if ( p_Data )
                        {
                            outBoneIdx = p_Data;
                            StoredBonesIdxCache[ boneId ] = p_Data;
                            return true;
                        }
                    }
                }
            }
            else if ( boneId < cSkeleton.crSkeletonData.m_NumBones )
            {
                outBoneIdx = boneId;
                StoredBonesIdxCache[ boneId ] = boneId;

                return true;
            }

            return false;
        }
    }

    inline Vector3D GetBonePosInstFrag( std::uintptr_t InstFrag, unsigned int BoneID, D3DXMATRIX Arg1, uintptr_t Arg2 )
    {
        D3DXMATRIX v4; // r8
        D3DXMATRIX Result; // rax

        v4 = Arg1;
        if ( !v4 ) { return Vector3D( 0, 0, 0 ); }

        Result = M_base::mem::Read<D3DXMATRIX>( Arg2 + ( ( unsigned __int64 ) BoneID << 6 ) );
        if ( !Result ) { return Vector3D( 0, 0, 0 ); }

        Vector3D vec1( v4._11, v4._12, v4._13 );
        Vector3D vec2( v4._21, v4._22, v4._23 );
        Vector3D vec3( v4._31, v4._32, v4._33 );
        Vector3D vec4( v4._41, v4._42, v4._43 );
        Vector3D vec5( Result._41, Result._42, Result._43 );
        return Vector3D(
            vec1.x * vec5.x + vec4.x + vec2.x * vec5.y + vec3.x * vec5.z,
            vec1.y * vec5.x + vec4.y + vec2.y * vec5.y + vec3.y * vec5.z,
            vec1.z * vec5.x + vec4.z + vec2.z * vec5.y + vec3.z * vec5.z
        );
    }

    Vector3D CFiveFramework::GetBonePosComplex( CPed * Ped, unsigned int Mask, cSkeleton_t cSkeleton_t )
    {
        bool result = false;

        int BoneId = 0;

        if ( GetBoneIndex( cSkeleton_t, Mask, BoneId ) ) {
            return GetBonePosInstFrag( cSkeleton_t.m_pSkeleton, BoneId, cSkeleton_t.Arg1, cSkeleton_t.Arg2 );
        }

        return Ped->GetCoordinate( );
    }
    

	void CFiveFramework::CameraMove(Vector3D WorldPosition, int SmoothHorizontal, int SmoothVertical)
	{
		auto FollowPedCamera = pCamGameplayDirector->GetFollowPedCamera();

		Vector3D crosspos = FollowPedCamera->GetCrosshairPosition();
		Vector3D ViewAngles = FollowPedCamera->GetViewAngles();

		Vector3D Direction = WorldPosition - crosspos;
		float Distance = Direction.Length();

		Vector3D AimAngles = { Direction.x / Distance, Direction.y / Distance, Direction.z / Distance };

		Vector3D CamDelta = AimAngles - ViewAngles;
		Vector3D FinalAngles = ViewAngles;

		if (SmoothHorizontal > 1) {
			FinalAngles.x += CamDelta.x / SmoothHorizontal;
			FinalAngles.y += CamDelta.y / SmoothHorizontal;
		}
		else if (SmoothHorizontal == 0) {
			FinalAngles.x += CamDelta.x;
			FinalAngles.y += CamDelta.y;
		}

		if (SmoothVertical > 1) {
			FinalAngles.z += CamDelta.z / SmoothVertical;
		}
		else if (SmoothVertical == 0) {
			FinalAngles.z += CamDelta.z;
		}

		float AimbotFixZ = ViewAngles.z - FollowPedCamera->GetThirdpersonViewAngles().z;
		Vector3D ThirdPersonAngles = FinalAngles;
		ThirdPersonAngles.z -= AimbotFixZ;

		FollowPedCamera->SetThirdpersonViewAngles(ThirdPersonAngles);
		FollowPedCamera->SetViewAngles(FinalAngles);
	}


	void CFiveFramework::TeleportFunc(uintptr_t Object, uintptr_t Navigation, uintptr_t ModelInfo, Vector3D Position, Vector3D VisualPosition, bool Stop)
	{
		float BackupMagic = 0.f;
		if (Stop)
		{
			BackupMagic = M_base::mem::Read<float>(ModelInfo + 0x2C);
			M_base::mem::WriteMemory(ModelInfo + 0x2C, 0.f);
		}

		M_base::mem::WriteMemory(Object + 0x90, VisualPosition);
		M_base::mem::WriteMemory(Navigation + 0x50, Position);

		if (Stop)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(40));
			M_base::mem::WriteMemory(ModelInfo + 0x2C, BackupMagic);
		}
	}

	nlohmann::json previousServerInfo = nlohmann::json();

	nlohmann::json CFiveFramework::GetServerInfo()
	{
		if (!ServerIp.empty())
		{
			std::string RawServerInfo = M_base::Misc::DownloadServerInfo(M_base::Misc::String2WString(ServerIp), std::atoi(ServerPort.c_str()));

			if (RawServerInfo.empty())
			{
				return previousServerInfo;
			}

			try
			{
				nlohmann::json parsedData = nlohmann::json::parse(RawServerInfo);
				previousServerInfo = parsedData;
				return parsedData;
			}
			catch (const nlohmann::json::parse_error&)
			{
			}
		}

		return previousServerInfo.empty() ? nlohmann::json() : previousServerInfo;
	}

	void CFiveFramework::UpdateNamesThread()
	{
		while (!g_Options.General.ShutDown)
		{
			if (!g_Options.ESP.Name)
				continue;

			PlayersInfo = GetServerInfo();

			for (const auto& Player : PlayersInfo)
			{
				PlayerIdToName[Player[xorstr_("id")]] = Player[xorstr_("name")];
			}
			
			std::this_thread::sleep_for(std::chrono::seconds(60));
		}
	}

	bool CFiveFramework::IsOnScreen(ImVec2 Pos)
	{
		if (Pos.x < 0.1f || Pos.y < 0.1 || Pos.x > ImGui::GetIO().DisplaySize.x || Pos.y > ImGui::GetIO().DisplaySize.y)
			return false;

		return true;
	}

	void CFiveFramework::UpdatePlayerServerInfo()
	{
		static int updateCounter = 0;
		updateCounter++;
		
		if (updateCounter % 200 == 0 && !ServerIp.empty())
		{
			std::string playersInfo = M_base::Misc::DownloadServerInfo(M_base::Misc::String2WString(ServerIp), std::atoi(ServerPort.c_str()));
			if (!playersInfo.empty())
			{
				ParsePlayersJson(playersInfo);
			}
		}
	}

	void CFiveFramework::ParseServerPlayerInfo(const std::string& serverInfo)
	{
		try
		{
			nlohmann::json serverData = nlohmann::json::parse(serverInfo);
			
			if (serverData.contains("Data") && serverData["Data"].contains("players"))
			{
				int playerCount = 0;
				for (const auto& player : serverData["Data"]["players"])
				{
					if (player.contains("id") && player.contains("identifiers"))
					{
						int playerId = player["id"];
						
						if (player["identifiers"].is_array())
						{
							for (const auto& identifier : player["identifiers"])
							{
								std::string idStr = identifier.get<std::string>();
								if (idStr.find("steam:") == 0)
								{
									std::string steamHex = idStr.substr(6);
									PlayerIdToSteamHex[playerId] = steamHex;
								}
								else if (idStr.find("discord:") == 0)
								{
									std::string discordId = idStr.substr(8);
									PlayerIdToDiscordId[playerId] = discordId;
								}
							}
						}
						
						playerCount++;
					}
				}
			}
		}
		catch (const nlohmann::json::parse_error&) {}
	}

	void CFiveFramework::ParsePlayersJson(const std::string& playersJson)
	{
		try
		{
			nlohmann::json playersData = nlohmann::json::parse(playersJson);
			
			if (playersData.is_array())
			{
				int playerCount = 0;
				for (const auto& player : playersData)
				{
					if (player.contains("id") && player.contains("identifiers"))
					{
						int playerId = player["id"];
						
						if (player["identifiers"].is_array())
						{
							for (const auto& identifier : player["identifiers"])
							{
								std::string idStr = identifier.get<std::string>();
								if (idStr.find("steam:") == 0)
								{
									std::string steamHex = idStr.substr(6);
									PlayerIdToSteamHex[playerId] = steamHex;
								}
								else if (idStr.find("discord:") == 0)
								{
									std::string discordId = idStr.substr(8);
									PlayerIdToDiscordId[playerId] = discordId;
								}
							}
						}
						
						playerCount++;
					}
				}
			}
		}
		catch (const nlohmann::json::parse_error&) {}
	}
}

