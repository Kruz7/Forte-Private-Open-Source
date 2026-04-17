#include "../headers/functions.h"
#include "../headers/widgets.h"

widget_t c_widgets::button(std::string_view name)
{
    struct anim_t
    {
        float timer{ 0 };
        bool active{ false };
        ImVec4 rect{ clr->widgets.background };
        ImVec4 text{ clr->widgets.text };
    };

    widget_t data = gui->register_item(name, ImVec2(gui->content_avail().x, SCALE(elements->button.height)));
    anim_t* anim = gui->anim_container<anim_t>(data->id);

    data->value_changed = data->hovered && gui->mouse_clicked(mouse_button_left) && gui->is_window_hovered();

    if (data->value_changed)
        anim->active = true;

    gui->easing(anim->timer, anim->active ? 1.f : 0.f, 8.f, static_easing);
    gui->easing(anim->rect, data->hovered && gui->is_window_hovered() && !anim->active ? clr->widgets.sub_background.Value : anim->active ? clr->accent.Value : clr->widgets.background.Value, 16.f, dynamic_easing);
    gui->easing(anim->text, anim->active ? ImVec4{ 0, 0, 0, 1 } : clr->widgets.text.Value, 16.f, dynamic_easing);

    if (anim->timer >= 0.99f)
        anim->active = false;

    draw->rect_filled(gui->window_drawlist(), data->rect.Min, data->rect.Max, draw->get_clr(anim->rect), SCALE(elements->button.rounding));
    draw->text_clipped(gui->window_drawlist(), font->get(inter_medium_data, 13), data->rect.Min, data->rect.Max, draw->get_clr(anim->text), name.data(), gui->text_end(name.data()), NULL, ImVec2(0.5f, 0.5f));

    return data;
}

widget_t c_widgets::create_button(std::string_view name)
{
    struct anim_t
    {

        ImVec4 rect{ clr->widgets.background };
        ImVec4 text{ clr->widgets.text };
    };

    widget_t data = gui->register_item(name, SCALE(elements->config.create_button, elements->config.create_button));
    anim_t* anim = gui->anim_container<anim_t>(data->id);

    data->value_changed = data->hovered && gui->mouse_clicked(mouse_button_left) && gui->is_window_hovered();

    gui->easing(anim->rect, data->hovered ? clr->accent.Value : clr->window.sub_background.Value, 16.f, dynamic_easing);
    gui->easing(anim->text, data->hovered ? ImVec4{ 0, 0, 0, 1 } : clr->widgets.text.Value, 16.f, dynamic_easing);

    draw->rect_filled(gui->window_drawlist(), data->rect.Min, data->rect.Max, draw->get_clr(anim->rect), SCALE(elements->button.rounding));
    draw->text_clipped(gui->window_drawlist(), font->get(icons_data, 8), data->rect.Min, data->rect.Max, draw->get_clr(anim->text), name.data(), gui->text_end(name.data()), NULL, ImVec2(0.5f, 0.5f));

    return data;
}