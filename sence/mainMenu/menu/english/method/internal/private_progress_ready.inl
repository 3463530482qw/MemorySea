bool Menu::private_progress_ready() {
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/progress.json", error) || error) {
        return false;
    }
    配置文件.添加("json/savadata/progress.json", "路线进度");
    simdjson::dom::element root = 配置文件.获取("路线进度");
    int64_t role = 0;
    int64_t difficulty = 0;
    int64_t stage = 0;
    int64_t row = 0;
    int64_t col = 0;
    bool boss = false;
    if (root.at_key("role").get_int64().get(role) || role < 0 || role > 2) {
        return false;
    }
    if (root.at_key("difficulty").get_int64().get(difficulty) || difficulty < 0 || difficulty > 2) {
        return false;
    }
    if (root.at_key("stage").get_int64().get(stage) || stage < 1 || stage > 5) {
        return false;
    }
    if (root.at_key("here_row").get_int64().get(row) || row < -1 || row >= record_map_height) {
        return false;
    }
    if (root.at_key("here_col").get_int64().get(col) || col < -1 || col >= record_map_width) {
        return false;
    }
    if ((row < 0) != (col < 0)) {
        return false;
    }
    if (root.at_key("here_boss").get_bool().get(boss)) {
        return false;
    }
    simdjson::dom::array trait;
    if (root.at_key("trait").get_array().get(trait) || trait.size() != 3) {
        return false;
    }
    for (simdjson::dom::element item : trait) {
        int64_t value = 0;
        if (item.get_int64().get(value) || value < 0 || value > 1) {
            return false;
        }
    }
    simdjson::dom::array trail_rows;
    simdjson::dom::array trail_cols;
    if (root.at_key("trail_row").get_array().get(trail_rows) || root.at_key("trail_col").get_array().get(trail_cols)) {
        return false;
    }
    if (trail_rows.size() != trail_cols.size() || trail_rows.size() > static_cast<size_t>(record_trail_cap)) {
        return false;
    }
    int64_t last_row = -1;
    int64_t last_col = -1;
    for (size_t i = 0; i < trail_rows.size(); i++) {
        simdjson::dom::element row_el;
        simdjson::dom::element col_el;
        int64_t trail_r = 0;
        int64_t trail_c = 0;
        if (trail_rows.at(i).get(row_el) || trail_cols.at(i).get(col_el)) {
            return false;
        }
        if (row_el.get_int64().get(trail_r) || col_el.get_int64().get(trail_c)) {
            return false;
        }
        bool boss_step = trail_r == record_map_height && trail_c == 0;
        bool cell_step = trail_r >= 0 && trail_r < record_map_height && trail_c >= 0 && trail_c < record_map_width;
        if (!boss_step && !cell_step) {
            return false;
        }
        last_row = trail_r;
        last_col = trail_c;
    }
    if (boss) {
        if (trail_rows.size() == 0 || last_row != record_map_height || last_col != 0) {
            return false;
        }
    } else if (row < 0) {
        if (trail_rows.size() != 0) {
            return false;
        }
    } else if (trail_rows.size() == 0 || last_row != row || last_col != col) {
        return false;
    }
    record_stage = static_cast<int>(stage);
    return true;
}
