#include "../headers/functions.h"
#include "../headers/widgets.h"

widget_t checkbox_ex(std::string_view name, bool* callback, float* color, bool alpha, bool keybind, key_data_t* state)
{
    struct anim_t
    {
        float alpha{ 0 };
        float offset{ 0 };
        ImVec4 circle{ clr->widgets.sub_background };
        ImVec4 text{ clr->widgets.text_inactive };

        float keybind_alpha{ 0 };
        ImVec4 key_icon{ clr->widgets.text_inactive };
        bool keybind_hovered{ false };
        bool keybind_opened{ false };
        float window_height{ 0 };
    };

    widget_t data = gui->register_item(name, ImVec2(gui->content_avail().x, SCALE(elements->checkbox.size.y)));
    anim_t* anim = gui->anim_container<anim_t>(data->id);
    const ImRect rect{ data->rect.GetTR() - SCALE(elements->checkbox.size.x, 0), data->rect.Max };
    const ImRect color_rect{ ImVec2(rect.Min.x - SCALE(elements->color_edit.padding.x + elements->color_edit.size), data->rect.GetCenter().y - SCALE(elements->color_edit.size / 2)), ImVec2(rect.Min.x - SCALE(elements->color_edit.padding.x), data->rect.GetCenter().y + SCALE(elements->color_edit.size / 2)) };
    const ImRect key_rect = color ? ImRect{ color_rect.Min - SCALE(elements->keybind.padding.x + elements->keybind.width, 0), color_rect.GetBL() - SCALE(elements->keybind.padding.x, 0) } : color_rect;

    data->value_changed = data->hovered && gui->mouse_clicked(mouse_button_left) && gui->is_window_hovered() && (color ? !color_rect.Contains(gui->mouse_pos()) : true) && (keybind ? !key_rect.Contains(gui->mouse_pos()) : true);

    if (data->value_changed)
        *callback = !*callback;

    gui->easing(anim->alpha, *callback ? 1.f : 0.f, 8.f, static_easing);
    gui->easing(anim->offset, *callback ? rect.GetWidth() - SCALE(elements->checkbox.padding * 2 + elements->checkbox.radius * 2) - 1 : 0, 16.f, dynamic_easing);
    gui->easing(anim->circle, *callback ? clr->accent.Value : clr->widgets.sub_background.Value, 16.f, dynamic_easing);
    gui->easing(anim->text, *callback ? clr->widgets.text.Value : clr->widgets.text_inactive.Value, 16.f, dynamic_easing);

    draw->rect_filled(gui->window_drawlist(), rect.Min, rect.Max, draw->get_clr(clr->widgets.background), rect.GetHeight() / 2);
    draw->rect_filled(gui->window_drawlist(), rect.Min, rect.Max, draw->get_clr(clr->accent, 0.1f * anim->alpha), rect.GetHeight() / 2);
    draw->circle_filled(gui->window_drawlist(), ImVec2(rect.Min.x + SCALE(elements->checkbox.padding + elements->checkbox.radius) + anim->offset, rect.GetCenter().y), SCALE(elements->checkbox.radius), draw->get_clr(anim->circle), 30);
    draw->text_clipped(gui->window_drawlist(), font->get(inter_medium_data, 13), data->rect.Min, rect.GetBL(), draw->get_clr(anim->text), name.data(), gui->text_end(name.data()), NULL, ImVec2(0.f, 0.5f));

    if (color)
        widgets->color_edit_ex(name.data() + std::string("color_edit"), name.data(), color, alpha, color_rect, color_rect, &data->value_changed);
    
    if (keybind)
    {
        gui->easing(anim->key_icon, (key_rect.Contains(gui->mouse_pos()) && gui->is_window_hovered()) || anim->keybind_opened ? clr->widgets.text.Value : clr->widgets.text_inactive.Value, 16.f, dynamic_easing);
        gui->easing(anim->keybind_alpha, anim->keybind_opened ? 1.f : 0.f, 8.f, static_easing);

        draw->text_clipped(gui->window_drawlist(), font->get(icons_data, 10), key_rect.Min, key_rect.Max, draw->get_clr(anim->key_icon), "G", NULL, NULL, ImVec2(0.5f, 0.5f));

        if ((key_rect.Contains(gui->mouse_pos()) && gui->mouse_clicked(mouse_button_left) && gui->is_window_hovered()) || (anim->keybind_opened && (gui->mouse_clicked(mouse_button_left) || gui->mouse_clicked(mouse_button_right)) && !anim->keybind_hovered))
            anim->keybind_opened = !anim->keybind_opened;

        if (anim->keybind_alpha >= 0.01f)
        {
            gui->push_var(style_var_alpha, anim->keybind_alpha);
            gui->push_var(style_var_item_spacing, SCALE(elements->keybind.spacing));
            gui->push_var(style_var_window_padding, SCALE(elements->keybind.padding));
            gui->push_var(style_var_window_rounding, SCALE(elements->keybind.window_rounding));
            gui->push_var(style_var_popup_border_size, SCALE(0));
            gui->push_color(style_col_popup_bg, draw->get_clr(clr->popup.background));
            gui->set_next_window_pos(gui->adjust_window_pos(key_rect.GetBL() - SCALE(elements->keybind.window_width / 2, -elements->keybind.padding.y), ImVec2(SCALE(elements->keybind.window_width), anim->window_height)));
            gui->set_next_window_size(SCALE(elements->keybind.window_width, 0));
            gui->begin("keybind_window" + std::string(name), nullptr, window_flags_tooltip | window_flags_always_use_window_padding | window_flags_no_saved_settings | window_flags_no_focus_on_appearing | window_flags_always_auto_resize | window_flags_no_decoration | window_flags_no_scrollbar | window_flags_no_scroll_with_mouse);
            {
                gui->set_window_focus();
                anim->keybind_hovered = gui->is_window_hovered();

                draw->rect_filled(gui->window_drawlist(), gui->window_pos(), gui->window_pos() + ImVec2(gui->window_width(), SCALE(elements->keybind.title_bar)), draw->get_clr(clr->popup.sub_background), SCALE(elements->keybind.window_rounding), draw_flags_round_corners_top);
                draw->text_clipped(gui->window_drawlist(), font->get(inter_medium_data, 13), gui->window_pos() + SCALE(elements->keybind.padding.x, 0), gui->window_pos() + ImVec2(gui->window_width(), SCALE(elements->keybind.title_bar)), draw->get_clr(clr->widgets.text), (std::stringstream{} << "\"" << name << "\"").str().data(), NULL, NULL, ImVec2(0.f, 0.5f));

                gui->dummy(SCALE(0, elements->keybind.title_bar - elements->keybind.padding.y));

                widgets->key_select("key_select", &state->key);

                widgets->mode_select("mode_select", &state->mode);

                anim->window_height = gui->window_height();
            }
            gui->end();
            gui->pop_color();
            gui->pop_var(5);
        }
    }

    return data;
}

widget_t c_widgets::checkbox(std::string_view key)
{
    checkbox_t* data = cfg->fill<checkbox_t>(key.data());

    return checkbox_ex(data->name, &data->callback, nullptr, false, data->keybind, &data->state);
}

widget_t c_widgets::color_checkbox(std::string_view key)
{
    color_checkbox_t* data = cfg->fill<color_checkbox_t>(key.data());

    return checkbox_ex(data->name, &data->callback, data->color.data(), data->alpha, false, nullptr);
}