void Role::private_paint_sea() {
    float wave = 0.0f;
    float star_size = 0.0f;
    窗口.drawer.picture()
        .from(0.0f, 0.0f, 0.0f)
        .to(canvas_w, canvas_h, 0.0f)
        .corner_rgba(0, 22, 46, 64, 1.0f)
        .corner_rgba(1, 14, 32, 48, 1.0f)
        .corner_rgba(2, 4, 6, 10, 1.0f)
        .corner_rgba(3, 7, 10, 15, 1.0f);
    for (int i = 0; i < star_count; i++) {
        wave = 0.5f + 0.5f * std::sin(seconds * 0.8f + star_phase[i]);
        star_size = (i % 3 == 0) ? 3.0f : 1.8f;
        private_fill(star_x[i], star_y[i], star_x[i] + star_size, star_y[i] + star_size, 0.2f, 236, 226, 206, 0.14f + 0.5f * wave);
    }
    private_label(canvas_w * 0.5f, 850.0f, 16.0f, 0.0f, "选择角色", "center", dim_red, dim_green, dim_blue, 0.82f, 4.0f);
}
