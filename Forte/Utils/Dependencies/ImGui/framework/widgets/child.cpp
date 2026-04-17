#include "../headers/functions.h"
#include "../headers/widgets.h"

void c_widgets::begin_child(std::string_view name)
{
    struct child_state
    {
        float height{ 0 };
        float width{ 0 };
    };

    ImGuiWindow* window = gui->get_window();
    const ImVec2 pos = window->DC.CursorPos + SCALE(0, elements->child.title_height);

    child_state* state = gui->anim_container<child_state>(window->GetID(name.data()));
    state->width = (gui->content_max().x - var->style.item_spacing.x - var->style.window_padding.x) / 2.f;

    draw->rect_filled(window->DrawList, window->DC.CursorPos, pos + ImVec2(state->width, state->height), draw->get_clr(clr->window.sub_background), SCALE(elements->child.rounding));
    draw->line(window->DrawList, pos, pos + ImVec2(state->width, 0), draw->get_clr(clr->window.stroke));
    draw->text_clipped(window->DrawList, font->get(inter_medium_data, 14), window->DC.CursorPos + SCALE(elements->child.padding.x, 0), pos + ImVec2(state->width, 0), draw->get_clr(clr->widgets.text), name.data(), gui->text_end(name.data()), NULL, ImVec2(0.f, 0.5f));

    gui->push_var(style_var_window_padding, SCALE(elements->child.padding));
    gui->set_screen_pos(pos, pos_all);
    gui->begin_def_child(name.data() + std::string("content_child"), ImVec2(state->width, state->height), 0, window_flags_always_use_window_padding | window_flags_no_move | window_flags_nav_flattened | window_flags_no_saved_settings | window_flags_no_scrollbar | window_flags_no_scroll_with_mouse);
    gui->push_var(style_var_item_spacing, SCALE(elements->child.spacing));

    state->height = gui->get_window()->ContentSize.y + SCALE(elements->child.padding.y * 2);
}

void c_widgets::end_child()
{
    gui->pop_var();
    gui->end_def_child();
    gui->pop_var();
}