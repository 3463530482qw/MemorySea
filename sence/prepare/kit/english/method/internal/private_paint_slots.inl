void Prepare::private_paint_slots() {
    private_fill(slot_left - 12.0f, slot_bottom, slot_right + 8.0f, slot_top, 0.3f, 8, 16, 26, 0.72f);
    int actor = selected_actor;
    std::string head = tab_name[tab];
    if (tab != 0 && actor >= 0 && actor < static_cast<int>(actor_row.size())) {
        head = actor_row[static_cast<size_t>(actor)].name + "的" + tab_name[tab];
    }
    private_label(slot_left, slot_top - 6.0f, 28.0f, 0.0f, head.c_str(), "left", ink_red, ink_green, ink_blue, 0.96f, 1.0f);
    int count = private_slot_count();
    for (int i = 0; i < count; i++) {
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_slot_box(i, left, bottom, right, top);
        bool selected = tab == 0 ? i == selected_actor : i == slot_pick;
        private_fill(left, bottom, right, top, 0.45f, 12, 22, 34, selected ? 0.94f : 0.7f);
        if (selected) {
            private_frame_box(left, bottom, right, top, 2.0f, 0.8f, gold_red, gold_green, gold_blue, 0.9f);
        }
        std::string shown = "空";
        if (tab == 0 && i < static_cast<int>(actor_row.size())) {
            shown = actor_row[static_cast<size_t>(i)].name;
        } else if (actor >= 0) {
            std::string* slot = private_slot_ptr(actor, i);
            if (slot != nullptr) {
                shown = private_name_of(private_catalog(), *slot);
            }
        }
        if (tab == 6) {
            private_label((left + right) * 0.5f, top - 8.0f, 14.0f, 0.0f, gear_name[i], "center", gold_red, gold_green, gold_blue, 0.9f, 1.0f);
            private_label((left + right) * 0.5f, top - 40.0f, 20.0f, 0.0f, shown.c_str(), "center", ink_red, ink_green, ink_blue, 0.95f, 1.0f);
        } else {
            private_label((left + right) * 0.5f, top - 22.0f, 18.0f, 0.0f, shown.c_str(), "center", ink_red, ink_green, ink_blue, 0.95f, 1.0f);
        }
    }
}
