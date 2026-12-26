void Battle::private_read_stance() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/stance", error) || error) {
        throw std::runtime_error("Battle::private_read_stance => stance folder missing");
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/stance", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_stance => cannot list stance");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    stance_row.clear();
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty() || private_find_stance(key.c_str()) >= 0) {
            throw std::runtime_error("Battle::private_read_stance => duplicate key: " + key);
        }
        std::string doc = std::string("姿态") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        Stance_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_stance");
        simdjson::dom::object attr;
        if (body.at_key("attribute").get_object().get(attr)) {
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
        int64_t number = 0;
        if (!body.at_key("decision_cost").get_int64().get(number)) {
            row.decision_cost = static_cast<int>(number);
        }
        if (row.decision_cost < 0) {
            throw std::runtime_error("Battle::private_read_stance => decision cost negative: " + key);
        }
        simdjson::dom::array buffs;
        if (!body.at_key("buff").get_array().get(buffs)) {
            for (simdjson::dom::element item : buffs) {
                Skill_buff buff;
                buff.duration = private_number(item, "duration", "Battle::private_read_stance");
                simdjson::dom::object buff_attribute;
                if (item.at_key("attribute").get_object().get(buff_attribute)) {
                    throw std::runtime_error("Battle::private_read_stance => buff attribute missing: " + key);
                }
                for (auto pair : buff_attribute) {
                    std::string stat_key(pair.key);
                    if (private_find_stat(stat_key.c_str()) < 0) {
                        throw std::runtime_error("Battle::private_read_stance => unknown buff attribute: " + stat_key);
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
                        throw std::runtime_error("Battle::private_read_stance => buff attribute not a number: " + stat_key);
                    }
                    buff.attribute.push_back(change);
                }
                row.buff.push_back(buff);
            }
        }
        std::string_view switch_text;
        if (!body.at_key("switch_skill").get_string().get(switch_text) && !switch_text.empty()) {
            row.switch_skill = std::string(switch_text);
            if (private_find_skill(row.switch_skill.c_str()) < 0) {
                throw std::runtime_error("Battle::private_read_stance => unknown switch skill: " + row.switch_skill);
            }
        }
        simdjson::dom::array list;
        if (body.at_key("skill").get_array().get(list) || list.size() == 0) {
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
        if (!row.switch_skill.empty()) {
            bool listed = false;
            for (const std::string& skill_key : row.skill_key) {
                if (skill_key == row.switch_skill) {
                    listed = true;
                    break;
                }
            }
            if (!listed) {
                throw std::runtime_error("Battle::private_read_stance => switch skill not in stance: " + row.switch_skill);
            }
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
