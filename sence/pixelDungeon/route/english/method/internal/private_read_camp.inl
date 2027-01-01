void Route::private_read_camp(bool make) {
    camp_member.clear();
    camp_item.clear();
    camp_book_kind.clear();
    camp_book_key.clear();
    camp_gold = 0;
    camp_ready = false;
    std::error_code error;
    if (!std::filesystem::exists("json/savadata/collection.json", error) || error) {
        if (make) {
            private_seed_camp();
        }
        return;
    }
    配置文件.添加("json/savadata/collection.json", "路线收集");
    simdjson::dom::element root = 配置文件.获取("路线收集");
    int64_t number = 0;
    if (!root.at_key("currency").get_int64().get(number) && number >= 0) {
        camp_gold = number;
    }
    private_read_list(root, "item", camp_item);
    simdjson::dom::array list;
    if (!root.at_key("member").get_array().get(list)) {
        for (simdjson::dom::element item : list) {
            std::string_view text;
            if (item.at_key("key").get_string().get(text) || text.empty()) {
                continue;
            }
            Camp_member member;
            member.key = std::string(text);
            if (!item.at_key("hp_now").get_int64().get(number)) {
                member.hp_now = static_cast<int>(number);
            }
            if (!item.at_key("mp_now").get_int64().get(number)) {
                member.mp_now = static_cast<int>(number);
            }
            if (!item.at_key("decision_now").get_int64().get(number)) {
                member.decision_now = static_cast<int>(number);
            }
            private_read_list(item, "stance", member.stance);
            private_read_list(item, "technique", member.technique);
            private_read_list(item, "skill", member.skill);
            camp_member.push_back(member);
        }
    }
    if (!root.at_key("book").get_array().get(list)) {
        for (simdjson::dom::element item : list) {
            std::string_view kind;
            std::string_view book_key;
            if (item.at_key("kind").get_string().get(kind) || item.at_key("key").get_string().get(book_key)) {
                continue;
            }
            if (kind.empty() || book_key.empty()) {
                continue;
            }
            camp_book_kind.emplace_back(kind);
            camp_book_key.emplace_back(book_key);
        }
    }
    camp_ready = true;
    if (make && camp_member.empty()) {
        private_seed_camp();
    }
}
