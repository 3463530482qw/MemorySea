void Route_make::load() {
    配置文件.添加("json/routeMap/make.json", "路线生成配置");
    simdjson::dom::element root = 配置文件.获取("路线生成配置");
    std::string_view path;
    if (root.at_key("font").get_string().get(path)) {
        throw std::runtime_error("Route_make::load => font path missing");
    }
    font_face.load(std::string(path));
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    base_seed = static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
    if (base_seed == 0) {
        base_seed = 1;
    }
    made_count = 0;
    hold_at = 0.0f;
}
