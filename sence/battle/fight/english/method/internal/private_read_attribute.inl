void Battle::private_read_attribute() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/attribute", error) || error) {
        throw std::runtime_error("Battle::private_read_attribute => attribute folder missing");
    }
    bool seen[stat_field_count]{};
    int count = 0;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/attribute", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_attribute => cannot list attribute");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        std::string key = entry.path().stem().string();
        int index = private_find_stat(key.c_str());
        if (index < 0) {
            throw std::runtime_error("Battle::private_read_attribute => unknown key: " + key);
        }
        if (seen[index]) {
            throw std::runtime_error(std::string("Battle::private_read_attribute => duplicate key: ") + stat_field[index].key);
        }
        seen[index] = true;
        count += 1;
        std::string doc = std::string("属性") + key;
        配置文件.添加(entry.path().generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        std::string_view name;
        std::string_view kind;
        std::string_view start;
        if (body.at_key("name").get_string().get(name) || name.empty()) {
            throw std::runtime_error("Battle::private_read_attribute => name missing: " + key);
        }
        if (body.at_key("kind").get_string().get(kind) || kind != stat_field[index].kind) {
            throw std::runtime_error("Battle::private_read_attribute => kind mismatch: " + key);
        }
        if (body.at_key("start").get_string().get(start) || start != stat_field[index].start) {
            throw std::runtime_error("Battle::private_read_attribute => start mismatch: " + key);
        }
        stat_label[index] = std::string(name);
    }
    if (count != stat_field_count) {
        throw std::runtime_error("Battle::private_read_attribute => field count mismatch");
    }
}
