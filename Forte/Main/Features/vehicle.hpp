#pragma once
#include <cstdint>

namespace Cheat
{
    namespace VehicleESP
    {
        void run();
    }

    namespace VehicleColor
    {
        uint64_t get_vehicle_draw_handler(uint64_t c_vehicle);
        uint64_t get_custom_shader_effect_vehicle(uint64_t c_vehicle);
        void set_primary_vehicle_color(uint64_t c_vehicle, int r, int g, int b);
        void set_secondary_vehicle_color(uint64_t c_vehicle, int r, int g, int b);
        void run();
    }
}