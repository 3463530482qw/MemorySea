void Route::load() {
    配置文件.添加("json/pixelDungeon/route.json", "路线配置");
    simdjson::dom::element root = 配置文件.获取("路线配置");
    std::string_view path;
    if (root.at_key("font").get_string().get(path)) {
        throw std::runtime_error("Route::load => font path missing");
    }
    font_face.load(std::string(path));
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    private_read_progress();
    private_read_map();
    private_place_view();
}
