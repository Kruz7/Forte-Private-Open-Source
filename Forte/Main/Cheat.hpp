#pragma once

#include <thread>
#include <Utils/Dependencies/ImGui/imgui.h>
#include <Utils/Dependencies/ImGui/imgui_impl_dx11.h>
#include <Utils/Dependencies/ImGui/imgui_impl_win32.h>

#include "FivemSDK/Fivem.hpp"
#include "Features/esp.hpp"
#include "Features/silent.hpp"
#include "Features/aim.hpp"
#include "Features/triggerbot.hpp"
#include "Features/player.hpp"
#include "Features/radar.hpp"
#include "Features/vehicle.hpp"
#include "Features/playerlist.hpp"


#include "Options.hpp"

namespace Cheat
{
    void C_Start();
    void C_Stop();
}
