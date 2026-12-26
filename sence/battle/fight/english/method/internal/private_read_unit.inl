void Battle::private_read_unit() {
    const char* side_name[2]{"ally", "enemy"};
    const char* side_dir[2]{"json/rule/character/", "json/rule/enemy/"};
    std::error_code error;
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            unit_filled[side][slot] = false;
            unit_key[side][slot].clear();
            unit_name[side][slot].clear();
            unit_speed[side][slot] = 0;
            unit_stat[side][slot] = Unit_stat{};
            stance_now[side][slot].clear();
            stance_list[side][slot].clear();
        }
    }
    if (!std::filesystem::exists("json/savadata/lineup.json", error) || error) {
        throw std::runtime_error("Battle::private_read_unit => lineup missing");
    }
    配置文件.添加("json/savadata/lineup.json", "站位存档");
    simdjson::dom::element root = 配置文件.获取("站位存档");
    for (int side = 0; side < side_count; side++) {
        simdjson::dom::array list;
        if (root.at_key(side_name[side]).get_array().get(list)) {
            throw std::runtime_error(std::string("Battle::private_read_unit => side missing: ") + side_name[side]);
        }
        for (simdjson::dom::element item : list) {
            std::string key = private_text(item, "key", "Battle::private_read_unit");
            std::string stance = private_text(item, "stance", "Battle::private_read_unit");
            int64_t position = -1;
            if (item.at_key("position").get_int64().get(position) || position < 0 || position >= slot_count) {
                throw std::runtime_error("Battle::private_read_unit => position missing: " + key);
            }
            int slot = static_cast<int>(position);
            if (unit_filled[side][slot]) {
                throw std::runtime_error("Battle::private_read_unit => duplicate position: " + key);
            }
            std::string path = std::string(side_dir[side]) + key + ".json";
            std::string doc = std::string("单位") + key;
            配置文件.添加(path, doc);
            simdjson::dom::element body = 配置文件.获取(doc);
            unit_filled[side][slot] = true;
            unit_key[side][slot] = key;
            unit_name[side][slot] = private_text(body, "name", "Battle::private_read_unit");
            private_read_stat(unit_stat[side][slot], body);
            unit_speed[side][slot] = unit_stat[side][slot].speed;
            stance_now[side][slot] = stance;
        }
    }
}
