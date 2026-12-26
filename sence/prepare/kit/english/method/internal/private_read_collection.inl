void Prepare::private_read_collection() {
    learned_row.clear();
    shared_item.clear();
    book_row.clear();
    currency = 0;
    std::error_code error;
    if (std::filesystem::exists("json/savadata/collection.json", error) && !error) {
        配置文件.添加("json/savadata/collection.json", "整备收集");
        simdjson::dom::element root = 配置文件.获取("整备收集");
        int64_t number = 0;
        if (!root.at_key("currency").get_int64().get(number)) {
            currency = number;
        }
        simdjson::dom::array list;
        if (!root.at_key("item").get_array().get(list)) {
            for (simdjson::dom::element item : list) {
                std::string_view text;
                if (!item.get_string().get(text) && !text.empty()) {
                    shared_item.emplace_back(text);
                }
            }
        }
        if (!root.at_key("member").get_array().get(list)) {
            for (simdjson::dom::element item : list) {
                Learned_row member;
                member.key = private_text(item, "key", "Prepare::private_read_collection");
                if (!item.at_key("hp_now").get_int64().get(number)) {
                    member.hp_now = static_cast<int>(number);
                }
                if (!item.at_key("mp_now").get_int64().get(number)) {
                    member.mp_now = static_cast<int>(number);
                }
                if (!item.at_key("decision_now").get_int64().get(number)) {
                    member.decision_now = static_cast<int>(number);
                }
                auto read_list = [&](const char* field, std::vector<std::string>& target) {
                    simdjson::dom::array values;
                    if (item.at_key(field).get_array().get(values)) {
                        return;
                    }
                    for (simdjson::dom::element value : values) {
                        std::string_view text;
                        if (!value.get_string().get(text) && !text.empty()) {
                            target.emplace_back(text);
                        }
                    }
                };
                read_list("stance", member.stance);
                read_list("technique", member.technique);
                read_list("skill", member.skill);
                learned_row.push_back(member);
            }
        }
        if (!root.at_key("book").get_array().get(list)) {
            for (simdjson::dom::element item : list) {
                Book_row book;
                book.kind = private_text(item, "kind", "Prepare::private_read_collection");
                book.key = private_text(item, "key", "Prepare::private_read_collection");
                book_row.push_back(book);
            }
        }
        return;
    }
    int index = std::clamp(role_index, 0, 2);
    std::string key = "role_" + std::to_string(index);
    std::string path = "json/rule/character/" + key + ".json";
    配置文件.添加(path, "整备初始角色");
    simdjson::dom::element root = 配置文件.获取("整备初始角色");
    Learned_row member;
    member.key = key;
    simdjson::dom::element stats = root;
    simdjson::dom::array traits;
    if (!root.at_key("trait").get_array().get(traits) && traits.size() > 0) {
        if (traits.at(0).at_key("attribute").get(stats)) {
            throw std::runtime_error("Prepare::private_read_collection => attribute missing");
        }
    }
    int64_t number = 0;
    if (!stats.at_key("hp").get_int64().get(number)) {
        member.hp_now = static_cast<int>(number);
    }
    if (!stats.at_key("mp").get_int64().get(number)) {
        member.mp_now = static_cast<int>(number);
    }
    if (!stats.at_key("decision").get_int64().get(number)) {
        member.decision_now = static_cast<int>(number);
    }
    simdjson::dom::element carry;
    if (root.at_key("carry").get(carry)) {
        throw std::runtime_error("Prepare::private_read_collection => carry missing");
    }
    std::vector<Name_row> rows;
    private_read_owned_list(carry, "stance", "stance", rows);
    for (const Name_row& row : rows) {
        member.stance.push_back(row.key);
    }
    rows.clear();
    private_read_owned_list(carry, "technique", "technique", rows);
    for (const Name_row& row : rows) {
        member.technique.push_back(row.key);
    }
    rows.clear();
    private_read_owned_list(carry, "skill_from_technique", "skill", rows);
    for (const Name_row& row : rows) {
        member.skill.push_back(row.key);
    }
    rows.clear();
    private_read_owned_list(carry, "skill", "skill", rows);
    for (const Name_row& row : rows) {
        if (std::find(member.skill.begin(), member.skill.end(), row.key) == member.skill.end()) {
            member.skill.push_back(row.key);
        }
    }
    learned_row.push_back(member);
    rows.clear();
    private_read_owned_list(carry, "item", "item", rows);
    for (const Name_row& row : rows) {
        shared_item.push_back(row.key);
    }
    private_save_collection();
}
