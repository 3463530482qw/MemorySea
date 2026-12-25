void Prepare::private_read_actor() {
    配置文件.添加("json/规则/unit.json", "整备单位");
    simdjson::dom::element root = 配置文件.获取("整备单位");
    simdjson::dom::element ally;
    if (root.at_key("ally").get(ally)) {
        throw std::runtime_error("Prepare::private_read_actor => ally missing");
    }
    for (int i = 0; i < actor_count; i++) {
        simdjson::dom::element item;
        if (ally.at_key(actor_slot[i]).get(item)) {
            throw std::runtime_error(std::string("Prepare::private_read_actor => slot missing: ") + actor_slot[i]);
        }
        actor_row[i].key = actor_key[i];
        actor_row[i].name = private_text(item, "name", "Prepare::private_read_actor");
        actor_row[i].position = i;
        private_blank_carry(i);
    }
}
