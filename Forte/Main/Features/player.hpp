#pragma once

#include "../FivemSDK/Fivem.hpp"
#include "../FivemSDK/GTADefines.hpp"

namespace Cheat
{
	namespace Player
	{
		void TeleportToWaypoint();
		void TeleportToCoord(Vector3D Coord);
		void FixVehicle();
		void MapTeleport();
		void Locations();
		
		void SavePeekPosition();
		void TeleportToPeekPosition();
		void RenderPeekMarker();
		void PeekAssistKeyLoop();
		
		void GodModeLoop();
		void HealthLoop();
		void ArmorLoop();
		void NoRecoilLoop();
		void NoReloadLoop();
		void NoSpreadLoop();
		void RangeModifyLoop();
		void DamageBoostLoop();
		void SafeDamageBoostLoop();
		void SemiGodmodeLoop();
		void VehicleSpeedLoop();
		void CamFovLoop();
		void InfiniteAmmoLoop();
		void VehicleFixLoop();
		void NocollisionLoop();
		void AbsorptionLoop();
		void FixVehicleKey();


		std::tuple<uint64_t, uint64_t, uint64_t> GetTeleportTarget();
		void MainFeatureLoop();

		
		void StartFeatureThreads();
		
		int GetId();
		void copyclothes(CPed* Ped);
	}
}
