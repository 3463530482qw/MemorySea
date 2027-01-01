int Route::private_stat_cap(const std::string& key, const char* field) {
    std::error_code error;
    std::string path = "json/rule/character/" + key + ".json";
    if (!std::filesystem::exists(path, error) || error) {
        path = "json/rule/enemy/" + key + ".json";
        error.clear();
        if (!std::filesystem::exists(path, error) || error) {
            return -1;
        }
    }
    配置文件.添加(path, "路线上限");
    simdjson::dom::element root = 配置文件.获取("路线上限");
    simdjson::dom::element stats = root;
    simdjson::dom::array traits;
    if (!root.at_key("trait").get_array().get(traits) && traits.size() > 0) {
        int which = 0;
        if (key == "role_" + std::to_string(role_index) && role_index >= 0 && role_index < 3) {
            which = trait_index[role_index];
        }
        if (which < 0 || which >= static_cast<int>(traits.size())) {
            which = 0;
        }
        simdjson::dom::element trait;
        simdjson::dom::element attribute;
        if (!traits.at(static_cast<size_t>(which)).get(trait) && !trait.at_key("attribute").get(attribute)) {
            stats = attribute;
        }
    }
    int64_t number = 0;
    if (stats.at_key(field).get_int64().get(number) || number < 0) {
        return -1;
    }
    return static_cast<int>(number);
}
