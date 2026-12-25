int Route_make::private_step(int col, int row) {
    if (row + 1 >= map_height) {
        return -1;
    }
    int row_end = map_width - 1;
    int min_shift = -1;
    int max_shift = 1;
    if (col == 0) {
        min_shift = 0;
        max_shift = 1;
    } else if (col == row_end) {
        min_shift = -1;
        max_shift = 0;
    }
    int next_col = col + private_roll(min_shift, max_shift);
    int next_row = row + 1;
    int origin_col = next_col;
    int origin_parents = parent_count[next_row][origin_col];
    int origin_parent[parent_cap];
    for (int i = 0; i < origin_parents; i++) {
        origin_parent[i] = parent_from[next_row][origin_col][i];
    }
    for (int i = 0; i < origin_parents; i++) {
        int parent_col = origin_parent[i];
        if (parent_col == col) {
            continue;
        }
        int ancestor = private_ancestor(row, parent_col, col, 5);
        if (ancestor < 0) {
            continue;
        }
        int ancestor_row = ancestor / map_width;
        if (next_row - ancestor_row >= 3) {
            continue;
        }
        if (next_col > col) {
            next_col = col + private_roll(-1, 0);
            if (next_col < 0) {
                next_col = col;
            }
        } else if (next_col == col) {
            next_col = col + private_roll(-1, 1);
            if (next_col > row_end) {
                next_col = col - 1;
            } else if (next_col < 0) {
                next_col = col + 1;
            }
        } else {
            next_col = col + private_roll(0, 1);
            if (next_col > row_end) {
                next_col = col;
            }
        }
    }
    if (col != 0) {
        int rightmost = -1;
        for (int edge = 0; edge < edge_count[row][col - 1]; edge++) {
            if (edge_to[row][col - 1][edge] > rightmost) {
                rightmost = edge_to[row][col - 1][edge];
            }
        }
        if (rightmost >= 0 && rightmost > next_col) {
            next_col = rightmost;
        }
    }
    if (col < row_end) {
        int leftmost = map_width;
        for (int edge = 0; edge < edge_count[row][col + 1]; edge++) {
            if (edge_to[row][col + 1][edge] < leftmost) {
                leftmost = edge_to[row][col + 1][edge];
            }
        }
        if (leftmost < map_width && leftmost < next_col) {
            next_col = leftmost;
        }
    }
    if (next_col < 0) {
        next_col = 0;
    }
    if (next_col > row_end) {
        next_col = row_end;
    }
    private_link(row, col, next_row, next_col);
    return next_col;
}
