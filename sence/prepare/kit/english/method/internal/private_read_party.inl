void Prepare::private_read_party() {
    actor_row.clear();
    std::error_code error;
    if (std::filesystem::exists("json/savadata/party.json", error) && !error) {
        配置文件.添加("json/savadata/party.json", "整备携带");
        simdjson::dom::array list;
        if (!配置文件.获取("整备携带").at_key("actor").get_array().get(list)) {
            for (simdjson::dom::element item : list) {
                std::string_view key;
                std::string_view name;
                if (item.at_key("key").get_string().get(key) || key.empty()) {
                    continue;
                }
                if (item.at_key("name").get_string().get(name) || name.empty()) {
                    continue;
                }
                if (private_find_learned(std::string(key)) < 0) {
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
            }
        }
    }
    private_append_members();
    private_fix_position();
    private_refresh_owned();
    selected_actor = 0;
    slot_pick = -1;
    catalog_scroll = 0;
    tab = 0;
}
