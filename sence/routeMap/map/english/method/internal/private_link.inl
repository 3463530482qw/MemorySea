void Route_make::private_link(int row, int col, int next_row, int next_col) {
    if (row < 0 || next_row < 0 || row >= map_height || next_row >= map_height) {
        return;
    }
    if (col < 0 || next_col < 0 || col >= map_width || next_col >= map_width) {
        return;
    }
    bool found = false;
    for (int edge = 0; edge < edge_count[row][col]; edge++) {
        if (edge_to[row][col][edge] == next_col) {
            found = true;
        }
    }
    if (!found && edge_count[row][col] < edge_cap) {
        edge_to[row][col][edge_count[row][col]] = next_col;
        edge_count[row][col] += 1;
    }
    if (parent_count[next_row][next_col] < parent_cap) {
        parent_from[next_row][next_col][parent_count[next_row][next_col]] = col;
        parent_count[next_row][next_col] += 1;
    }
}
