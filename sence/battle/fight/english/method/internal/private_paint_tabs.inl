void Battle::private_paint_tabs() {
    const int kinds[4]{act_stance, act_skill, act_item, act_technique};
    const char* names[4]{"姿态", "技能", "道具", "技巧"};
    const uint8_t accents[4][3]{{224, 187, 118}, {96, 205, 190}, {238, 152, 116}, {168, 158, 238}};
    for (int i = 0; i < 4; i++) {
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_tab_box(i, left, bottom, right, top);
        bool selected = command_tab == kinds[i];
        bool hot = private_inside(pointer_x, pointer_y, left, bottom, right, top);
        int count = 0;
        for (const Battle_action& action : menu_row) {
            if (action.kind == kinds[i]) {
                count += 1;
            }
        }
        if (selected) {
            private_fill(left, bottom, right, top, 0.48f, 22, 48, 64, 0.98f);
            private_frame(left, bottom, right, top, 1.2f, 0.56f, accents[i][0], accents[i][1], accents[i][2], 0.76f);
        } else if (hot) {
            private_fill(left, bottom, right, top, 0.48f, 17, 36, 52, 0.95f);
        } else {
            private_fill(left, bottom, right, top, 0.48f, 11, 26, 40, 0.88f);
        }
        float center_y = (bottom + top) * 0.5f;
        private_label_mid(left + 20.0f, center_y, 22.0f, names[i], "left", selected || hot ? accents[i][0] : ink_red, selected || hot ? accents[i][1] : ink_green, selected || hot ? accents[i][2] : ink_blue, 0.98f);
        private_label_mid(right - 18.0f, center_y, 16.0f, std::to_string(count) + " 项", "right", selected ? accents[i][0] : dim_red, selected ? accents[i][1] : dim_green, selected ? accents[i][2] : dim_blue, selected ? 0.92f : 0.78f);
    }
    bool hot_button = private_inside(pointer_x, pointer_y, 1292.0f, 216.0f, 1544.0f, 258.0f);
    if (choosing_target) {
        private_fill(1292.0f, 216.0f, 1544.0f, 258.0f, 0.6f, hot_button ? 42 : 22, hot_button ? 46 : 29, hot_button ? 46 : 38, 0.96f);
        private_frame(1292.0f, 216.0f, 1544.0f, 258.0f, 1.5f, 0.7f, gold_red, gold_green, gold_blue, 0.9f);
        private_label_mid(1418.0f, 237.0f, 20.0f, "取消选择", "center", hot_button ? gold_red : ink_red, hot_button ? gold_green : ink_green, hot_button ? gold_blue : ink_blue, 0.98f);
    } else {
        uint8_t red = hot_button ? 234 : gold_red;
        uint8_t green = hot_button ? 202 : gold_green;
        uint8_t blue = hot_button ? 142 : gold_blue;
        private_fill(1292.0f, 216.0f, 1544.0f, 258.0f, 0.6f, red, green, blue, 0.98f);
        private_label_mid(1418.0f, 237.0f, 20.0f, "结束回合", "center", 12, 24, 34, 1.0f);
    }
}
