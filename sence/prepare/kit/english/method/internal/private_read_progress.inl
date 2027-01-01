void Prepare::private_read_progress() {
    progress_ok = false;
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/progress.json", error) || error) {
        return;
    }
    配置文件.添加("json/savadata/progress.json", "整备进度");
    simdjson::dom::element root = 配置文件.获取("整备进度");
    int64_t role = 0;
    int64_t difficulty = 1;
    int64_t stage = 1;
    int64_t row = -1;
    int64_t col = -1;
    bool boss = false;
    if (root.at_key("role").get_int64().get(role) || root.at_key("difficulty").get_int64().get(difficulty)) {
        return;
    }
    if (root.at_key("stage").get_int64().get(stage) || root.at_key("here_row").get_int64().get(row)) {
        return;
    }
    if (root.at_key("here_col").get_int64().get(col) || root.at_key("here_boss").get_bool().get(boss)) {
        return;
    }
    simdjson::dom::array trait;
    simdjson::dom::array trail_rows;
    simdjson::dom::array trail_cols;
    if (root.at_key("trait").get_array().get(trait) || trait.size() != 3) {
        return;
    }
    if (root.at_key("trail_row").get_array().get(trail_rows) || root.at_key("trail_col").get_array().get(trail_cols)) {
        return;
    }
    if (trail_rows.size() != trail_cols.size() || trail_rows.size() > static_cast<size_t>(trail_cap)) {
        return;
    }
    role_index = static_cast<int>(role);
    difficulty_index = static_cast<int>(difficulty);
    stage_index = static_cast<int>(stage);
    here_row = static_cast<int>(row);
    here_col = static_cast<int>(col);
    here_boss = boss;
    run_cleared = false;
    bool cleared = false;
    if (!root.at_key("cleared").get_bool().get(cleared)) {
        run_cleared = cleared;
    }
    for (int i = 0; i < 3; i++) {
        int64_t value = 0;
        if (trait.at(i).get_int64().get(value)) {
            return;
        }
        trait_index[i] = static_cast<int>(value);
    }
    trail_count = static_cast<int>(trail_rows.size());
    for (int i = 0; i < trail_count; i++) {
        int64_t trail_r = 0;
        int64_t trail_c = 0;
        if (trail_rows.at(i).get_int64().get(trail_r) || trail_cols.at(i).get_int64().get(trail_c)) {
            return;
        }
        trail_row[i] = static_cast<int>(trail_r);
        trail_col[i] = static_cast<int>(trail_c);
    }
    progress_ok = true;
}
