void Battle::private_read_stance() {
    配置文件.添加("json/规则/stance.json", "姿态规则");
    simdjson::dom::element root = 配置文件.获取("姿态规则");
    simdjson::dom::object table;
    if (root.get_object().get(table)) {
        throw std::runtime_error("Battle::private_read_stance => stance is not an object");
    }
    stance_row.clear();
    for (auto field : table) {
        std::string key(field.key);
        if (key.empty() || private_find_stance(key.c_str()) >= 0) {
            throw std::runtime_error("Battle::private_read_stance => duplicate key: " + key);
        }
        Stance_row row;
        row.key = key;
        row.name = private_text(field.value, "name", "Battle::private_read_stance");
        simdjson::dom::object attr;
        if (field.value.at_key("attribute").get_object().get(attr)) {
            throw std::runtime_error("Battle::private_read_stance => attribute missing: " + key);
        }
        for (auto pair : attr) {
            std::string stat_key(pair.key);
            if (private_find_stat(stat_key.c_str()) < 0) {
                throw std::runtime_error("Battle::private_read_stance => unknown attribute: " + stat_key);
            }
            int64_t as_int = 0;
            double as_double = 0.0;
            int value = 0;
            if (!pair.value.get_int64().get(as_int)) {
                value = static_cast<int>(as_int);
            } else if (!pair.value.get_double().get(as_double)) {
                value = static_cast<int>(as_double);
            } else {
                throw std::runtime_error("Battle::private_read_stance => attribute not a number: " + stat_key);
            }
            Stance_change change;
            change.key = stat_key;
            change.value = value;
            row.attribute.push_back(change);
        }
        simdjson::dom::array list;
        if (field.value.at_key("skill").get_array().get(list) || list.size() == 0) {
            throw std::runtime_error("Battle::private_read_stance => skill group missing: " + key);
        }
        for (simdjson::dom::element entry : list) {
            std::string_view text;
            if (entry.get_string().get(text) || text.empty()) {
                throw std::runtime_error("Battle::private_read_stance => skill key missing: " + key);
            }
            std::string skill_key(text);
            if (private_find_skill(skill_key.c_str()) < 0) {
                throw std::runtime_error("Battle::private_read_stance => unknown skill: " + skill_key);
            }
            for (const std::string& owned : row.skill_key) {
                if (owned == skill_key) {
                    throw std::runtime_error("Battle::private_read_stance => duplicate skill: " + skill_key);
                }
            }
            row.skill_key.push_back(skill_key);
        }
        stance_row.push_back(row);
    }
    if (stance_row.empty()) {
        throw std::runtime_error("Battle::private_read_stance => stance list empty");
    }
    std::vector<int> seen(skill_row.size(), 0);
    for (const Stance_row& row : stance_row) {
        for (const std::string& skill_key : row.skill_key) {
            seen[static_cast<size_t>(private_find_skill(skill_key.c_str()))] = 1;
        }
    }
    for (int i = 0; i < static_cast<int>(skill_row.size()); i++) {
        if (seen[static_cast<size_t>(i)] == 0) {
            throw std::runtime_error("Battle::private_read_stance => skill not in a stance: " + skill_row[static_cast<size_t>(i)].key);
        }
    }
}
