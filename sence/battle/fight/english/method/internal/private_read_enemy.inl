void Battle::private_read_enemy() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/enemy", error) || error) {
        throw std::runtime_error("Battle::private_read_enemy => enemy folder missing");
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/enemy", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_enemy => cannot list enemy");
        }
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            paths.push_back(entry.path());
        }
    }
    std::sort(paths.begin(), paths.end());
    int slot = 0;
    for (const std::filesystem::path& path : paths) {
        if (slot >= slot_count) {
            break;
        }
        std::string key = path.stem().string();
        std::string doc = std::string("敌位单位") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        simdjson::dom::array traits;
        simdjson::dom::element carry;
        if (body.at_key("trait").get_array().get(traits) || body.at_key("carry").get(carry)) {
            continue;
        }
        std::vector<std::string> values;
        private_read_strings(carry, "stance", values);
        std::vector<std::string> stances;
        for (const std::string& value : values) {
            if (private_find_stance(value.c_str()) >= 0
                && std::find(stances.begin(), stances.end(), value) == stances.end()) {
                stances.push_back(value);
            }
        }
        if (stances.empty()) {
            continue;
        }
        int at = slot;
        slot += 1;
        unit_filled[side_enemy][at] = true;
        unit_key[side_enemy][at] = key;
        unit_name[side_enemy][at] = private_text(body, "name", "Battle::private_read_enemy");
        private_read_stat(unit_base[side_enemy][at], body);
        unit_base[side_enemy][at].hp_max = std::max(1, static_cast<int>(std::llround(unit_base[side_enemy][at].hp_max * battle_rule.enemy_max_hp_rate)));
        unit_base[side_enemy][at].hp_now = unit_base[side_enemy][at].hp_max;
        unit_stat[side_enemy][at] = unit_base[side_enemy][at];
        stance_list[side_enemy][at] = stances;
        stance_now[side_enemy][at] = stances.front();
        std::vector<std::string> plain;
        private_read_strings(carry, "skill_from_technique", values);
        private_read_strings(carry, "skill", plain);
        values.insert(values.end(), plain.begin(), plain.end());
        for (const std::string& value : values) {
            if (private_find_skill(value.c_str()) >= 0
                && std::find(unit_skill_list[side_enemy][at].begin(), unit_skill_list[side_enemy][at].end(), value) == unit_skill_list[side_enemy][at].end()) {
                unit_skill_list[side_enemy][at].push_back(value);
            }
        }
        private_read_strings(carry, "technique", values);
        for (const std::string& value : values) {
            if (private_find_technique(value.c_str()) >= 0
                && std::find(unit_technique_list[side_enemy][at].begin(), unit_technique_list[side_enemy][at].end(), value) == unit_technique_list[side_enemy][at].end()) {
                unit_technique_list[side_enemy][at].push_back(value);
            }
        }
        private_read_strings(carry, "item", values);
        for (const std::string& value : values) {
            if (unit_item_list[side_enemy][at].size() >= item_battle_cap) {
                break;
            }
            int index = private_find_item(value.c_str());
            if (index >= 0) {
                int item_at = static_cast<int>(unit_item_list[side_enemy][at].size());
                item_uses[side_enemy][at][item_at] = item_row[static_cast<size_t>(index)].max_uses;
                unit_item_list[side_enemy][at].push_back(value);
            }
        }
    }
    if (slot == 0) {
        throw std::runtime_error("Battle::private_read_enemy => no valid enemy");
    }
}
