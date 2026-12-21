void Route::private_paint_edges() {
    for (int row = 0; row < map_height - 1; row++) {
        for (int col = 0; col < map_width; col++) {
            if (!node_used[row][col]) {
                continue;
            }
            for (int edge = 0; edge < edge_count[row][col]; edge++) {
                int next_col = edge_to[row][col][edge];
                int next_row = row + 1;
                if (next_col < 0 || !node_used[next_row][next_col]) {
                    continue;
                }
                bool trail = private_on_trail(row, col, next_row, next_col);
                bool open = here_row == row && here_col == col && private_can(next_row, next_col);
                uint8_t red = dim_red;
                uint8_t green = dim_green;
                uint8_t blue = dim_blue;
                float alpha = 0.36f;
                if (open) {
                    red = ink_red;
                    green = ink_green;
                    blue = ink_blue;
                    alpha = 0.78f;
                }
                if (trail) {
                    red = gold_red;
                    green = gold_green;
                    blue = gold_blue;
                    alpha = 0.95f;
                }
                private_line(node_px[row][col], node_py[row][col], node_px[next_row][next_col], node_py[next_row][next_col], 0.55f, red, green, blue, alpha);
            }
        }
    }
    int last = map_height - 1;
    for (int col = 0; col < map_width; col++) {
        if (!node_used[last][col]) {
            continue;
        }
        bool trail = private_on_trail(last, col, map_height, 0);
        bool open = here_row == last && here_col == col && !here_boss;
        uint8_t red = dim_red;
        uint8_t green = dim_green;
        uint8_t blue = dim_blue;
        float alpha = 0.36f;
        if (open) {
            red = ink_red;
            green = ink_green;
            blue = ink_blue;
            alpha = 0.78f;
        }
        if (trail) {
            red = gold_red;
            green = gold_green;
            blue = gold_blue;
            alpha = 0.95f;
        }
        private_line(node_px[last][col], node_py[last][col], boss_px, boss_py, 0.55f, red, green, blue, alpha);
    }
}
