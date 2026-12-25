void Prepare::private_read_enter() {
    enter_on = false;
    enter_row = -1;
    enter_col = -1;
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/prepare_enter.json", error) || error) {
        return;
    }
    配置文件.添加("json/savadata/prepare_enter.json", "整备进入");
    simdjson::dom::element root = 配置文件.获取("整备进入");
    int64_t row = -1;
    int64_t col = -1;
    if (root.at_key("row").get_int64().get(row) || root.at_key("col").get_int64().get(col)) {
        return;
    }
    if (row < 0 || row >= map_height || col < 0 || col >= map_width) {
        return;
    }
    enter_row = static_cast<int>(row);
    enter_col = static_cast<int>(col);
    enter_on = true;
}
