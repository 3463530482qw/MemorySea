void Prepare::private_read_owned() {
    stance_row.clear();
    technique_row.clear();
    skill_row.clear();
    item_row.clear();
    insight_row.clear();
    gear_row.clear();
    int index = role_index;
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    std::string path = std::string("json/rule/character/role_") + std::to_string(index) + ".json";
    配置文件.添加(path, "整备角色拥有");
    simdjson::dom::element root = 配置文件.获取("整备角色拥有");
    simdjson::dom::element carry;
    if (root.at_key("carry").get(carry)) {
        throw std::runtime_error("Prepare::private_read_owned => carry missing");
    }
    private_read_owned_list(carry, "stance", "stance", stance_row);
    private_read_owned_list(carry, "technique", "technique", technique_row);
    private_read_owned_list(carry, "skill_from_technique", "skill", skill_row);
    private_read_owned_list(carry, "skill", "skill", skill_row);
    private_read_owned_list(carry, "item", "item", item_row);
    private_read_owned_list(carry, "insight", "insight", insight_row);
}
