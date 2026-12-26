void Prepare::private_read_party() {
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/party.json", error) || error) {
        private_seed_role();
        return;
    }
    配置文件.添加("json/savadata/party.json", "整备携带");
    simdjson::dom::element root = 配置文件.获取("整备携带");
    simdjson::dom::array list;
    if (root.at_key("actor").get_array().get(list) || list.size() == 0) {
        private_seed_role();
        return;
    }
    actor_row.clear();
    for (simdjson::dom::element item : list) {
        std::string_view key;
        std::string_view name;
        if (item.at_key("key").get_string().get(key) || key.empty()) {
            continue;
        }
        if (item.at_key("name").get_string().get(name) || name.empty()) {
            continue;
        }
        Actor_row row;
        row.key = std::string(key);
        row.name = std::string(name);
        row.position = -1;
        int64_t position = -1;
        if (!item.at_key("position").get_int64().get(position)) {
            row.position = static_cast<int>(position);
        }
        actor_row.push_back(row);
        int actor = static_cast<int>(actor_row.size()) - 1;
        private_blank_carry(actor);
        private_read_slots(item, "stance", actor_row[static_cast<size_t>(actor)].stance, stance_cap);
        private_read_slots(item, "technique", actor_row[static_cast<size_t>(actor)].technique, technique_cap);
        private_read_slots(item, "skill_from_technique", actor_row[static_cast<size_t>(actor)].skill_from_technique, skill_from_cap);
        private_read_slots(item, "skill", actor_row[static_cast<size_t>(actor)].skill, skill_cap);
        private_read_slots(item, "item", actor_row[static_cast<size_t>(actor)].item, item_cap);
        private_read_slots(item, "insight", actor_row[static_cast<size_t>(actor)].insight, insight_cap);
        std::string_view text;
        if (!item.at_key("weapon").get_string().get(text)) {
            actor_row[static_cast<size_t>(actor)].weapon = std::string(text);
        }
        if (!item.at_key("armor").get_string().get(text)) {
            actor_row[static_cast<size_t>(actor)].armor = std::string(text);
        }
        if (!item.at_key("trinket").get_string().get(text)) {
            actor_row[static_cast<size_t>(actor)].trinket = std::string(text);
        }
        Actor_row& kept = actor_row[static_cast<size_t>(actor)];
        private_drop_unowned(kept.stance, stance_cap, stance_row);
        private_drop_unowned(kept.technique, technique_cap, technique_row);
        private_drop_unowned(kept.skill_from_technique, skill_from_cap, skill_row);
        private_drop_unowned(kept.skill, skill_cap, skill_row);
        private_drop_unowned(kept.item, item_cap, item_row);
        private_drop_unowned(kept.insight, insight_cap, insight_row);
        private_drop_unowned(&kept.weapon, 1, gear_row);
        private_drop_unowned(&kept.armor, 1, gear_row);
        private_drop_unowned(&kept.trinket, 1, gear_row);
    }
    if (actor_row.empty()) {
        private_seed_role();
        return;
    }
    selected_actor = 0;
}
