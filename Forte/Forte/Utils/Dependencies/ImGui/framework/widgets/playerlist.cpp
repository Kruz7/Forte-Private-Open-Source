#include "../headers/widgets.h"

widget_t c_widgets::playerlist(std::string_view name, std::vector<std::string>& items, int& selected_index, float height)
{
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;
    if (window->SkipItems)
        return widget_t{};

    const ImGuiID id = window->GetID(name.data());
    const ImVec2 size_arg = ImVec2(0.0f, height);
    const ImVec2 size = CalcItemSize(size_arg, 0.0f, 0.0f);
    const ImRect bb(window->DC.CursorPos, window->DC.CursorPos + size);
    
    item_size(size);
    if (!item_add(bb, id))
        return widget_t{};

    // Create child window for scrolling
    const ImGuiChildFlags child_flags = ImGuiChildFlags_None;
    const ImGuiWindowFlags window_flags = ImGuiWindowFlags_None;
    
    if (!BeginChildEx(name.data(), id, size, child_flags, window_flags))
    {
        EndChild();
        return widget_t{};
    }

    // Draw items
    for (int i = 0; i < items.size(); i++)
    {
        const bool is_selected = (selected_index == i);
        const std::string& item = items[i];
        
        // Create selectable item
        ImGuiSelectableFlags selectable_flags = ImGuiSelectableFlags_AllowDoubleClick;
        if (is_selected)
            selectable_flags |= ImGuiSelectableFlags_Selected;
            
        if (ImGui::Selectable(item.c_str(), is_selected, selectable_flags))
        {
            selected_index = i;
        }
        
        // Handle double click
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(0))
        {
            selected_index = i;
            // You can add double-click action here
        }
    }

    EndChild();

    widget_t data;
    data.id = id;
    data.rect = bb;
    data.size = size;
    data.visible = is_rect_visible(bb);
    data.hovered = bb.Contains(g.IO.MousePos);
    data.value_changed = false; // This would need to be tracked if needed

    return data;
}


