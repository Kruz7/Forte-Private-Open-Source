#include "../headers/functions.h"
#include "../headers/widgets.h"

void c_notify::add_notify(std::string_view text,  notify_type type)
{
    notifications.push_back({ notify_count++, text, type });
}

void c_notify::setup_notify()
{
    int cur_notify_value = 0;
    float accumulated_height = 0.f;

    for (auto& notification : notifications)
    {
        cur_notify_value++;
        if (notification.active_notify)
            notification.notify_timer += gui->fixed_speed(4.f);

        if (notification.notify_timer >= notify_time)
            notification.active_notify = false;

        gui->easing(notification.notify_alpha, notification.active_notify ? 1.f : 0.f, 4.f, static_easing);

        if (notification.notify_alpha > 0.f)
        {
            float target_position = accumulated_height + notify_padding.y;
            gui->easing(notification.notify_pos, target_position, 8.f, dynamic_easing);

            ImVec2 window_size = render_notify(cur_notify_value, notification.notify_alpha, notification.notify_timer, notification.notify_pos, notification.text, notification.type);

            accumulated_height += window_size.y + notify_spacing;
        }
    }
}

ImVec2 c_notify::render_notify(int cur_notify_value, float notify_alpha, float notify_percentage, float notify_pos, std::string_view text, notify_type type)
{
    ImVec2 window_size;

    gui->push_var(style_var_alpha, notify_alpha);
    gui->push_var(style_var_popup_border_size, 0.f);
    SetNextWindowPos(ImVec2(notify_padding.x, notify_pos));
    gui->set_next_window_size(ImVec2(SCALE(elements->notify.height + elements->notify.padding * 3) + gui->text_size(font->get(inter_semibold_data, 14), text.data()).x, SCALE(elements->notify.height)));
    gui->begin("notify_" + std::to_string(cur_notify_value), nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_Tooltip | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoBackground);
    {
        draw->rect_filled(gui->window_drawlist(), gui->window_pos() + SCALE(elements->notify.height, 0), gui->window_pos() + gui->window_size(), draw->get_clr(clr->window.background), SCALE(elements->notify.rounding), draw_flags_round_corners_right);
        draw->rect_filled(gui->window_drawlist(), gui->window_pos(), gui->window_pos() + ImVec2(SCALE(elements->notify.height), gui->window_height()), draw->get_clr(clr->window.sub_background), SCALE(elements->notify.rounding), draw_flags_round_corners_left);
        draw->line(gui->window_drawlist(), gui->window_pos() + SCALE(elements->notify.height, 0), gui->window_pos() + ImVec2(SCALE(elements->notify.height), gui->window_height()), draw->get_clr(clr->window.stroke));

        if (type == warning)
            draw->text_clipped(gui->window_drawlist(), font->get(watermark_data, 48), gui->window_pos(), gui->window_pos() + SCALE(elements->notify.height, elements->notify.height), draw->get_clr(ImColor(205, 209, 255).Value), "A", NULL, NULL, ImVec2(0.5f, 0.5f));
        else
            draw->text_clipped(gui->window_drawlist(), font->get(watermark_data, 48), gui->window_pos(), gui->window_pos() + SCALE(elements->notify.height, elements->notify.height), draw->get_clr(ImColor(240, 154, 154).Value), "B", NULL, NULL, ImVec2(0.5f, 0.5f));

        draw->text_clipped(gui->window_drawlist(), font->get(inter_semibold_data, 14), gui->window_pos() + SCALE(elements->notify.height + elements->notify.padding, 0), gui->window_pos() + gui->window_size(), draw->get_clr(clr->widgets.text), text.data(), NULL, NULL, ImVec2(0.f, 0.5f));

        window_size = gui->window_size();
    }
    gui->end();
    gui->pop_var(2);

    return window_size;
}