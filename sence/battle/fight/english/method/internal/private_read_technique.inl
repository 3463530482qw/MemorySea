void Battle::private_read_technique() {
    配置文件.添加("json/规则/technique.json", "技巧名单");
    simdjson::dom::element root = 配置文件.获取("技巧名单");
    simdjson::dom::object table;
    if (root.get_object().get(table)) {
        throw std::runtime_error("Battle::private_read_technique => technique is not an object");
    }
    technique_row.clear();
    for (auto field : table) {
        std::string key(field.key);
        if (key.empty()) {
            throw std::runtime_error("Battle::private_read_technique => empty key");
        }
        Technique_row row;
        row.key = key;
        row.name = private_text(field.value, "name", "Battle::private_read_technique");
        technique_row.push_back(row);
    }
    if (technique_row.empty()) {
        throw std::runtime_error("Battle::private_read_technique => technique list empty");
    }
}
