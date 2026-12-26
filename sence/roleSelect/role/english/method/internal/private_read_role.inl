void Role::private_read_role() {
    for (int i = 0; i < role_count; i++) {
        std::string key = "role_" + std::to_string(i);
        std::string path = "json/rule/character/" + key + ".json";
        std::string doc = std::string("选角") + key;
        配置文件.添加(path, doc);
        simdjson::dom::element item = 配置文件.获取(doc);
        std::string_view text;
        if (item.at_key("name").get_string().get(text) || text.empty()) {
            throw std::runtime_error("Role::private_read_role => name missing: " + key);
        }
        role_name[i] = std::string(text);
        if (item.at_key("intro").get_string().get(text) || text.empty()) {
            throw std::runtime_error("Role::private_read_role => intro missing: " + key);
        }
        role_intro[i] = std::string(text);
        simdjson::dom::array traits;
        if (item.at_key("trait").get_array().get(traits) || static_cast<int>(traits.size()) != trait_count) {
            throw std::runtime_error("Role::private_read_role => trait missing: " + key);
        }
        int trait = 0;
        for (simdjson::dom::element entry : traits) {
            if (entry.at_key("name").get_string().get(text) || text.empty()) {
                throw std::runtime_error("Role::private_read_role => trait name missing: " + key);
            }
            trait_name[i][trait] = std::string(text);
            simdjson::dom::object attribute;
            if (entry.at_key("attribute").get_object().get(attribute) || attribute.size() == 0) {
                throw std::runtime_error("Role::private_read_role => trait attribute missing: " + key);
            }
            trait += 1;
        }
        const char* color_key[6]{"red", "green", "blue", "shade_red", "shade_green", "shade_blue"};
        uint8_t* color_slot[6]{&role_red[i], &role_green[i], &role_blue[i], &role_shade_red[i], &role_shade_green[i], &role_shade_blue[i]};
        for (int channel = 0; channel < 6; channel++) {
            int64_t value = -1;
            if (item.at_key(color_key[channel]).get_int64().get(value) || value < 0 || value > 255) {
                throw std::runtime_error(std::string("Role::private_read_role => color missing: ") + key);
            }
            *color_slot[channel] = static_cast<uint8_t>(value);
        }
    }
}
