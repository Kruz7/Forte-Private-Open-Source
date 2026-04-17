#pragma once
#include "includes.h"
#include "../headers/config.h"

#define IMGUI_DEFINE_MATH_OPERATORS

struct widget_t
{
    ImGuiID id;
    bool value_changed;
    ImRect rect;
    ImVec2 size;
    bool visible;
    bool hovered;

    widget_t* operator->() {
        return this;
    }

    const widget_t* operator->() const {
        return this;
    }
};

class c_widgets
{
public:

    void begin_child(std::string_view name);

    void end_child();

    widget_t section(std::string_view icon, int index, int& count);

    widget_t checkbox(std::string_view key);

    widget_t color_checkbox(std::string_view key);

    widget_t slider_int(std::string_view key);

    widget_t slider_float(std::string_view key);

    widget_t range_int(std::string_view key);

    widget_t range_float(std::string_view key);

    widget_t button(std::string_view name);

    widget_t selectable(std::string_view name, bool active);

    widget_t dropdown(std::string_view key);

    widget_t multi_dropdown(std::string_view key);

    widget_t text_field(std::string_view key);

    widget_t key_select(std::string_view name, int* key);

    widget_t mode_select(std::string_view name, int* mode);

    void color_edit_ex(std::string_view name, std::string_view widget_name, float* color, bool alpha, const ImRect& rect, const ImRect& clickable_rect, bool* value_changed);

    widget_t hex_field(std::string_view name, char* buf, int size);

    widget_t config(std::string_view name, std::string_view date, int index, int& count, int ind);

    widget_t config_field(std::string_view name, char* buf, int size);

    widget_t create_button(std::string_view name);

    widget_t sub_dropdown(std::string_view name, int* callback, std::vector<std::string> items);

    widget_t playerlist(std::string_view name, std::vector<std::string>& items, int& selected_index, float height = 200.0f);
};

inline std::unique_ptr<c_widgets> widgets = std::make_unique<c_widgets>();

enum notify_type
{
    warning = 0,
    error = 1
};

struct notify_state
{
    int notify_id;
    std::string_view text;
    notify_type type{ error };

    ImVec2 window_size{ 0, 0 };
    float notify_alpha{ 0 };
    bool active_notify{ true };
    float notify_timer{ 0 };
    float notify_pos{ 0 };
};

class c_notify
{
public:
    void setup_notify();

    void add_notify(std::string_view text, notify_type type);

private:
    ImVec2 render_notify(int cur_notify_value, float notify_alpha, float notify_percentage, float notify_pos, std::string_view text, notify_type type);

    float notify_time{ 2 };
    int notify_count{ 0 };

    float notify_spacing{ 20 };
    ImVec2 notify_padding{ 20, 20 };

    std::vector<notify_state> notifications;

};

inline std::unique_ptr<c_notify> notify = std::make_unique<c_notify>();
