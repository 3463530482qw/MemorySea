void Battle::private_read_collection() {
    collection_member.clear();
    collection_book.clear();
    collection_item.clear();
    collection_currency = 0;
    std::error_code error;
    if (std::filesystem::exists("json/savadata/collection.json", error) && !error) {
        配置文件.添加("json/savadata/collection.json", "战利收集");
        simdjson::dom::element root = 配置文件.获取("战利收集");
        int64_t currency = 0;
        if (!root.at_key("currency").get_int64().get(currency)) {
            collection_currency = currency;
        }
        private_read_strings(root, "item", collection_item);
        simdjson::dom::array list;
        if (!root.at_key("member").get_array().get(list)) {
            for (simdjson::dom::element item : list) {
                std::string key = private_text(item, "key", "Battle::private_read_collection");
                Collection_member member;
                member.key = key;
                int64_t number = 0;
                if (!item.at_key("hp_now").get_int64().get(number)) {
                    member.hp_now = static_cast<int>(number);
                }
                if (!item.at_key("mp_now").get_int64().get(number)) {
                    member.mp_now = static_cast<int>(number);
                }
                if (!item.at_key("decision_now").get_int64().get(number)) {
                    member.decision_now = static_cast<int>(number);
                }
                private_read_strings(item, "stance", member.stance);
                private_read_strings(item, "technique", member.technique);
                private_read_strings(item, "skill", member.skill);
                if (private_find_member(key) >= 0) {
                    throw std::runtime_error("Battle::private_read_collection => duplicate member: " + key);
                }
                collection_member.push_back(member);
            }
        }
        if (!root.at_key("book").get_array().get(list)) {
            for (simdjson::dom::element item : list) {
                Collection_book book;
                book.kind = private_text(item, "kind", "Battle::private_read_collection");
                book.key = private_text(item, "key", "Battle::private_read_collection");
                collection_book.push_back(book);
            }
        }
        return;
    }
    int role = 0;
    error.clear();
    if (std::filesystem::exists("json/savadata/progress.json", error) && !error) {
        配置文件.添加("json/savadata/progress.json", "战局入口进度");
        int64_t number = 0;
        if (!配置文件.获取("战局入口进度").at_key("role").get_int64().get(number)) {
            role = static_cast<int>(number);
        }
    }
    if (role < 0 || role > 2) {
        role = 0;
    }
    std::string key = "role_" + std::to_string(role);
    std::string path = private_rule_path(key);
    if (path.empty()) {
        throw std::runtime_error("Battle::private_read_collection => role rule missing: " + key);
    }
    配置文件.添加(path, "战利初始角色");
    simdjson::dom::element body = 配置文件.获取("战利初始角色");
    collection_member.push_back(private_collection_member(body, key));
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
}
