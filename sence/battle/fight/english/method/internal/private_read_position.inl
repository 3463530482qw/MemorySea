void Battle::private_read_position() {
    for (int slot = 0; slot < slot_count; slot++) {
        std::string path = std::string("json/rule/position/") + slot_key[slot] + ".json";
        std::string doc = std::string("位置") + slot_key[slot];
        配置文件.添加(path, doc);
        simdjson::dom::element item = 配置文件.获取(doc);
        std::string_view name;
        std::string_view bonus;
        if (item.at_key("name").get_string().get(name) || item.at_key("bonus").get_string().get(bonus)) {
            throw std::runtime_error(std::string("Battle::private_read_position => name or bonus missing: ") + slot_key[slot]);
        }
        slot_name[slot] = std::string(name);
        bonus_name[slot] = std::string(bonus);
        bonus_value[slot] = private_number(item, "value", "Battle::private_read_position");
    }
}
