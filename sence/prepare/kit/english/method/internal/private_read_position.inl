void Prepare::private_read_position() {
    配置文件.添加("json/规则/position.json", "整备位置");
    simdjson::dom::element root = 配置文件.获取("整备位置");
    for (int slot = 0; slot < position_count; slot++) {
        simdjson::dom::element item;
        if (root.at_key(actor_slot[slot]).get(item)) {
            throw std::runtime_error(std::string("Prepare::private_read_position => slot missing: ") + actor_slot[slot]);
        }
        position_row[slot].key = actor_slot[slot];
        position_row[slot].name = private_text(item, "name", "Prepare::private_read_position");
        position_row[slot].bonus = private_text(item, "bonus", "Prepare::private_read_position");
        int64_t value = 0;
        if (item.at_key("value").get_int64().get(value)) {
            throw std::runtime_error(std::string("Prepare::private_read_position => value missing: ") + actor_slot[slot]);
        }
        position_row[slot].value = static_cast<int>(value);
    }
}
