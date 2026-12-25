void Battle::private_paint_beats() {
    float box_w = 36.0f;
    float box_h = 22.0f;
    float gap = 28.0f;
    float total = 6.0f * box_w + 5.0f * gap;
    float origin = canvas_w * 0.5f - total * 0.5f;
    int beat = 0;
    if (moment_kind != moment_open) {
        beat = moment_step * 3 + moment_kind;
    }
    for (int i = 0; i < 6; i++) {
        float left = origin + i * (box_w + gap);
        float bottom = 712.0f;
        float top = bottom + box_h;
        bool hot = beat == i + 1;
        int owner = first_side;
        if (i >= 3) {
            owner = side_count - 1 - first_side;
        }
        uint8_t red = owner == side_ally ? ally_red : enemy_red;
        uint8_t green = owner == side_ally ? ally_green : enemy_green;
        uint8_t blue = owner == side_ally ? ally_blue : enemy_blue;
        if (hot) {
            red = gold_red;
            green = gold_green;
            blue = gold_blue;
        }
        private_fill(left, bottom, left + box_w, top, 0.8f, red, green, blue, hot ? 0.95f : 0.28f);
        private_label(left + box_w * 0.5f, top - 3.0f, 14.0f, beat_digit[i], "center", ink_red, ink_green, ink_blue, hot ? 1.0f : 0.7f);
        int kind = (i % 3) + 1;
        private_label(left + box_w * 0.5f, bottom - 4.0f, 12.0f, moment_title[kind], "center", red, green, blue, hot ? 0.95f : 0.55f);
    }
}
