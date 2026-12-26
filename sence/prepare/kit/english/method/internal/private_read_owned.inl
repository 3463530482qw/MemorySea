void Prepare::private_read_owned() {
    stance_row.clear();
    technique_row.clear();
    skill_row.clear();
    item_row.clear();
    insight_row.clear();
    gear_row.clear();
    if (selected_actor < 0 || selected_actor >= static_cast<int>(actor_row.size())) {
        return;
    }
    const std::string actor_key = actor_row[static_cast<size_t>(selected_actor)].key;
    int member_index = private_find_learned(actor_key);
    if (member_index >= 0) {
        const Learned_row& member = learned_row[static_cast<size_t>(member_index)];
        for (const std::string& key : member.stance) {
            private_add_owned("stance", key, stance_row, false);
        }
        for (const std::string& key : member.technique) {
            private_add_owned("technique", key, technique_row, false);
        }
        for (const std::string& key : member.skill) {
            private_add_owned("skill", key, skill_row, false);
        }
    }
    std::string path = private_rule_path(actor_key);
    if (!path.empty()) {
        std::string doc = "整备角色拥有" + actor_key;
        配置文件.添加(path, doc);
        simdjson::dom::element carry;
        if (!配置文件.获取(doc).at_key("carry").get(carry)) {
            private_read_owned_list(carry, "stance", "stance", stance_row);
            private_read_owned_list(carry, "technique", "technique", technique_row);
            private_read_owned_list(carry, "skill_from_technique", "skill", skill_row);
            private_read_owned_list(carry, "skill", "skill", skill_row);
        }
    }
    for (const std::string& key : shared_item) {
        private_add_owned("item", key, item_row, false);
    }
    for (const Book_row& book : book_row) {
        if (book.kind == "stance") {
            private_add_owned("stance", book.key, stance_row, true);
        } else if (book.kind == "technique") {
            private_add_owned("technique", book.key, technique_row, true);
        } else if (book.kind == "skill") {
            private_add_owned("skill", book.key, skill_row, true);
        }
    }
}
