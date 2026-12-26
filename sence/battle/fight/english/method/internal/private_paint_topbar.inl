void Battle::private_paint_topbar() {
    private_label_base(56.0f, 850.0f, 32.0f, "战斗", "left", gold_red, gold_green, gold_blue, 0.98f);
    private_label_base(160.0f, 850.0f, 18.0f, "第 " + std::to_string(round_number) + " 轮", "left", dim_red, dim_green, dim_blue, 0.92f);
    bool hot_auto = private_inside(pointer_x, pointer_y, 1374.0f, 840.0f, 1552.0f, 880.0f);
    private_fill(1374.0f, 840.0f, 1552.0f, 880.0f, 0.7f, auto_host ? 62 : 16, auto_host ? 55 : 42, auto_host ? 34 : 57, hot_auto ? 1.0f : 0.9f);
    private_frame(1374.0f, 840.0f, 1552.0f, 880.0f, 1.5f, 0.8f, auto_host ? gold_red : 90, auto_host ? gold_green : 150, auto_host ? gold_blue : 166, 0.92f);
    private_label_mid(1463.0f, 860.0f, 18.0f, auto_host ? "自动托管 · 开" : "自动托管 · 关", "center", auto_host ? gold_red : ink_red, auto_host ? gold_green : ink_green, auto_host ? gold_blue : ink_blue, 0.98f);
    if (moment_side < 0 || moment_side >= side_count || act_index < 0 || act_index >= order_count[moment_side]) {
        return;
    }
    uint8_t red = moment_side == side_ally ? ally_red : enemy_red;
    uint8_t green = moment_side == side_ally ? ally_green : enemy_green;
    uint8_t blue = moment_side == side_ally ? ally_blue : enemy_blue;
    std::string phase = std::string(side_title[moment_side]) + "行动";
    if (awaiting) {
        phase += " · 等待指令";
    } else if (auto_host) {
        phase += " · 自动托管";
    }
    private_label_base(800.0f, 853.0f, 24.0f, phase, "center", red, green, blue, 0.98f);
    if (!notice.empty()) {
        private_label_base(800.0f, 824.0f, 16.0f, notice, "center", dim_red, dim_green, dim_blue, 0.94f);
    }
}
