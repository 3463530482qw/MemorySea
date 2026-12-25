void Battle::private_read_skill() {
    配置文件.添加("json/规则/skill.json", "技能规则");
    simdjson::dom::element root = 配置文件.获取("技能规则");
    simdjson::dom::object table;
    if (root.get_object().get(table)) {
        throw std::runtime_error("Battle::private_read_skill => skill is not an object");
    }
    skill_row.clear();
    for (auto field : table) {
        std::string key(field.key);
        if (key.empty() || private_find_skill(key.c_str()) >= 0) {
            throw std::runtime_error("Battle::private_read_skill => duplicate key: " + key);
        }
        int penalty = private_number(field.value, "penalty", "Battle::private_read_skill");
        int cap = private_number(field.value, "penalty_cap", "Battle::private_read_skill");
        if (cap != skill_penalty_cap || penalty < 0 || penalty > cap) {
            throw std::runtime_error("Battle::private_read_skill => penalty out of range: " + key);
        }
        Skill_row row;
        row.key = key;
        row.name = private_text(field.value, "name", "Battle::private_read_skill");
        row.penalty = penalty;
        row.penalty_cap = cap;
        skill_row.push_back(row);
    }
    if (skill_row.empty()) {
        throw std::runtime_error("Battle::private_read_skill => skill list empty");
    }
}
