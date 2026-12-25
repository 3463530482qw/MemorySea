void Route_make::private_reset() {
    here_row = -1;
    here_col = -1;
    here_boss = false;
    trail_count = 0;
    hot_row = -1;
    hot_col = -1;
    hot_back = false;
    hot_boss = false;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            node_kind[row][col] = 0;
            edge_count[row][col] = 0;
            parent_count[row][col] = 0;
            node_used[row][col] = false;
            node_stepped[row][col] = false;
            for (int e = 0; e < edge_cap; e++) {
                edge_to[row][col][e] = -1;
            }
            for (int p = 0; p < parent_cap; p++) {
                parent_from[row][col][p] = -1;
            }
        }
    }
}
