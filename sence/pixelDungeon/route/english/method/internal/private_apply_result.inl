void Route::private_apply_result() {
    if (run_cleared) {
        return;
    }
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/battle_result.json", error) || error) {
        return;
    }
    配置文件.添加("json/savadata/battle_result.json", "路线战斗结果");
    simdjson::dom::element root = 配置文件.获取("路线战斗结果");
    std::filesystem::remove("json/savadata/battle_result.json", error);
    bool win = false;
    int64_t row = -1;
    int64_t col = -1;
    if (root.at_key("win").get_bool().get(win) || !win) {
        return;
    }
    if (root.at_key("row").get_int64().get(row) || root.at_key("col").get_int64().get(col)) {
        return;
    }
    if (row == map_height && col == 0) {
        if (here_boss || trail_count >= 16 || !private_can(map_height, 0)) {
            return;
        }
        if (stage_index < 5) {
            private_advance_stage();
            return;
        }
        here_boss = true;
        trail_row[trail_count] = map_height;
        trail_col[trail_count] = 0;
        trail_count += 1;
        run_cleared = true;
        ending_open = true;
        private_write_progress();
        return;
    }
    if (row < 0 || col < 0 || row >= map_height || col >= map_width) {
        return;
    }
    if (!private_can(static_cast<int>(row), static_cast<int>(col)) || trail_count >= 16) {
        return;
    }
    here_row = static_cast<int>(row);
    here_col = static_cast<int>(col);
    node_stepped[here_row][here_col] = true;
    trail_row[trail_count] = here_row;
    trail_col[trail_count] = here_col;
    trail_count += 1;
    private_write_progress();
}
