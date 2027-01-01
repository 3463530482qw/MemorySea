void Menu::private_read_setting() {
    setting_full = false;
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/setting.json", error) || error) {
        return;
    }
    配置文件.添加("json/savadata/setting.json", "画面设置");
    simdjson::dom::element root = 配置文件.获取("画面设置");
    bool full = false;
    if (!root.at_key("fullscreen").get_bool().get(full)) {
        setting_full = full;
    }
}
