void Role::load() {
    配置文件.添加("json/roleSelect/role.json", "角色选择配置");
    simdjson::dom::element root = 配置文件.获取("角色选择配置");
    std::string_view path;
    if (root.at_key("font").get_string().get(path)) {
        throw std::runtime_error("Role::load => font path missing");
    }
    font_face.load(std::string(path));
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    forward_right = canvas_w - back_left;
    forward_left = forward_right - (back_right - back_left);
    forward_bottom = back_bottom;
    forward_top = back_top;
}
