void Battle::private_read_technique() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/technique", error) || error) {
        throw std::runtime_error("Battle::private_read_technique => technique folder missing");
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/technique", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_technique => cannot list technique");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    technique_row.clear();
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty()) {
            throw std::runtime_error("Battle::private_read_technique => empty key");
        }
        std::string doc = std::string("技巧") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        Technique_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_technique");
        simdjson::dom::object attribute;
        if (!body.at_key("attribute").get_object().get(attribute)) {
            for (auto pair : attribute) {
                std::string stat_key(pair.key);
                if (private_find_stat(stat_key.c_str()) < 0) {
                    throw std::runtime_error("Battle::private_read_technique => unknown attribute: " + stat_key);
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
                    throw std::runtime_error("Battle::private_read_technique => attribute not a number: " + stat_key);
                }
                row.attribute.push_back(change);
            }
        }
        simdjson::dom::array buffs;
        if (!body.at_key("buff").get_array().get(buffs)) {
            for (simdjson::dom::element item : buffs) {
                Skill_buff buff;
                buff.duration = private_number(item, "duration", "Battle::private_read_technique");
                simdjson::dom::object buff_attribute;
                if (item.at_key("attribute").get_object().get(buff_attribute)) {
                    throw std::runtime_error("Battle::private_read_technique => buff attribute missing: " + key);
                }
                for (auto pair : buff_attribute) {
                    std::string stat_key(pair.key);
                    if (private_find_stat(stat_key.c_str()) < 0) {
                        throw std::runtime_error("Battle::private_read_technique => unknown buff attribute: " + stat_key);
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
                        throw std::runtime_error("Battle::private_read_technique => buff attribute not a number: " + stat_key);
                    }
                    buff.attribute.push_back(change);
                }
                row.buff.push_back(buff);
            }
        }
        double rate = 0.0;
        if (!body.at_key("mp_cost_rate").get_double().get(rate)) {
            row.mp_cost_rate = rate;
        }
        if (!body.at_key("final_damage_rate").get_double().get(rate)) {
            row.final_damage_rate = rate;
        }
        if (row.mp_cost_rate < 0.0 || row.final_damage_rate < 0.0) {
            throw std::runtime_error("Battle::private_read_technique => negative coefficient: " + key);
        }
        technique_row.push_back(row);
    }
    if (technique_row.empty()) {
        throw std::runtime_error("Battle::private_read_technique => technique list empty");
    }
}
