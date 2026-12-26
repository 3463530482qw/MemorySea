void Route::private_apply(int pick) {
    if (pick == 1) {
        private_write_progress();
        return;
    }
    if (pick == 2) {
        if (private_can(map_height, 0) && trail_count < 16) {
            private_write_battle_enter(map_height, 0);
            场景.目标场景 = "战斗";
        }
        return;
    }
    if (pick < 100) {
        return;
    }
    int index = pick - 100;
    int row = index / map_width;
    int col = index % map_width;
    if (!private_can(row, col) || trail_count >= 16) {
        return;
    }
    if (node_kind[row][col] == kind_event) {
        private_write_enter(row, col);
        场景.目标场景 = "整备";
        return;
    }
    if (node_kind[row][col] == kind_fight || node_kind[row][col] == kind_elite) {
        private_write_battle_enter(row, col);
        场景.目标场景 = "战斗";
        return;
    }
    here_row = row;
    here_col = col;
    node_stepped[row][col] = true;
    trail_row[trail_count] = row;
    trail_col[trail_count] = col;
    trail_count += 1;
}
