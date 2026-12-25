void Battle::load() {
    配置文件.添加("json/battle/fight.json", "战斗配置");
    simdjson::dom::element root = 配置文件.获取("战斗配置");
    std::string_view path;
    if (root.at_key("font").get_string().get(path)) {
        throw std::runtime_error("Battle::load => font path missing");
    }
    font_face.load(std::string(path));
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    private_read_attribute();
    private_read_position();
    private_read_skill();
    private_read_stance();
    private_read_item();
    private_read_technique();
    private_read_unit();
    private_read_hold();
    private_sum();
    private_order();
    private_place();
    moment_kind = moment_open;
    moment_step = 0;
    moment_side = first_side;
    act_index = 0;
    clock_ready = false;
    phase_span = span_open;
}
