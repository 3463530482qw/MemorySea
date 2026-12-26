void Battle::private_paint_slot(int side, int slot) {
    float left = card_left[side][slot];
    float right = left + card_w;
    float cx = left + card_w * 0.5f;
    bool filled = unit_filled[side][slot];
    bool acting = false;
    if (moment_kind == moment_act && side == moment_side && act_index < order_count[side]) {
        acting = order_slot[side][act_index] == slot;
    }
    private_fill(left, card_bottom, right, card_top, 0.35f, 10, 18, 28, filled ? 0.94f : 0.5f);
    private_fill(left, card_top - 3.0f, right, card_top, 0.5f, slot_red[slot], slot_green[slot], slot_blue[slot], 0.92f);
    uint8_t side_red = side == side_ally ? ally_red : enemy_red;
    uint8_t side_green = side == side_ally ? ally_green : enemy_green;
    uint8_t side_blue = side == side_ally ? ally_blue : enemy_blue;
    private_fill(left, card_bottom, left + 4.0f, card_top, 0.55f, side_red, side_green, side_blue, 0.88f);
    private_fill(left + 16.0f, 360.0f, right - 16.0f, 500.0f, 0.45f, slot_red[slot], slot_green[slot], slot_blue[slot], filled ? 0.24f : 0.08f);
    if (acting) {
        float pad = 6.0f;
        float alpha = 0.45f + 0.5f * pulse;
        private_frame(left - pad, card_bottom - pad, right + pad, card_top + pad, 2.0f, 1.2f, gold_red, gold_green, gold_blue, alpha);
    }
    std::string shown = filled ? unit_name[side][slot] : "空";
    std::string speed_line = std::string("速度 ") + std::to_string(unit_speed[side][slot]);
    private_label(cx, 648.0f, 15.0f, slot_title[slot], "center", slot_red[slot], slot_green[slot], slot_blue[slot], 0.95f);
    private_label(cx, 598.0f, 34.0f, shown, "center", filled ? ink_red : dim_red, filled ? ink_green : dim_green, filled ? ink_blue : dim_blue, 0.96f);
    private_label(cx, 308.0f, 16.0f, speed_line, "center", ink_red, ink_green, ink_blue, 0.88f);
    float bonus_top = 276.0f;
    for (const Stance_change& change : buff_change[slot]) {
        int stat = private_find_stat(change.key.c_str());
        std::string line = std::string(stat_label[stat]) + (change.value >= 0 ? " +" : " ") + std::to_string(change.value);
        private_label(cx, bonus_top, 16.0f, line, "center", slot_red[slot], slot_green[slot], slot_blue[slot], 0.92f);
        bonus_top -= 22.0f;
    }
    if (!acting) {
        return;
    }
    bool pending = side == side_ally && slot == slot_main;
    const char* state = pending ? "待操作" : "自主";
    uint8_t red = pending ? gold_red : dim_red;
    uint8_t green = pending ? gold_green : dim_green;
    uint8_t blue = pending ? gold_blue : dim_blue;
    private_label(cx, 242.0f, 16.0f, state, "center", red, green, blue, 0.95f);
}
