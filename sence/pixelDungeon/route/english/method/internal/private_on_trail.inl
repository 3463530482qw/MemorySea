bool Route::private_on_trail(int row, int col, int next_row, int next_col) const {
    for (int i = 0; i + 1 < trail_count; i++) {
        if (trail_row[i] == row && trail_col[i] == col && trail_row[i + 1] == next_row && trail_col[i + 1] == next_col) {
            return true;
        }
    }
    return false;
}
