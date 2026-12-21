void Role::private_paint_dots(float center_x) {
    float x = 0.0f;
    float half = 0.0f;
    bool chosen = false;
    bool hot = false;
    for (int i = 0; i < role_count; i++) {
        x = center_x + (static_cast<float>(i) - 1.0f) * dot_gap;
        chosen = i == role_index;
        hot = i == hot_dot;
        if (chosen) {
            private_diamond(x, dot_y, 7.0f, 1.35f, pulse);
            continue;
        }
        half = hot ? 4.0f : 3.0f;
        private_fill(
            x - half,
            dot_y - half,
            x + half,
            dot_y + half,
            1.3f,
            hot ? ink_red : dim_red,
            hot ? ink_green : dim_green,
            hot ? ink_blue : dim_blue,
            hot ? 0.9f : 0.55f
        );
    }
}
