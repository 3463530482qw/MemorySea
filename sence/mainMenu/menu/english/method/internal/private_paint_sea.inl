void Menu::private_paint_sea() {
    窗口.drawer.picture()
        .from(0.0f, 0.0f, 0.0f)
        .to(canvas_w, canvas_h, 0.0f)
        .corner_rgba(0, 22, 46, 64, 1.0f)
        .corner_rgba(1, 14, 32, 48, 1.0f)
        .corner_rgba(2, 4, 6, 10, 1.0f)
        .corner_rgba(3, 7, 10, 15, 1.0f);
    private_fill(0.0f, 118.0f, canvas_w, 156.0f, 0.25f, 42, 86, 102, 0.1f);
    private_fill(0.0f, 154.0f, canvas_w, 155.5f, 0.35f, 186, 208, 214, 0.22f);
    for (int i = 0; i < star_count; i++) {
        wave = 0.5f + 0.5f * std::sin(seconds * 0.8f + star_phase[i]);
        star_size = (i % 3 == 0) ? 3.0f : 1.8f;
        private_fill(star_x[i], star_y[i], star_x[i] + star_size, star_y[i] + star_size, 0.45f, 236, 226, 206, 0.14f + 0.5f * wave);
    }
}
