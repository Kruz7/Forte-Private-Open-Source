#include "../headers/functions.h"
#include "../headers/widgets.h"

widget_t c_widgets::section(std::string_view icon, int index, int& count)
{
    struct anim_t
    {
        float alpha{ 0 };
        ImVec4 icon{ clr->widgets.text_inactive };
    };

    int total_sections = var->gui.sections_data.second.size();
    float available_height = gui->window_height() - SCALE(var->gui.logo_height);
    float section_height = (available_height / total_sections) - SCALE(5);
    
    widget_t data = gui->register_item("section_" + std::string(icon), ImVec2(gui->content_avail().x, section_height));
    anim_t* anim = gui->anim_container<anim_t>(data->id);
    bool active = index == count;

    data->value_changed = data->hovered && gui->mouse_clicked(mouse_button_left) && gui->is_window_hovered();
    if (data->value_changed)
        count = index;

    gui->easing(anim->alpha, active ? 1.f : 0.f, 8.f, static_easing);
    gui->easing(anim->icon, active ? clr->widgets.text.Value : clr->widgets.text_inactive.Value, 16.f, dynamic_easing);

    draw->rect_filled(gui->window_drawlist(), data->rect.Min, data->rect.Max, draw->get_clr(clr->window.sub_background, anim->alpha), SCALE(elements->section.rounding));
    draw->text_clipped(gui->window_drawlist(), font->get(icons_data, 15), data->rect.Min, data->rect.Max, draw->get_clr(anim->icon), icon.data(), NULL, NULL, ImVec2(0.5f, 0.5f));

    if (data->hovered && gui->mouse_down(mouse_button_left) && gui->is_window_hovered())
        GImGui->IO.MouseDown[0] = false;

    return data;
}