void Menu::load() {
    配置文件.添加("json/mainMenu/menu.json", "主菜单配置");
    simdjson::dom::element root = 配置文件.获取("主菜单配置");
    std::string_view path;
    if (root.at_key("font").get_string().get(path)) {
        throw std::runtime_error("Menu::load => font path missing");
    }
    font_face.load(std::string(path));
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
}
