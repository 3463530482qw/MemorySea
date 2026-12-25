void Route_make::private_walk(int start_col) {
    int col = start_col;
    int row = 0;
    while (row + 1 < map_height) {
        int next_col = private_step(col, row);
        if (next_col < 0) {
            break;
        }
        col = next_col;
        row += 1;
    }
}
