void Menu::private_open_items() {
    float word = private_beat(6);
    float spine = private_beat(7);
    float mark = private_beat(8);
    if (word > 0.0f) {
        float slide = (1.0f - word) * 28.0f;
        for (int i = 0; i < item_count; i++) {
            float mix = 0.0f;
            if (i == index) {
                mix = mark;
            }
            float red_f = 186.0f + 69.0f * mix;
            float green_f = 186.0f + 14.0f * mix;
            float blue_f = 186.0f + 32.0f * mix;
            uint8_t red = static_cast<uint8_t>(red_f + 0.5f);
            uint8_t green = static_cast<uint8_t>(green_f + 0.5f);
            uint8_t blue = static_cast<uint8_t>(blue_f + 0.5f);
            private_label(item_x + slide, item_center[i] + item_size * 0.5f, item_size, item_label[i], red, green, blue, word, item_gap);
            if (i == index) {
                continue;
            }
            float tick_alpha = 0.7f * word;
            float chevron_alpha = 0.45f * word;
            private_line(tick_far, item_center[i] - tick_half, tick_far, item_center[i] + tick_half, mark_z, 255, 255, 255, tick_alpha);
            private_chevron(chevron_far, item_center[i], 255, 255, 255, chevron_alpha);
        }
    }
    if (mark > 0.0f) {
        float tick_x = tick_far + (tick_near - tick_far) * mark;
        float chevron_x = chevron_far + (chevron_near - chevron_far) * mark;
        float seen = mark * 3.0f;
        if (seen > 1.0f) {
            seen = 1.0f;
        }
        float tick_alpha = (0.7f + 0.3f * mark) * seen;
        float chevron_alpha = (0.45f + 0.55f * mark) * seen;
        float mark_green_f = 255.0f - 55.0f * mark;
        float mark_blue_f = 255.0f - 37.0f * mark;
        uint8_t mark_green = static_cast<uint8_t>(mark_green_f + 0.5f);
        uint8_t mark_blue = static_cast<uint8_t>(mark_blue_f + 0.5f);
        private_line(tick_x, item_center[index] - tick_half, tick_x, item_center[index] + tick_half, mark_z, 255, mark_green, mark_blue, tick_alpha);
        private_chevron(chevron_x, item_center[index], 255, mark_green, mark_blue, chevron_alpha);
    }
    if (spine <= 0.0f) {
        return;
    }
    float reach = diamond_outer * 1.41421356f;
    float y_top = diamond_y[0] - reach + 1.5f;
    float y_bot = diamond_y[1] + reach - 1.5f;
    float y = y_top + (y_bot - y_top) * spine;
    private_line(spine_x, y, spine_x, y_top, mark_z, 255, 255, 255, 1.0f);
    float top_alpha = spine * 4.0f;
    if (top_alpha > 1.0f) {
        top_alpha = 1.0f;
    }
    float bot_alpha = (spine - 0.72f) / 0.28f;
    if (bot_alpha < 0.0f) {
        bot_alpha = 0.0f;
    }
    if (bot_alpha > 1.0f) {
        bot_alpha = 1.0f;
    }
    private_diamond(spine_x, diamond_y[0], top_alpha);
    private_diamond(spine_x, diamond_y[1], bot_alpha);
}
