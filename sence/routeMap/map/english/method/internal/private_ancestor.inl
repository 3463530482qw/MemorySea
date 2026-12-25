int Route_make::private_ancestor(int row, int col_a, int col_b, int max_depth) {
    if (col_a == col_b || row < 0) {
        return -1;
    }
    int left_col = col_b;
    int right_col = col_a;
    if (col_a < row) {
        left_col = col_a;
        right_col = col_b;
    }
    if (left_col < 0 || right_col < 0 || left_col >= map_width || right_col >= map_width) {
        return -1;
    }
    int y = row;
    while (y >= 0 && y >= row - max_depth) {
        if (parent_count[y][left_col] == 0 || parent_count[y][right_col] == 0) {
            return -1;
        }
        int next_left = parent_from[y][left_col][0];
        for (int i = 1; i < parent_count[y][left_col]; i++) {
            if (parent_from[y][left_col][i] > next_left) {
                next_left = parent_from[y][left_col][i];
            }
        }
        int next_right = parent_from[y][right_col][0];
        for (int i = 1; i < parent_count[y][right_col]; i++) {
            if (parent_from[y][right_col][i] < next_right) {
                next_right = parent_from[y][right_col][i];
            }
        }
        y -= 1;
        left_col = next_left;
        right_col = next_right;
        if (left_col == right_col) {
            if (y < 0) {
                return -1;
            }
            return y * map_width + left_col;
        }
        if (left_col < 0 || right_col < 0 || left_col >= map_width || right_col >= map_width) {
            return -1;
        }
    }
    return -1;
}
