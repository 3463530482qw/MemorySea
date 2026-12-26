void Battle::private_read_skill() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/skill", error) || error) {
        throw std::runtime_error("Battle::private_read_skill => skill folder missing");
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/skill", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_skill => cannot list skill");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    skill_row.clear();
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty() || private_find_skill(key.c_str()) >= 0) {
            throw std::runtime_error("Battle::private_read_skill => duplicate key: " + key);
        }
        std::string doc = std::string("技能") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        int penalty = private_number(body, "penalty", "Battle::private_read_skill");
        int cap = private_number(body, "penalty_cap", "Battle::private_read_skill");
        if (cap != skill_penalty_cap || penalty < 0 || penalty > cap) {
            throw std::runtime_error("Battle::private_read_skill => penalty out of range: " + key);
        }
        Skill_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_skill");
        row.penalty = penalty;
        row.penalty_cap = cap;
        int64_t number = 0;
        if (!body.at_key("range").get_int64().get(number)) {
            row.range = static_cast<int>(number);
        }
        if (!body.at_key("damage_rate").get_int64().get(number)) {
            row.damage_rate = static_cast<int>(number);
        }
        if (!body.at_key("hit_rate").get_int64().get(number)) {
            row.hit_rate = static_cast<int>(number);
        }
        if (!body.at_key("element_rate").get_int64().get(number)) {
            row.element_rate = static_cast<int>(number);
        }
        if (!body.at_key("mp_cost").get_int64().get(number)) {
            row.mp_cost = static_cast<int>(number);
        }
        if (!body.at_key("decision_cost").get_int64().get(number)) {
            row.decision_cost = static_cast<int>(number);
        }
        if (row.mp_cost < 0 || row.decision_cost < 0) {
            throw std::runtime_error("Battle::private_read_skill => cost negative: " + key);
        }
        std::string_view target;
        if (!body.at_key("target").get_string().get(target) && !target.empty()) {
            row.target = std::string(target);
        }
        simdjson::dom::array buffs;
        if (!body.at_key("buff").get_array().get(buffs)) {
            for (simdjson::dom::element item : buffs) {
                Skill_buff buff;
                buff.duration = private_number(item, "duration", "Battle::private_read_skill");
                simdjson::dom::object attribute;
                if (item.at_key("attribute").get_object().get(attribute)) {
                    throw std::runtime_error("Battle::private_read_skill => buff attribute missing: " + key);
                }
                for (auto pair : attribute) {
                    std::string stat_key(pair.key);
                    if (private_find_stat(stat_key.c_str()) < 0) {
                        throw std::runtime_error("Battle::private_read_skill => unknown buff attribute: " + stat_key);
                    }
                    int64_t as_int = 0;
                    double as_double = 0.0;
                    Stance_change change;
                    change.key = stat_key;
                    if (!pair.value.get_int64().get(as_int)) {
                        change.value = static_cast<int>(as_int);
                    } else if (!pair.value.get_double().get(as_double)) {
                        change.value = static_cast<int>(as_double);
                    } else {
                        throw std::runtime_error("Battle::private_read_skill => buff attribute not a number: " + stat_key);
                    }
                    buff.attribute.push_back(change);
                }
                row.buff.push_back(buff);
            }
        }
        skill_row.push_back(row);
    }
    if (skill_row.empty()) {
        throw std::runtime_error("Battle::private_read_skill => skill list empty");
    }
}
