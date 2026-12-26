void Prepare::private_seed_role() {
    int index = role_index;
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    std::string key = "role_" + std::to_string(index);
    std::string path = "json/rule/character/" + key + ".json";
    配置文件.添加(path, "整备选角");
    simdjson::dom::element root = 配置文件.获取("整备选角");
    Actor_row row;
    row.key = key;
    row.name = private_text(root, "name", "Prepare::private_seed_role");
    row.position = -1;
    actor_row.clear();
    actor_row.push_back(row);
    private_blank_carry(0);
    simdjson::dom::element carry;
    if (root.at_key("carry").get(carry)) {
        throw std::runtime_error("Prepare::private_seed_role => carry missing");
    }
    Actor_row& seeded = actor_row[0];
    private_read_slots(carry, "stance", seeded.stance, stance_cap);
    private_read_slots(carry, "technique", seeded.technique, technique_cap);
    private_read_slots(carry, "skill_from_technique", seeded.skill_from_technique, skill_from_cap);
    private_read_slots(carry, "skill", seeded.skill, skill_cap);
    private_read_slots(carry, "item", seeded.item, item_cap);
    private_read_slots(carry, "insight", seeded.insight, insight_cap);
    std::string_view text;
    if (!carry.at_key("weapon").get_string().get(text)) {
        seeded.weapon = std::string(text);
    }
    if (!carry.at_key("armor").get_string().get(text)) {
        seeded.armor = std::string(text);
    }
    if (!carry.at_key("trinket").get_string().get(text)) {
        seeded.trinket = std::string(text);
    }
    selected_actor = 0;
}
