void Route::private_advance_stage() {
    if (run_cleared || stage_index < 1 || stage_index >= 5) {
        return;
    }
    stage_index += 1;
    here_row = -1;
    here_col = -1;
    here_boss = false;
    trail_count = 0;
    drag_on = false;
    bar_drag = false;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            node_stepped[row][col] = false;
        }
    }
    private_read_map();
    arrival_pending = true;
    arrived_at = -1.0f;
    private_write_progress();
}
