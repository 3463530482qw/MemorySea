void Prepare::private_read_position() {
    for (int slot = 0; slot < position_count; slot++) {
        std::string path = std::string("json/rule/position/") + actor_slot[slot] + ".json";
        std::string doc = std::string("整备位置") + actor_slot[slot];
        配置文件.添加(path, doc);
        simdjson::dom::element item = 配置文件.获取(doc);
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
