void Battle::private_read_party() {
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/party.json", error) || error) {
        private_seed_party();
    }
    bool ally_filled = false;
    配置文件.添加("json/savadata/party.json", "战位携带");
    simdjson::dom::array actor_list;
    if (配置文件.获取("战位携带").at_key("actor").get_array().get(actor_list)) {
        throw std::runtime_error("Battle::private_read_party => actor missing");
    }
    for (simdjson::dom::element item : actor_list) {
        std::string key = private_text(item, "key", "Battle::private_read_party");
        int64_t position = -1;
        if (item.at_key("position").get_int64().get(position) || position < 0 || position >= slot_count) {
            continue;
        }
        int slot = static_cast<int>(position);
        if (!unit_filled[side_ally][slot]) {
            if (private_find_member(key) < 0) {
                continue;
            }
            std::string path = private_rule_path(key);
            if (path.empty()) {
                throw std::runtime_error("Battle::private_read_party => unknown unit: " + key);
            }
            std::string doc = std::string("战位单位") + key;
            配置文件.添加(path, doc);
            simdjson::dom::element body = 配置文件.获取(doc);
            ally_filled = true;
            unit_filled[side_ally][slot] = true;
            unit_key[side_ally][slot] = key;
            unit_name[side_ally][slot] = private_text(body, "name", "Battle::private_read_party");
            private_read_stat(unit_base[side_ally][slot], body);
            unit_stat[side_ally][slot] = unit_base[side_ally][slot];
            simdjson::dom::element carry;
            if (body.at_key("carry").get(carry)) {
                throw std::runtime_error("Battle::private_read_party => carry missing: " + key);
            }
            std::vector<std::string> values;
            private_read_strings(item, "stance", values);
            if (values.empty()) {
                private_read_strings(carry, "stance", values);
            }
            for (const std::string& value : values) {
                if (private_find_stance(value.c_str()) >= 0
                    && std::find(stance_list[side_ally][slot].begin(), stance_list[side_ally][slot].end(), value) == stance_list[side_ally][slot].end()) {
                    stance_list[side_ally][slot].push_back(value);
                }
            }
            if (!stance_list[side_ally][slot].empty()) {
                stance_now[side_ally][slot] = stance_list[side_ally][slot].front();
            }
            values.clear();
            private_read_strings(item, "skill_from_technique", values);
            std::vector<std::string> plain;
            private_read_strings(item, "skill", plain);
            values.insert(values.end(), plain.begin(), plain.end());
            for (const std::string& value : values) {
                if (private_find_skill(value.c_str()) >= 0
                    && std::find(unit_skill_list[side_ally][slot].begin(), unit_skill_list[side_ally][slot].end(), value) == unit_skill_list[side_ally][slot].end()) {
                    unit_skill_list[side_ally][slot].push_back(value);
                }
            }
            private_read_strings(item, "technique", values);
            for (const std::string& value : values) {
                if (private_find_technique(value.c_str()) >= 0
                    && std::find(unit_technique_list[side_ally][slot].begin(), unit_technique_list[side_ally][slot].end(), value) == unit_technique_list[side_ally][slot].end()) {
                    unit_technique_list[side_ally][slot].push_back(value);
                }
            }
            private_read_strings(item, "item", values);
            for (const std::string& value : values) {
                if (unit_item_list[side_ally][slot].size() >= item_battle_cap) {
                    break;
                }
                int index = private_find_item(value.c_str());
                if (index >= 0) {
                    int at = static_cast<int>(unit_item_list[side_ally][slot].size());
                    item_uses[side_ally][slot][at] = item_row[static_cast<size_t>(index)].max_uses;
                    unit_item_list[side_ally][slot].push_back(value);
                }
            }
            int member_index = private_find_member(key);
            const Collection_member& member = collection_member[static_cast<size_t>(member_index)];
            Unit_stat& stat = unit_stat[side_ally][slot];
            stat.hp_now = std::clamp(member.hp_now, 0, stat.hp_max);
            stat.mp_now = std::clamp(member.mp_now, 0, stat.mp_max);
            stat.decision_now = std::clamp(member.decision_now, 0, stat.decision);
            unit_speed[side_ally][slot] = stat.speed;
        }
    }
    if (!ally_filled) {
        private_seed_party();
        private_read_party();
    }
}
