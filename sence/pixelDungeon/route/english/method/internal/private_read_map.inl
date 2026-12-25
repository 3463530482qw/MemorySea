void Route::private_read_map() {
    if (stage_index < 1 || stage_index > 5) {
        throw std::runtime_error("Route::private_read_map => stage out of range");
    }
    std::string path = "json/routeMap/" + std::to_string(stage_index) + ".json";
    配置文件.添加(path, "路线地图");
    simdjson::dom::element root = 配置文件.获取("路线地图");
    int64_t width = 0;
    int64_t height = 0;
    double boss_x = 0.0;
    double boss_y = 0.0;
    if (root.at_key("width").get_int64().get(width) || width != map_width) {
        throw std::runtime_error("Route::private_read_map => width mismatch");
    }
    if (root.at_key("height").get_int64().get(height) || height != map_height) {
        throw std::runtime_error("Route::private_read_map => height mismatch");
    }
    if (root.at_key("boss_x").get_double().get(boss_x) || root.at_key("boss_y").get_double().get(boss_y)) {
        throw std::runtime_error("Route::private_read_map => boss position missing");
    }
    boss_px = static_cast<float>(boss_x);
    boss_py = static_cast<float>(boss_y);
    simdjson::dom::array rows;
    if (root.at_key("row").get_array().get(rows)) {
        throw std::runtime_error("Route::private_read_map => row missing");
    }
    private_clear_graph();
    int row = 0;
    for (simdjson::dom::element row_el : rows) {
        if (row >= map_height) {
            break;
        }
        private_read_row(row, row_el);
        row += 1;
    }
    if (row != map_height) {
        throw std::runtime_error("Route::private_read_map => row count mismatch");
    }
}
