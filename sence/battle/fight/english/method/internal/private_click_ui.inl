void Battle::private_click_ui() {
    if (finished || !awaiting || auto_host) {
        return;
    }
    const int tab_kind[4]{act_stance, act_skill, act_item, act_technique};
    for (int i = 0; i < 4; i++) {
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_tab_box(i, left, bottom, right, top);
        if (private_inside(pointer_x, pointer_y, left, bottom, right, top)) {
            command_tab = tab_kind[i];
            choice_page = 0;
            choosing_target = false;
            pending_action = Battle_action{};
            prompt.clear();
            return;
        }
    }
    if (private_inside(pointer_x, pointer_y, 1292.0f, 216.0f, 1544.0f, 258.0f)) {
        if (choosing_target) {
            choosing_target = false;
            pending_action = Battle_action{};
            prompt.clear();
            notice = "已取消选择";
            return;
        }
        Battle_action end;
        end.kind = act_end;
        end.key = "结束回合";
        private_submit(end);
        return;
    }
    if (choosing_target) {
        int side = -1;
        int slot = -1;
        if (private_target_at(pointer_x, pointer_y, side, slot) && unit_filled[side][slot] && unit_stat[side][slot].hp_now > 0) {
            Battle_action action = pending_action;
            action.target_side = side;
            action.target_slot = slot;
            private_submit(action);
        }
        return;
    }
    std::vector<int> rows;
    for (int i = 0; i < static_cast<int>(menu_row.size()); i++) {
        if (menu_row[static_cast<size_t>(i)].kind == command_tab) {
            rows.push_back(i);
        }
    }
    int pages = std::max(1, (static_cast<int>(rows.size()) + 3) / 4);
    if (private_inside(pointer_x, pointer_y, 1404.0f, 20.0f, 1474.0f, 42.0f)) {
        if (choice_page > 0) {
            choice_page -= 1;
        }
        return;
    }
    if (private_inside(pointer_x, pointer_y, 1484.0f, 20.0f, 1556.0f, 42.0f)) {
        if (choice_page + 1 < pages) {
            choice_page += 1;
        }
        return;
    }
    for (int visible = 0; visible < 4; visible++) {
        int position = choice_page * 4 + visible;
        if (position >= static_cast<int>(rows.size())) {
            break;
        }
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_command_box(visible, left, bottom, right, top);
        if (private_inside(pointer_x, pointer_y, left, bottom, right, top)) {
            private_pick_menu(rows[static_cast<size_t>(position)]);
            return;
        }
    }
}
