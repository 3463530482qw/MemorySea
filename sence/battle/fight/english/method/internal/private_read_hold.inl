void Battle::private_read_hold() {
    配置文件.添加("json/规则/hold.json", "姿态挂载");
    simdjson::dom::element root = 配置文件.获取("姿态挂载");
    const char* side_name[2]{"ally", "enemy"};
    std::vector<int> seen(stance_row.size(), 0);
    for (int side = 0; side < side_count; side++) {
        simdjson::dom::element side_el;
        if (root.at_key(side_name[side]).get(side_el)) {
            throw std::runtime_error(std::string("Battle::private_read_hold => side missing: ") + side_name[side]);
        }
        for (int slot = 0; slot < slot_count; slot++) {
            stance_now[side][slot].clear();
            stance_list[side][slot].clear();
            simdjson::dom::element item;
            if (side_el.at_key(slot_key[slot]).get(item)) {
                if (unit_filled[side][slot]) {
                    throw std::runtime_error(std::string("Battle::private_read_hold => hold missing: ") + slot_key[slot]);
                }
                continue;
            }
            if (!unit_filled[side][slot]) {
                throw std::runtime_error(std::string("Battle::private_read_hold => unit missing: ") + slot_key[slot]);
            }
            std::string now = private_text(item, "now", "Battle::private_read_hold");
            simdjson::dom::array list;
            if (item.at_key("list").get_array().get(list) || list.size() == 0) {
                throw std::runtime_error(std::string("Battle::private_read_hold => list missing: ") + slot_key[slot]);
            }
            bool found = false;
            for (simdjson::dom::element entry : list) {
                std::string_view text;
                if (entry.get_string().get(text) || text.empty()) {
                    throw std::runtime_error(std::string("Battle::private_read_hold => stance key missing: ") + slot_key[slot]);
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
                if (stance_key == now) {
                    found = true;
                }
            }
            if (!found) {
                throw std::runtime_error("Battle::private_read_hold => now not in list: " + now);
            }
            stance_now[side][slot] = now;
        }
    }
    for (int i = 0; i < static_cast<int>(stance_row.size()); i++) {
        if (seen[static_cast<size_t>(i)] == 0) {
            throw std::runtime_error("Battle::private_read_hold => stance not held: " + stance_row[static_cast<size_t>(i)].key);
        }
    }
}
