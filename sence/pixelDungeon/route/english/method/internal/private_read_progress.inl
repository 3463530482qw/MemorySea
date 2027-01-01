void Route::private_read_progress() {
    stage_index = 1;
    role_index = 0;
    difficulty_index = 1;
    trait_index[0] = 0;
    trait_index[1] = 0;
    trait_index[2] = 0;
    here_row = -1;
    here_col = -1;
    here_boss = false;
    run_cleared = false;
    ending_open = false;
    arrival_pending = false;
    arrived_at = -1.0f;
    trail_count = 0;
    saved_at = -1.0f;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            node_stepped[row][col] = false;
        }
    }
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/progress.json", error)) {
        return;
    }
    配置文件.添加("json/savadata/progress.json", "路线进度");
    simdjson::dom::element root = 配置文件.获取("路线进度");
    int64_t role = 0;
    int64_t difficulty = 1;
    int64_t stage = 1;
    int64_t row = -1;
    int64_t col = -1;
    bool boss = false;
    if (root.at_key("role").get_int64().get(role) || root.at_key("difficulty").get_int64().get(difficulty)) {
        throw std::runtime_error("Route::private_read_progress => role missing");
    }
    if (root.at_key("stage").get_int64().get(stage) || root.at_key("here_row").get_int64().get(row)) {
        throw std::runtime_error("Route::private_read_progress => stage missing");
    }
    if (root.at_key("here_col").get_int64().get(col) || root.at_key("here_boss").get_bool().get(boss)) {
        throw std::runtime_error("Route::private_read_progress => position missing");
    }
    simdjson::dom::array trait;
    simdjson::dom::array trail_rows;
    simdjson::dom::array trail_cols;
    if (root.at_key("trait").get_array().get(trait)) {
        throw std::runtime_error("Route::private_read_progress => trait missing");
    }
    if (root.at_key("trail_row").get_array().get(trail_rows) || root.at_key("trail_col").get_array().get(trail_cols)) {
        throw std::runtime_error("Route::private_read_progress => trail missing");
    }
    if (role < 0) {
        role = 0;
    }
    if (role > 2) {
        role = 2;
    }
    if (difficulty < 0) {
        difficulty = 0;
    }
    if (difficulty > 2) {
        difficulty = 2;
    }
    if (stage < 1) {
        stage = 1;
    }
    if (stage > 5) {
        stage = 5;
    }
    role_index = static_cast<int>(role);
    difficulty_index = static_cast<int>(difficulty);
    stage_index = static_cast<int>(stage);
    here_row = static_cast<int>(row);
    here_col = static_cast<int>(col);
    here_boss = boss;
    bool cleared = false;
    if (!root.at_key("cleared").get_bool().get(cleared)) {
        run_cleared = cleared;
    }
    ending_open = run_cleared;
    int trait_i = 0;
    for (simdjson::dom::element item : trait) {
        if (trait_i >= 3) {
            break;
        }
        int64_t value = 0;
        if (item.get_int64().get(value)) {
            throw std::runtime_error("Route::private_read_progress => trait is not an int");
        }
        if (value < 0) {
            value = 0;
        }
        if (value > 1) {
            value = 1;
        }
        trait_index[trait_i] = static_cast<int>(value);
        trait_i += 1;
    }
    size_t trail_n = trail_rows.size();
    if (trail_cols.size() < trail_n) {
        trail_n = trail_cols.size();
    }
    if (trail_n > 16) {
        trail_n = 16;
    }
    for (size_t i = 0; i < trail_n; i++) {
        simdjson::dom::element row_el;
        simdjson::dom::element col_el;
        int64_t trail_r = 0;
        int64_t trail_c = 0;
        if (trail_rows.at(i).get(row_el) || trail_cols.at(i).get(col_el)) {
            throw std::runtime_error("Route::private_read_progress => trail entry missing");
        }
        if (row_el.get_int64().get(trail_r) || col_el.get_int64().get(trail_c)) {
            throw std::runtime_error("Route::private_read_progress => trail is not an int");
        }
        trail_row[i] = static_cast<int>(trail_r);
        trail_col[i] = static_cast<int>(trail_c);
        if (trail_row[i] >= 0 && trail_row[i] < map_height && trail_col[i] >= 0 && trail_col[i] < map_width) {
            node_stepped[trail_row[i]][trail_col[i]] = true;
        }
    }
    trail_count = static_cast<int>(trail_n);
}
