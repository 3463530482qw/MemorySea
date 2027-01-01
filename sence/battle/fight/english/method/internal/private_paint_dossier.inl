void Battle::private_paint_dossier(int side, int slot) {
    float left = 0.0f;
    float bottom = 0.0f;
    float right = 0.0f;
    float top = 0.0f;
    private_unit_box(side, slot, left, bottom, right, top);
    uint8_t side_red = side == side_ally ? 96 : 230;
    uint8_t side_green = side == side_ally ? 200 : 130;
    uint8_t side_blue = side == side_ally ? 186 : 112;
    bool hot = private_inside(pointer_x, pointer_y, left, bottom, right, top);
    if (!unit_filled[side][slot]) {
        private_fill(left, bottom, right, top, 0.28f, 9, 22, 35, 0.62f);
        private_fill(left, bottom, left + 4.0f, top, 0.3f, 54, 79, 94, 0.55f);
        private_frame(left, bottom, right, top, 1.0f, 0.4f, 42, 67, 82, 0.5f);
        private_label_base(left + 14.0f, top - 28.0f, 20.0f, "空席", "left", 99, 130, 145, 0.86f);
        private_label_base(right - 14.0f, top - 28.0f, 16.0f, slot_title[slot], "right", 86, 118, 134, 0.82f);
        return;
    }
    bool alive = unit_stat[side][slot].hp_now > 0;
    bool active = moment_kind == moment_act && side == moment_side && act_index < order_count[side] && order_slot[side][act_index] == slot;
    bool targetable = awaiting && choosing_target && !auto_host && alive;
    uint8_t red = alive ? ink_red : dim_red;
    uint8_t green = alive ? ink_green : dim_green;
    uint8_t blue = alive ? ink_blue : dim_blue;
    if (targetable && hot) {
        private_fill(left, bottom, right, top, 0.28f, side == side_ally ? 24 : 156, side == side_ally ? 106 : 66, side == side_ally ? 104 : 60, 1.0f);
    } else if (targetable) {
        private_fill(left, bottom, right, top, 0.28f, side == side_ally ? 18 : 104, side == side_ally ? 72 : 52, side == side_ally ? 80 : 54, 0.98f);
    } else if (active) {
        private_fill(left, bottom, right, top, 0.28f, side == side_ally ? 13 : 48, side == side_ally ? 42 : 33, side == side_ally ? 56 : 43, 0.97f);
    } else {
        private_fill(left, bottom, right, top, 0.28f, side == side_ally ? 11 : 29, side == side_ally ? 30 : 24, side == side_ally ? 44 : 37, alive ? 0.94f : 0.6f);
    }
    private_fill(left, bottom, left + 4.0f, top, 0.4f, side_red, side_green, side_blue, alive ? 0.9f : 0.38f);
    private_label_base(left + 14.0f, top - 24.0f, 24.0f, unit_name[side][slot], "left", red, green, blue, alive ? 0.98f : 0.62f);
    private_label_base(right - 14.0f, top - 24.0f, 16.0f, slot_title[slot], "right", side_red, side_green, side_blue, alive ? 0.9f : 0.5f);
    if (targetable) {
        private_label_base(left + 14.0f, top - 48.0f, 16.0f, hot ? "点击选定为目标" : "可选目标", "left", hot ? gold_red : ink_red, hot ? gold_green : ink_green, hot ? gold_blue : ink_blue, 1.0f);
    } else if (!alive) {
        private_label_base(left + 14.0f, top - 48.0f, 16.0f, "已阵亡", "left", enemy_red, enemy_green, enemy_blue, 0.9f);
    } else {
        int stance = private_find_stance(stance_now[side][slot].c_str());
        std::string stance_text = "姿态 · " + (stance >= 0 ? stance_row[static_cast<size_t>(stance)].name : stance_now[side][slot]);
        private_label_base(left + 14.0f, top - 48.0f, 16.0f, stance_text, "left", side_red, side_green, side_blue, 0.94f);
        private_label_base(right - 14.0f, top - 48.0f, 16.0f, "速度 " + std::to_string(unit_speed[side][slot]), "right", dim_red, dim_green, dim_blue, 0.9f);
    }
    int technique = private_find_technique(technique_now[side][slot].c_str());
    std::string technique_text = "技巧 · " + (technique >= 0 ? technique_row[static_cast<size_t>(technique)].name : std::string("未启用"));
    private_label_base(left + 14.0f, top - 70.0f, 16.0f, technique_text, "left", technique >= 0 ? gold_red : dim_red, technique >= 0 ? gold_green : dim_green, technique >= 0 ? gold_blue : dim_blue, alive ? 0.94f : 0.55f);
    Unit_stat& stat = unit_stat[side][slot];
    const char* bar_label[5]{"生命", "蓝量", "元素", "失衡", "决策"};
    std::string bar_value[5]{
        std::to_string(stat.hp_now) + " / " + std::to_string(stat.hp_max),
        std::to_string(stat.mp_now) + " / " + std::to_string(stat.mp_max),
        std::to_string(stat.element_now) + " / " + std::to_string(stat.element_max),
        std::to_string(stat.imbalance_now) + " / " + std::to_string(stat.imbalance_max),
        std::to_string(stat.decision_now) + " / " + std::to_string(stat.decision)
    };
    float bar_ratio[5]{
        stat.hp_max > 0 ? std::clamp(static_cast<float>(stat.hp_now) / static_cast<float>(stat.hp_max), 0.0f, 1.0f) : 0.0f,
        stat.mp_max > 0 ? std::clamp(static_cast<float>(stat.mp_now) / static_cast<float>(stat.mp_max), 0.0f, 1.0f) : 0.0f,
        stat.element_max > 0 ? std::clamp(static_cast<float>(stat.element_now) / static_cast<float>(stat.element_max), 0.0f, 1.0f) : 0.0f,
        stat.imbalance_max > 0 ? std::clamp(static_cast<float>(stat.imbalance_now) / static_cast<float>(stat.imbalance_max), 0.0f, 1.0f) : 0.0f,
        stat.decision > 0 ? std::clamp(static_cast<float>(stat.decision_now) / static_cast<float>(stat.decision), 0.0f, 1.0f) : 0.0f
    };
    const uint8_t bar_colors[5][3]{{96, 204, 170}, {116, 177, 230}, {230, 178, 104}, {186, 112, 176}, {224, 187, 118}};
    float bar_width = right - left - 28.0f;
    for (int i = 0; i < 5; i++) {
        float label_baseline = top - 92.0f - i * 24.0f;
        float bar_top = label_baseline - 6.0f;
        float bar_bottom = label_baseline - 16.0f;
        uint8_t bar_red = alive ? bar_colors[i][0] : 94;
        uint8_t bar_green = alive ? bar_colors[i][1] : 124;
        uint8_t bar_blue = alive ? bar_colors[i][2] : 140;
        private_label_base(left + 14.0f, label_baseline, 16.0f, bar_label[i], "left", bar_red, bar_green, bar_blue, alive ? 0.96f : 0.72f);
        private_label_base(right - 14.0f, label_baseline, 16.0f, bar_value[i], "right", red, green, blue, alive ? 0.96f : 0.62f);
        private_fill(left + 14.0f, bar_bottom, right - 14.0f, bar_top, 0.46f, 19, 39, 54, 0.95f);
        if (bar_ratio[i] > 0.0f) {
            private_fill(left + 14.0f, bar_bottom, left + 14.0f + bar_width * bar_ratio[i], bar_top, 0.5f, bar_red, bar_green, bar_blue, 0.98f);
        }
    }
    float icon_x = left + 14.0f;
    for (const Unit_buff& active_buff : unit_buff[side][slot]) {
        if (active_buff.attribute.empty() || icon_x + 34.0f > right - 14.0f) {
            break;
        }
        const Stance_change& primary = active_buff.attribute.front();
        int field = private_find_stat(primary.key.c_str());
        if (field < 0) {
            continue;
        }
        bool bad = false;
        for (const Stance_change& change : active_buff.attribute) {
            if (change.value < 0) {
                bad = true;
            }
        }
        uint8_t icon_red = bad ? 150 : 38;
        uint8_t icon_green = bad ? 68 : 135;
        uint8_t icon_blue = bad ? 72 : 130;
        private_fill(icon_x, bottom + 16.0f, icon_x + 34.0f, bottom + 40.0f, 0.56f, icon_red, icon_green, icon_blue, 0.96f);
        private_frame(icon_x, bottom + 16.0f, icon_x + 34.0f, bottom + 40.0f, 1.0f, 0.58f, bad ? 238 : 110, bad ? 132 : 206, bad ? 118 : 190, 0.86f);
        std::string badge = private_first_glyph(stat_label[field]) + std::to_string(active_buff.remaining);
        private_label_mid(icon_x + 17.0f, bottom + 28.0f, 16.0f, badge, "center", ink_red, ink_green, ink_blue, 0.98f);
        icon_x += 40.0f;
    }
    if (targetable && hot) {
        private_frame(left, bottom, right, top, 3.0f, 0.95f, gold_red, gold_green, gold_blue, 1.0f);
    } else if (targetable) {
        private_frame(left, bottom, right, top, 2.0f, 0.9f, side_red, side_green, side_blue, 0.95f);
    } else if (active) {
        private_frame(left, bottom, right, top, 2.0f, 0.9f, gold_red, gold_green, gold_blue, 0.9f);
    }
}
