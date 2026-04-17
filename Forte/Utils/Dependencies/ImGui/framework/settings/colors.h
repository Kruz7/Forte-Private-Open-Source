#pragma once
#include "../../imgui.h"
#include <memory>

class c_colors
{
public:

    ImColor accent{255, 95, 97};

    struct
    {
        ImColor background{ 17, 17, 21 };
        ImColor sub_background{ 20, 20, 25 };
        ImColor stroke{ 29, 30, 37 };
    } window;

    struct
    {
        ImColor text{ 255, 255, 255 };
        ImColor text_inactive{ 83, 83, 101 };
        ImColor background{ 26, 26, 32 };
        ImColor sub_background{ 46, 46, 59 };
    } widgets;

    struct
    {
        ImColor background{ 24, 24, 30 };
        ImColor sub_background{ 27, 27, 34 };
    } popup;
};

inline std::unique_ptr<c_colors> clr = std::make_unique<c_colors>();
