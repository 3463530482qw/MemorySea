void Route::private_land(int row, int col) {
    here_row = row;
    here_col = col;
    node_stepped[row][col] = true;
    trail_row[trail_count] = row;
    trail_col[trail_count] = col;
    trail_count += 1;
    private_write_progress();
}
