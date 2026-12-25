bool Menu::private_map_ready(int stage) {
    if (stage < 1 || stage > 5) {
        return false;
    }
    std::string path = "json/routeMap/" + std::to_string(stage) + ".json";
    std::error_code error;
    if (!std::filesystem::exists(path, error) || error) {
        return false;
    }
    配置文件.添加(path, "路线地图");
    simdjson::dom::element root = 配置文件.获取("路线地图");
    int64_t width = 0;
    int64_t height = 0;
    double boss_x = 0.0;
    double boss_y = 0.0;
    if (root.at_key("width").get_int64().get(width) || width != record_map_width) {
        return false;
    }
    if (root.at_key("height").get_int64().get(height) || height != record_map_height) {
        return false;
    }
    if (root.at_key("boss_x").get_double().get(boss_x) || root.at_key("boss_y").get_double().get(boss_y)) {
        return false;
    }
    simdjson::dom::array rows;
    if (root.at_key("row").get_array().get(rows) || rows.size() != static_cast<size_t>(record_map_height)) {
        return false;
    }
    int row = 0;
    for (simdjson::dom::element row_el : rows) {
        if (!private_row_ready(row_el)) {
            return false;
        }
        row += 1;
    }
    return row == record_map_height;
}
