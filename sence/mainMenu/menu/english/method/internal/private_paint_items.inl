void Menu::private_paint_items() {
    for (int i = 0; i < item_count; i++) {
        bool hot = i == index;
        uint8_t ink = hot ? 255 : 186;
        private_label(item_x, item_center[i] + item_size * 0.5f, item_size, item_label[i], ink, ink, ink, 1.0f, item_gap);
        float tick_x = hot ? tick_near : tick_far;
        float tick_alpha = hot ? 1.0f : 0.7f;
        private_line(tick_x, item_center[i] - tick_half, tick_x, item_center[i] + tick_half, mark_z, 255, 255, 255, tick_alpha);
        private_chevron(hot ? chevron_near : chevron_far, item_center[i], hot ? 1.0f : 0.45f);
    }
    float reach = diamond_outer * 1.41421356f;
    private_line(spine_x, diamond_y[1] + reach - 1.5f, spine_x, diamond_y[0] - reach + 1.5f, mark_z, 255, 255, 255, 1.0f);
    private_diamond(spine_x, diamond_y[0]);
    private_diamond(spine_x, diamond_y[1]);
}
