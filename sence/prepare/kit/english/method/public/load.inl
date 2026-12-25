void Prepare::load() {
    配置文件.添加("json/prepare/kit.json", "整备配置");
    simdjson::dom::element root = 配置文件.获取("整备配置");
    std::string_view path;
    if (root.at_key("font").get_string().get(path)) {
        throw std::runtime_error("Prepare::load => font path missing");
    }
    font_face.load(std::string(path));
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    private_read_position();
    private_read_named("json/规则/stance.json", "整备姿态", stance_row, true);
    private_read_named("json/规则/technique.json", "整备技巧", technique_row, true);
    private_read_named("json/规则/skill.json", "整备技能", skill_row, true);
    private_read_named("json/规则/item.json", "整备道具", item_row, false);
    private_read_named("json/规则/insight.json", "整备心得", insight_row, false);
    private_read_named("json/规则/equipment.json", "整备装备", gear_row, false);
    private_read_progress();
    private_read_party();
    private_fix_position();
    private_read_enter();
}
