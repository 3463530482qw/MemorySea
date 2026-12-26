void Battle::private_paint_commands() {
    if (auto_host) {
        private_label_mid(800.0f, 176.0f, 24.0f, "自动交战中", "center", gold_red, gold_green, gold_blue, 0.95f);
        private_label_mid(800.0f, 136.0f, 16.0f, "系统连续选择指令与目标", "center", dim_red, dim_green, dim_blue, 0.9f);
        return;
    }
    auto accent = [&](int kind, uint8_t& red, uint8_t& green, uint8_t& blue) {
        if (kind == act_stance) {
            red = 224;
            green = 187;
            blue = 118;
        } else if (kind == act_skill) {
            red = 96;
            green = 205;
            blue = 190;
        } else if (kind == act_item) {
            red = 238;
            green = 152;
            blue = 116;
        } else {
            red = 168;
            green = 158;
            blue = 238;
        }
    };
    std::vector<int> rows;
    for (int i = 0; i < static_cast<int>(menu_row.size()); i++) {
        if (menu_row[static_cast<size_t>(i)].kind == command_tab) {
            rows.push_back(i);
        }
    }
    if (rows.empty()) {
        private_label_mid(800.0f, 160.0f, 20.0f, "此栏暂无可用条目", "center", dim_red, dim_green, dim_blue, 0.8f);
        return;
    }
    int pages = std::max(1, (static_cast<int>(rows.size()) + 3) / 4);
    choice_page = std::clamp(choice_page, 0, pages - 1);
    for (int visible = 0; visible < 4; visible++) {
        int position = choice_page * 4 + visible;
        if (position >= static_cast<int>(rows.size())) {
            break;
        }
        const Battle_action& action = menu_row[static_cast<size_t>(rows[static_cast<size_t>(position)])];
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_command_box(visible, left, bottom, right, top);
        bool usable = private_action_available(action);
        bool selected = choosing_target && action.kind == pending_action.kind && action.key == pending_action.key && action.item_slot == pending_action.item_slot;
        bool available = usable && (!choosing_target || selected);
        bool hot = private_inside(pointer_x, pointer_y, left, bottom, right, top) && !choosing_target;
        uint8_t red = 0;
        uint8_t green = 0;
        uint8_t blue = 0;
        accent(action.kind, red, green, blue);
        if (selected) {
            private_fill(left, bottom, right, top, 0.48f, 24, 52, 65, 0.98f);
            private_frame(left, bottom, right, top, 1.5f, 0.55f, red, green, blue, 0.88f);
        } else if (hot && available) {
            private_fill(left, bottom, right, top, 0.48f, 20, 44, 59, 0.96f);
        } else if (available) {
            private_fill(left, bottom, right, top, 0.48f, 14, 34, 49, 0.84f);
        } else {
            private_fill(left, bottom, right, top, 0.48f, 10, 23, 35, 0.58f);
        }
        std::string title = action.key;
        if (action.kind == act_skill && action.index >= 0 && action.index < static_cast<int>(skill_row.size())) {
            title = skill_row[static_cast<size_t>(action.index)].name;
        } else if (action.kind == act_item && action.index >= 0 && action.index < static_cast<int>(item_row.size())) {
            title = item_row[static_cast<size_t>(action.index)].name;
        } else if (action.kind == act_technique && action.index >= 0 && action.index < static_cast<int>(technique_row.size())) {
            title = technique_row[static_cast<size_t>(action.index)].name;
        } else if (action.kind == act_stance && action.index >= 0 && action.index < static_cast<int>(stance_row.size())) {
            title = stance_row[static_cast<size_t>(action.index)].name;
        }
        float first_baseline = top - 19.0f;
        float second_baseline = top - 34.0f;
        if (selected || (hot && available)) {
            private_label_base(left + 16.0f, first_baseline, 20.0f, title, "left", red, green, blue, 1.0f);
        } else if (available) {
            private_label_base(left + 16.0f, first_baseline, 20.0f, title, "left", ink_red, ink_green, ink_blue, 0.98f);
        } else {
            private_label_base(left + 16.0f, first_baseline, 20.0f, title, "left", 112, 139, 154, 0.82f);
        }
        int mp = 0;
        int decision = 0;
        private_cost(action, mp, decision);
        uint8_t cost_red = available ? gold_red : 98;
        uint8_t cost_green = available ? gold_green : 126;
        uint8_t cost_blue = available ? gold_blue : 142;
        private_label_base(1300.0f, first_baseline, 16.0f, "决策 " + std::to_string(decision), "right", cost_red, cost_green, cost_blue, available ? 0.94f : 0.72f);
        private_label_base(1420.0f, first_baseline, 16.0f, "蓝量 " + std::to_string(mp), "right", 156, 202, 236, available ? 0.94f : 0.55f);
        if (action.kind == act_item && action.item_slot >= 0 && action.item_slot < item_battle_cap) {
            int remaining = item_uses[moment_side][order_slot[moment_side][act_index]][action.item_slot];
            private_label_base(1544.0f, first_baseline, 16.0f, "剩余 " + std::to_string(remaining), "right", remaining > 0 ? cost_red : dim_red, remaining > 0 ? cost_green : dim_green, remaining > 0 ? cost_blue : dim_blue, available ? 0.94f : 0.72f);
        }
        std::string effect = private_action_effect(action);
        if (!usable) {
            effect = "当前不可用 · " + effect;
        }
        private_label_base(left + 16.0f, second_baseline, 16.0f, effect, "left", available ? dim_red : 98, available ? dim_green : 124, available ? dim_blue : 140, available ? 0.96f : 0.82f);
    }
    if (pages > 1) {
        bool prev_hot = private_inside(pointer_x, pointer_y, 1404.0f, 20.0f, 1474.0f, 42.0f) && !choosing_target;
        bool next_hot = private_inside(pointer_x, pointer_y, 1484.0f, 20.0f, 1556.0f, 42.0f) && !choosing_target;
        bool prev = choice_page > 0;
        bool next = choice_page + 1 < pages;
        private_fill(1404.0f, 20.0f, 1474.0f, 42.0f, 0.55f, prev_hot && prev ? 26 : 15, prev_hot && prev ? 48 : 30, prev_hot && prev ? 62 : 43, prev ? 0.95f : 0.48f);
        private_fill(1484.0f, 20.0f, 1556.0f, 42.0f, 0.55f, next_hot && next ? 26 : 15, next_hot && next ? 48 : 30, next_hot && next ? 62 : 43, next ? 0.95f : 0.48f);
        private_label_mid(1439.0f, 31.0f, 16.0f, "上页", "center", prev ? ink_red : dim_red, prev ? ink_green : dim_green, prev ? ink_blue : dim_blue, prev ? 0.95f : 0.55f);
        private_label_mid(1520.0f, 31.0f, 16.0f, "下页", "center", next ? ink_red : dim_red, next ? ink_green : dim_green, next ? ink_blue : dim_blue, next ? 0.95f : 0.55f);
        private_label_mid(1390.0f, 31.0f, 16.0f, std::to_string(choice_page + 1) + " / " + std::to_string(pages), "right", dim_red, dim_green, dim_blue, 0.9f);
    }
}
