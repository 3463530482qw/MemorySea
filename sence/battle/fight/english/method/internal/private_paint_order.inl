void Battle::private_paint_order() {
    if (moment_kind != moment_act) {
        return;
    }
    int count = order_count[moment_side];
    if (count <= 0) {
        private_label(canvas_w * 0.5f, 768.0f, 15.0f, "无人", "center", dim_red, dim_green, dim_blue, 0.7f);
        return;
    }
    float gap = 72.0f;
    float origin = canvas_w * 0.5f - (count - 1) * gap * 0.5f;
    for (int i = 0; i < count; i++) {
        int slot = order_slot[moment_side][i];
        bool hot = i == act_index;
        uint8_t red = hot ? gold_red : dim_red;
        uint8_t green = hot ? gold_green : dim_green;
        uint8_t blue = hot ? gold_blue : dim_blue;
        private_label(origin + i * gap, 768.0f, 16.0f, unit_name[moment_side][slot], "center", red, green, blue, hot ? 1.0f : 0.62f);
    }
}
