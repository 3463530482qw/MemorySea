void Menu::private_paint_title() {
    float top = title_top;
    for (int i = 0; i < 4; i++) {
        float show = private_beat(2 + i);
        if (show > 0.0f) {
            float drop = (1.0f - show) * 22.0f;
            private_label(title_x, top + drop, title_size, title_glyph[i], 255, 255, 255, show, 0.0f);
        }
        top -= title_pitch;
    }
}
