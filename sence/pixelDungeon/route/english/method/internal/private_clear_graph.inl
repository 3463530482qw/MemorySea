void Route::private_clear_graph() {
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            node_kind[row][col] = 0;
            edge_count[row][col] = 0;
            node_used[row][col] = false;
            node_px[row][col] = 0.0f;
            node_py[row][col] = 0.0f;
            for (int edge = 0; edge < edge_cap; edge++) {
                edge_to[row][col][edge] = -1;
            }
        }
    }
}
