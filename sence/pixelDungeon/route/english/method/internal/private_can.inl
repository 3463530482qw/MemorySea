bool Route::private_can(int row, int col) const {
    if (here_boss) {
        return false;
    }
    if (row == map_height) {
        return here_row == map_height - 1 && here_col >= 0 && node_used[here_row][here_col];
    }
    if (row < 0 || col < 0 || row >= map_height || col >= map_width || !node_used[row][col]) {
        return false;
    }
    if (here_row < 0) {
        return row == 0;
    }
    if (row != here_row + 1 || here_col < 0) {
        return false;
    }
    for (int edge = 0; edge < edge_count[here_row][here_col]; edge++) {
        if (edge_to[here_row][here_col][edge] == col) {
            return true;
        }
    }
    return false;
}
