void Route::private_seed_camp() {
    int index = role_index;
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    std::string key = "role_" + std::to_string(index);
    std::string path = "json/rule/character/" + key + ".json";
    std::error_code error;
    if (!std::filesystem::exists(path, error) || error) {
        return;
    }
    配置文件.添加(path, "路线初始角色");
    simdjson::dom::element root = 配置文件.获取("路线初始角色");
    Camp_member member;
    member.key = key;
    camp_member.clear();
    camp_item.clear();
    camp_book_kind.clear();
    camp_book_key.clear();
    int hp = private_stat_cap(key, "hp");
    int mp = private_stat_cap(key, "mp");
    int decision = private_stat_cap(key, "decision");
    member.hp_now = hp > 0 ? hp : 1;
    member.mp_now = mp > 0 ? mp : 0;
    member.decision_now = decision > 0 ? decision : 0;
    simdjson::dom::element carry;
    if (!root.at_key("carry").get(carry)) {
        private_read_list(carry, "stance", member.stance);
        private_read_list(carry, "technique", member.technique);
        private_read_list(carry, "skill_from_technique", member.skill);
        std::vector<std::string> extra;
        private_read_list(carry, "skill", extra);
        for (const std::string& name : extra) {
            if (std::find(member.skill.begin(), member.skill.end(), name) == member.skill.end()) {
                member.skill.push_back(name);
            }
        }
        private_read_list(carry, "item", camp_item);
    }
    camp_member.push_back(member);
    private_write_camp();
}
