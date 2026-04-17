#pragma once

#include "../FivemSDK/Fivem.hpp"
#include "../FivemSDK/GTADefines.hpp"
#include "../FivemSDK/SimpleMath.h"
#include <Utils/Dependencies/ImGui/imgui.h>

namespace Cheat
{
	namespace Triggerbot
	{
		void run();
		void DrawBoneLines();
		bool IsTargetInCrosshair(const ImVec2& screenPosition, const ImVec2& center, float tolerance);
		void FireWeapon();
	}
}
