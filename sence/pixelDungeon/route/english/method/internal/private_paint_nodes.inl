void Route::private_paint_nodes() {
    for (int row = 0; row < map_height; row++) {
        float label_y = private_screen_y(view_pad + static_cast<float>(row) * view_row_span);
        if (label_y >= view_bottom && label_y <= view_top) {
            private_label(view_column_x0 - 28.0f, label_y + 8.0f, 14.0f, 0.0f, row_label[row], "right", dim_red, dim_green, dim_blue, 0.55f, 1.0f);
        }
        for (int col = 0; col < map_width; col++) {
            if (!node_used[row][col]) {
                continue;
            }
            int kind = node_kind[row][col];
            if (kind < 1 || kind > 6) {
                kind = kind_fight;
            }
            bool current = here_row == row && here_col == col;
            bool can = private_can(row, col);
            bool hot = hot_row == row && hot_col == col;
            float alpha = 0.48f;
            if (node_stepped[row][col] || current) {
                alpha = 0.92f;
            }
            if (can || hot) {
                alpha = 1.0f;
            }
            float cx = node_px[row][col];
            float cy = private_screen_y(node_py[row][col]);
            if (cy + node_half < view_bottom || cy - node_half > view_top) {
                continue;
            }
            if (cx + node_half < view_left || cx - node_half > bar_left) {
                continue;
            }
            private_block(cx, cy, node_half + 3.0f, 0.85f, 8, 14, 22, 0.92f);
            private_block(cx, cy, node_half, 1.15f, kind_red[kind], kind_green[kind], kind_blue[kind], alpha);
            if (current) {
                private_ring(cx, cy, node_half + 5.0f, 1.35f, gold_red, gold_green, gold_blue, 0.55f + 0.45f * pulse);
            } else if (can) {
                private_ring(cx, cy, node_half + 4.0f, 1.35f, ink_red, ink_green, ink_blue, hot ? 1.0f : 0.72f);
            } else if (hot) {
                private_ring(cx, cy, node_half + 4.0f, 1.35f, dim_red, dim_green, dim_blue, 0.7f);
            }
        }
    }
    float boss_y = private_screen_y(boss_py);
    if (boss_y + boss_half < view_bottom || boss_y - boss_half > view_top) {
        return;
    }
    float boss_alpha = here_boss ? 1.0f : (private_can(map_height, 0) ? 1.0f : 0.62f);
    private_block(boss_px, boss_y, boss_half + 4.0f, 0.85f, 8, 14, 22, 0.94f);
    private_block(boss_px, boss_y, boss_half, 1.2f, kind_red[kind_boss], kind_green[kind_boss], kind_blue[kind_boss], boss_alpha);
    if (here_boss) {
        private_ring(boss_px, boss_y, boss_half + 6.0f, 1.4f, gold_red, gold_green, gold_blue, 0.55f + 0.45f * pulse);
    } else if (private_can(map_height, 0)) {
        private_ring(boss_px, boss_y, boss_half + 5.0f, 1.4f, ink_red, ink_green, ink_blue, hot_boss ? 1.0f : 0.8f);
    } else if (hot_boss) {
        private_ring(boss_px, boss_y, boss_half + 5.0f, 1.4f, dim_red, dim_green, dim_blue, 0.7f);
    }
}
