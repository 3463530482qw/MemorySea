void Battle::private_read_item() {
    配置文件.添加("json/规则/item.json", "道具规则");
    simdjson::dom::element root = 配置文件.获取("道具规则");
    simdjson::dom::object table;
    if (root.get_object().get(table)) {
        throw std::runtime_error("Battle::private_read_item => item is not an object");
    }
    item_row.clear();
    for (auto field : table) {
        std::string key(field.key);
        if (key.empty()) {
            throw std::runtime_error("Battle::private_read_item => empty key");
        }
        Item_row row;
        row.key = key;
        row.name = private_text(field.value, "name", "Battle::private_read_item");
        item_row.push_back(row);
    }
}
