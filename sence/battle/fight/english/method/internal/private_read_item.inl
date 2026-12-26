void Battle::private_read_item() {
    item_row.clear();
    std::error_code error;
    if (!std::filesystem::exists("json/rule/item", error) || error) {
        return;
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/item", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_item => cannot list items");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty()) {
            throw std::runtime_error("Battle::private_read_item => empty key");
        }
        std::string doc = std::string("道具") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        Item_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_item");
        row.penalty = private_number(body, "penalty", "Battle::private_read_item");
        row.penalty_cap = private_number(body, "penalty_cap", "Battle::private_read_item");
        row.range = private_number(body, "range", "Battle::private_read_item");
        row.damage_rate = private_number(body, "damage_rate", "Battle::private_read_item");
        row.hit_rate = private_number(body, "hit_rate", "Battle::private_read_item");
        row.element_rate = private_number(body, "element_rate", "Battle::private_read_item");
        row.mp_cost = private_number(body, "mp_cost", "Battle::private_read_item");
        row.decision_cost = private_number(body, "decision_cost", "Battle::private_read_item");
        row.max_uses = private_number(body, "max_uses", "Battle::private_read_item");
        if (row.penalty < 0 || row.penalty > row.penalty_cap || row.max_uses <= 0) {
            throw std::runtime_error("Battle::private_read_item => invalid limit: " + key);
        }
        if (row.mp_cost < 0 || row.decision_cost < 0) {
            throw std::runtime_error("Battle::private_read_item => cost negative: " + key);
        }
        std::string_view target;
        if (!body.at_key("target").get_string().get(target) && !target.empty()) {
            row.target = std::string(target);
        }
        simdjson::dom::object attribute;
        if (body.at_key("attribute").get_object().get(attribute)) {
            throw std::runtime_error("Battle::private_read_item => attribute missing: " + key);
        }
        for (auto pair : attribute) {
            std::string stat_key(pair.key);
            if (private_find_stat(stat_key.c_str()) < 0) {
                throw std::runtime_error("Battle::private_read_item => unknown attribute: " + stat_key);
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
                throw std::runtime_error("Battle::private_read_item => attribute not a number: " + stat_key);
            }
            row.attribute.push_back(change);
        }
        simdjson::dom::array buffs;
        if (!body.at_key("buff").get_array().get(buffs)) {
            for (simdjson::dom::element item : buffs) {
                Skill_buff buff;
                buff.duration = private_number(item, "duration", "Battle::private_read_item");
                simdjson::dom::object buff_attribute;
                if (item.at_key("attribute").get_object().get(buff_attribute)) {
                    throw std::runtime_error("Battle::private_read_item => buff attribute missing: " + key);
                }
                for (auto pair : buff_attribute) {
                    std::string stat_key(pair.key);
                    if (private_find_stat(stat_key.c_str()) < 0) {
                        throw std::runtime_error("Battle::private_read_item => unknown buff attribute: " + stat_key);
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
                        throw std::runtime_error("Battle::private_read_item => buff attribute not a number: " + stat_key);
                    }
                    buff.attribute.push_back(change);
                }
                row.buff.push_back(buff);
            }
        }
        item_row.push_back(row);
    }
}
