void Route::private_place_view() {
    float x_scale = view_column_span / column_span;
    float y_scale = view_row_span / row_span;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            float ideal_x = column_x0 + static_cast<float>(col) * column_span;
            float ideal_y = row_y0 + static_cast<float>(row) * row_span;
            float jx = node_px[row][col] - ideal_x;
            float jy = node_py[row][col] - ideal_y;
            if (jx > 40.0f || jx < -40.0f) {
                jx = 0.0f;
            }
            if (jy > 20.0f || jy < -20.0f) {
                jy = 0.0f;
            }
            node_px[row][col] = view_column_x0 + static_cast<float>(col) * view_column_span + jx * x_scale;
            node_py[row][col] = view_pad + static_cast<float>(row) * view_row_span + jy * y_scale;
        }
    }
    boss_px = view_column_x0 + 3.0f * view_column_span;
    boss_py = view_pad + static_cast<float>(map_height) * view_row_span;
    title_x = boss_px;
    float view_h = view_top - view_bottom;
    float content_h = boss_py + view_pad;
    scroll_max = content_h - view_h;
    if (scroll_max < 0.0f) {
        scroll_max = 0.0f;
    }
    float focus = view_pad;
    if (here_boss) {
        focus = boss_py;
    } else if (here_row >= 0 && here_row < map_height && here_col >= 0 && here_col < map_width) {
        focus = node_py[here_row][here_col];
    }
    scroll_y = focus - view_h * 0.42f;
    private_clamp_scroll();
}
