void Battle::private_read_buff() {
    for (int slot = 0; slot < slot_count; slot++) {
        buff_change[slot].clear();
    }
    std::error_code error;
    if (!std::filesystem::exists("json/rule/buff/position.json", error) || error) {
        return;
    }
    配置文件.添加("json/rule/buff/position.json", "位置属性改动");
    simdjson::dom::element root = 配置文件.获取("位置属性改动");
    simdjson::dom::object positions;
    if (root.get_object().get(positions)) {
        throw std::runtime_error("Battle::private_read_buff => position map missing");
    }
    for (auto position_pair : positions) {
        std::string position_key(position_pair.key);
        int slot = -1;
        for (int i = 0; i < slot_count; i++) {
            if (position_key == slot_key[i]) {
                slot = i;
            }
        }
        if (slot < 0) {
            throw std::runtime_error("Battle::private_read_buff => unknown position: " + position_key);
        }
        simdjson::dom::object attr;
        if (position_pair.value.get_object().get(attr)) {
            throw std::runtime_error("Battle::private_read_buff => attribute change missing: " + position_key);
        }
        for (auto pair : attr) {
            std::string stat_key(pair.key);
            if (private_find_stat(stat_key.c_str()) < 0) {
                throw std::runtime_error("Battle::private_read_buff => unknown attribute: " + stat_key);
            }
            int64_t as_int = 0;
            double as_double = 0.0;
            Stance_change change;
            change.key = stat_key;
            if (!pair.value.get_int64().get(as_int)) {
                change.value = static_cast<int>(as_int);
            } else if (!pair.value.get_double().get(as_double)) {
                change.value = static_cast<int>(as_double);
            } else {
                throw std::runtime_error("Battle::private_read_buff => attribute not a number: " + stat_key);
            }
            buff_change[slot].push_back(change);
        }
    }
}
