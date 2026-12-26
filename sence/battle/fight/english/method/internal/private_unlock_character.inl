bool Battle::private_unlock_character(const std::string& key) {
    if (private_find_member(key) >= 0) {
        return false;
    }
    std::string path = private_rule_path(key);
    if (path.empty()) {
        return false;
    }
    std::string doc = std::string("战利角色") + key;
    配置文件.添加(path, doc);
    simdjson::dom::element body = 配置文件.获取(doc);
    Collection_member member = private_collection_member(body, key);
    simdjson::dom::element carry;
    if (!body.at_key("carry").get(carry)) {
        std::vector<std::string> values;
        private_read_strings(carry, "item", values);
        for (const std::string& value : values) {
            if (private_find_item(value.c_str()) >= 0) {
                collection_item.push_back(value);
            }
        }
    }
    collection_member.push_back(member);
    return true;
}
