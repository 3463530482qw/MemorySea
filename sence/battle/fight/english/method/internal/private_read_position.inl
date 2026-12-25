void Battle::private_read_position() {
    配置文件.添加("json/规则/position.json", "位置规则");
    simdjson::dom::element root = 配置文件.获取("位置规则");
    for (int slot = 0; slot < slot_count; slot++) {
        simdjson::dom::element item;
        if (root.at_key(slot_key[slot]).get(item)) {
            throw std::runtime_error(std::string("Battle::private_read_position => slot missing: ") + slot_key[slot]);
        }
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
