void Battle::private_read_attribute() {
    配置文件.添加("json/规则/attribute.json", "属性规则");
    simdjson::dom::element root = 配置文件.获取("属性规则");
    simdjson::dom::object table;
    if (root.get_object().get(table)) {
        throw std::runtime_error("Battle::private_read_attribute => attribute is not an object");
    }
    bool seen[stat_field_count]{};
    int count = 0;
    for (auto field : table) {
        int index = private_find_stat(std::string(field.key).c_str());
        if (index < 0) {
            throw std::runtime_error(std::string("Battle::private_read_attribute => unknown key: ") + std::string(field.key));
        }
        if (seen[index]) {
            throw std::runtime_error(std::string("Battle::private_read_attribute => duplicate key: ") + stat_field[index].key);
        }
        seen[index] = true;
        count += 1;
        std::string_view name;
        std::string_view kind;
        std::string_view start;
        if (field.value.at_key("name").get_string().get(name) || name.empty()) {
            throw std::runtime_error(std::string("Battle::private_read_attribute => name missing: ") + stat_field[index].key);
        }
        if (field.value.at_key("kind").get_string().get(kind) || kind != stat_field[index].kind) {
            throw std::runtime_error(std::string("Battle::private_read_attribute => kind mismatch: ") + stat_field[index].key);
        }
        if (field.value.at_key("start").get_string().get(start) || start != stat_field[index].start) {
            throw std::runtime_error(std::string("Battle::private_read_attribute => start mismatch: ") + stat_field[index].key);
        }
    }
    if (count != stat_field_count) {
        throw std::runtime_error("Battle::private_read_attribute => field count mismatch");
    }
}
