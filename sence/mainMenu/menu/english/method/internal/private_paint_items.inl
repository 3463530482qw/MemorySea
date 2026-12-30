void Menu::private_paint_items() {
    for (int i = 0; i < item_count; i++) {
        float mix = mark_mix[i];
        float ink_f = 186.0f + 69.0f * mix;
        uint8_t ink = static_cast<uint8_t>(ink_f + 0.5f);
        private_label(item_x, item_center[i] + item_size * 0.5f, item_size, item_label[i], ink, ink, ink, 1.0f, item_gap);
        float tick_x = tick_far + (tick_near - tick_far) * mix;
        float chevron_x = chevron_far + (chevron_near - chevron_far) * mix;
        float tick_alpha = 0.7f + 0.3f * mix;
        float chevron_alpha = 0.45f + 0.55f * mix;
        private_line(tick_x, item_center[i] - tick_half, tick_x, item_center[i] + tick_half, mark_z, 255, 255, 255, tick_alpha);
        private_chevron(chevron_x, item_center[i], chevron_alpha);
    }
    float reach = diamond_outer * 1.41421356f;
    private_line(spine_x, diamond_y[1] + reach - 1.5f, spine_x, diamond_y[0] - reach + 1.5f, mark_z, 255, 255, 255, 1.0f);
    private_diamond(spine_x, diamond_y[0]);
    private_diamond(spine_x, diamond_y[1]);
}
