void Prepare::private_seed_role() {
    int index = role_index;
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    std::string key = "role_" + std::to_string(index);
    std::string path = "json/rule/character/" + key + ".json";
    配置文件.添加(path, "整备选角");
    simdjson::dom::element root = 配置文件.获取("整备选角");
    Actor_row row;
    row.key = key;
    row.name = private_text(root, "name", "Prepare::private_seed_role");
    row.position = -1;
    actor_row.clear();
    actor_row.push_back(row);
    private_blank_carry(0);
    selected_actor = 0;
}
