void Route_make::private_layout() {
    boss_px = column_x0 + 3.0f * column_span;
    boss_py = row_y0 + static_cast<float>(map_height) * row_span;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            node_px[row][col] = column_x0 + static_cast<float>(col) * column_span + private_jitter(row, col, 0, 26.0f);
            node_py[row][col] = row_y0 + static_cast<float>(row) * row_span + private_jitter(row, col, 1, 4.0f);
        }
    }
}
