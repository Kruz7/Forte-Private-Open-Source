#pragma once
#include <cstdint>

#include "Classes.hpp"

#include <Utils/FrameWork.hpp>
#include <mutex>

namespace Cheat
{
	enum eGAME_VERSION
	{
		GAME_VERSION_GAME_b2944,
		GAME_VERSION_GTA_b2944,
		GAME_VERSION_GAME_b3095,
		GAME_VERSION_GTA_b3095,
		GAME_VERSION_GAME_b3258,
		GAME_VERSION_GTA_b3258,
		GAME_VERSION_GAME_b3323,
		GAME_VERSION_GTA_b3323,
		GAME_VERSION_GAME_b3407,
		GAME_VERSION_GTA_b3407,
	};

	struct PedStaticInfo
	{
		CPed* Ped;
		int iIndex;
		int NetId;
		bool bIsLocalPlayer;
		bool bIsNPC;
		std::string Name;
		uint64_t crSkeletonData;
		std::unordered_map<unsigned int, unsigned int> MaskToBoneId;

		bool IsFriend = false;

	};

	struct Entity
	{
		PedStaticInfo StaticInfo;

		Vector3D Cordinates;
		bool Visible;
		ImVec2 PedLocation;
		ImVec2 HeadPos;
		ImVec2 LeftFootPos;
		ImVec2 RightFootPos;
		ImVec2 NeckPos;
		ImVec2 ChestPos;
		ImVec2 RightHandPos;
		ImVec2 LeftHandPos;


		Vector3D HeadVEC;
		Vector3D LeftFootVEC;
		Vector3D RightFootVEC;
		Vector3D NeckVEC;
		Vector3D ChestVEC;
		Vector3D RightHandVEC;
		Vector3D LeftHandVEC;


		float Health;
		int MaxHealth;

		int Distance;
		
		float Armor = 0;

		bool IsFriend = false;
		std::string SteamHex = "";
		std::string DiscordId = "";

		bool Dead = false;
		std::vector<std::pair<Vector3D, Vector3D>> Bones;

	};

	struct OFFSET {
		CReplayInterface* pReplayInterface;
		CPedInterface* pPedInterface;
		CCamGameplayDirector* pCamGameplayDirector;
		CWorld* pWorld;
		CPed* pLocalPlayer;
	};

	struct LocalPEDInfo
	{
		CPed* Ped;
		int iIndex;
		ImVec2 ScreenPos;
		Vector3D WorldPos;
		int WeaponDamage;
		uintptr_t PInfo;
	};

struct VehicleInfo
{
	CVehicle* Vehicle;
	std::string Name;
	uint64_t ModelInfo;
	int Index = -1;
	Vector3D Cordinates;
	int Distance;
	float Health;
	bool LockState;
	bool Driver;
	int ID = -1;
};

struct cSkeleton_t {

    std::unordered_map<unsigned int, int> StoredBonesIdx;

    struct crSkeletonData_t {
        uintptr_t Ptr, m_BoneIdTable;
        unsigned int m_Used; // crSkeletonData->m_BoneIdTable.m_Used
        unsigned int m_NumBones; // crSkeletonData->m_NumBones
        unsigned short m_BoneIdTable_Slots;
    } crSkeletonData;

    uintptr_t m_pSkeleton, Arg2;
    D3DXMATRIX Arg1;
};

	class CFiveFramework
	{
	public:
		struct AntiCheatInfo_t {
			int DetectCount;
			int IsElectronActive;
		};

		OFFSET Cache;

		int GetGTAPID();
		void Initialize();
		std::string GetProcessName(DWORD processID);
		uintptr_t GetRemoteModuleHandle(DWORD dwProcessId, const wchar_t* szModuleName);
		Vector3D Vec3Transform(Vector3D* vIn, Matrix4x4* mIn);
		int GetBuild(int Pid);
		int GetBuild2(int Pid);

		void InitializeServerInfo();

		float ImVec2Distance(const ImVec2& a, const ImVec2& b);

		AntiCheatInfo_t GetAntiCheatData() { return m_AntiCheatInfo; }
		DWORD GetPid() { return Pid; }
		uint64_t GetModuleBase() { return ModuleBase; };
		std::string GetModuleName() { return ModuleName; };
		std::vector<Entity>& GetEntitiyList() {
			return EntityList;
		}
		std::vector<VehicleInfo>& GetVehicleLists() {
			return VehicleList;
		}
		ImVec2 WorldToScreen(Vector3D Pos);
		void GetEntityList();
		void UpdateEntityList();
		void UpdatePlayerMisc();
		void UpdatePlayerFast();

		void DetectElectronAnticheat();

		void GetVehicleList();
		void UpdateVehicleList();
		void UpdateVehicleFast();

		LocalPEDInfo GetLocalPlayerInfo() { return LocalPlayerInfo; }
        int GetClosestHitBox(Entity Ped, ImVec2 Center, const std::vector<bool>& Selected);
		bool FindClosestEntity(float Fov, int MaxDistance, bool vischeck, bool IgnoreFriends, Entity* Output, const ImVec2& Center);
		Vector3D GetBone(Entity Ped, int Bone);
		bool GetPedBoneIndex(Entity Ped, unsigned int Mask, unsigned int& newIdx);
		uint64_t GetHandleBullet() { return HandleBullet; }
		uint64_t GetCamera() { return Camera; }
		uint64_t GetBlipListAddress() { return BlipList; }
		uint64_t GetFreecam() { return Freecam; }


		Vector3D GetBonePosComplex(CPed* Ped, unsigned int Mask, cSkeleton_t cSkeleton_t);

		void CameraMove(Vector3D WorldPosition, int SmoothHorizontal, int SmoothVertical);
		void TeleportFunc(uintptr_t Object, uintptr_t Navigation, uintptr_t ModelInfo, Vector3D Position, Vector3D VisualPosition, bool Stop);
		void UpdateNamesThread();
		bool CheckServerInfo();
		nlohmann::json GetServerInfo();
		bool IsOnScreen(ImVec2 Pos);
		CCamGameplayDirector* GetCamGameplayDirector() { return pCamGameplayDirector; }
		void UpdatePlayerServerInfo();
		void ParseServerPlayerInfo(const std::string& serverInfo);
		void ParsePlayersJson(const std::string& playersJson);


		uint64_t World;
		uint64_t ReplayInterface;
		uint64_t ViewPort;
		uint64_t Camera;
		uint64_t bIsPlayerAiming;
		uint64_t PlayerAimingAt;
		uint64_t HandleBullet;
		uint64_t BlipList;
		uint64_t Freecam;
		std::mutex LockLists;
		std::mutex& GetLockLists() { return LockLists; }
		std::mutex& GetLockLists2() { return LockLists2; }

		DWORD Pid;
		uint64_t ModuleBase;
		std::string ModuleName;
		bool IsInitialized() { return Build_Found; }
		eGAME_VERSION GameBuild;
		int buildNumber;
		bool Build_Found = false;

		std::unordered_map<int, bool> NetIdFriendList;
		
		std::unordered_map<int, std::string> PlayerIdToName;
		std::unordered_map<int, std::string> PlayerIdToSteamHex;
		std::unordered_map<int, std::string> PlayerIdToDiscordId;

	private:
	
		std::string FivemFolder;
		std::string CrashoMetryLocation;
		std::string iniPath;
		std::string ServerIp;
		std::string ServerPort;
		std::string ServerID;
		nlohmann::json PlayersInfo;
		std::unordered_map<int, std::string> PlayerNameToId;

		bool LanGame;
		

	private:
		CWorld* pWorld;
		CPed* pLocalPlayer;
		CReplayInterface* pReplayInterface;
		CPedInterface* pPedInterface;
		CCamGameplayDirector* pCamGameplayDirector;
		uint64_t pViewPort;


        CVehicleInterface* pVehicleInterface;
	private:
		std::unordered_map<CPed*, PedStaticInfo> CachedStaticInfoList;
		std::vector<CPed*> CachedPedList;
		CPedList* CachedPedListPtr = nullptr;
        CVehicleList* CachedVehicleListPtr = nullptr;
		std::vector<CVehicle*> CachedVehicleList;
		std::chrono::high_resolution_clock::time_point LastPedCacheTime;
		std::chrono::high_resolution_clock::time_point LastUpdateTime;
		double UpdateEntityListTime = 0.0;
		double PedCacheTime = 0.0;

		AntiCheatInfo_t m_AntiCheatInfo;
		LocalPEDInfo LocalPlayerInfo;
		std::mutex LockLists2;
		std::mutex NameMutex;
		std::vector<Entity> EntityList;
		std::vector<VehicleInfo> VehicleList;
		std::unordered_map<CVehicle*, int> VehicleIdMap; // Map to store vehicle pointer to random ID mapping


	};

	inline CFiveFramework C_Five;
	
	bool IsDead(uintptr_t cped);
}
