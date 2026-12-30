void Menu::private_paint_title() {
    float top = title_top;
    for (int i = 0; i < 4; i++) {
        private_label(title_x, top, title_size, title_glyph[i], 255, 255, 255, 1.0f, 0.0f);
        top -= title_pitch;
    }
}
