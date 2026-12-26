void Battle::private_read_hold() {
    const char* side_dir[2]{"json/rule/character/", "json/rule/enemy/"};
    std::vector<int> seen(stance_row.size(), 0);
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            if (!unit_filled[side][slot]) {
                continue;
            }
            std::string path = std::string(side_dir[side]) + unit_key[side][slot] + ".json";
            std::string doc = std::string("单位") + unit_key[side][slot];
            配置文件.添加(path, doc);
            simdjson::dom::element body = 配置文件.获取(doc);
            simdjson::dom::array list;
            if (body.at_key("stance").get_array().get(list)) {
                simdjson::dom::element carry;
                if (body.at_key("carry").get(carry) || carry.at_key("stance").get_array().get(list)) {
                    throw std::runtime_error("Battle::private_read_hold => stance list missing: " + unit_key[side][slot]);
                }
            }
            if (list.size() == 0) {
                throw std::runtime_error("Battle::private_read_hold => stance list empty: " + unit_key[side][slot]);
            }
            bool found = false;
            for (simdjson::dom::element entry : list) {
                std::string_view text;
                if (entry.get_string().get(text) || text.empty()) {
                    throw std::runtime_error("Battle::private_read_hold => stance key missing: " + unit_key[side][slot]);
                }
                std::string stance_key(text);
                int index = private_find_stance(stance_key.c_str());
                if (index < 0) {
                    throw std::runtime_error("Battle::private_read_hold => unknown stance: " + stance_key);
                }
                for (const std::string& owned : stance_list[side][slot]) {
                    if (owned == stance_key) {
                        throw std::runtime_error("Battle::private_read_hold => duplicate stance: " + stance_key);
                    }
                }
                stance_list[side][slot].push_back(stance_key);
                seen[static_cast<size_t>(index)] = 1;
                if (stance_key == stance_now[side][slot]) {
                    found = true;
                }
            }
            if (!found) {
                throw std::runtime_error("Battle::private_read_hold => now not in list: " + stance_now[side][slot]);
            }
        }
    }
    for (int i = 0; i < static_cast<int>(stance_row.size()); i++) {
        if (seen[static_cast<size_t>(i)] == 0) {
            throw std::runtime_error("Battle::private_read_hold => stance not held: " + stance_row[static_cast<size_t>(i)].key);
        }
    }
}
