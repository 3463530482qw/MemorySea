Collection_member Battle::private_collection_member(simdjson::dom::element body, const std::string& key) {
    Unit_stat stat;
    private_read_stat(stat, body);
    Collection_member member;
    member.key = key;
    member.hp_now = stat.hp_max;
    member.mp_now = stat.mp_max;
    member.decision_now = stat.decision;
    simdjson::dom::element carry;
    if (body.at_key("carry").get(carry)) {
        throw std::runtime_error("Battle::private_collection_member => carry missing: " + key);
    }
    std::vector<std::string> values;
    private_read_strings(carry, "stance", values);
    for (const std::string& value : values) {
        if (private_find_stance(value.c_str()) >= 0) {
            member.stance.push_back(value);
        }
    }
    values.clear();
    private_read_strings(carry, "technique", values);
    for (const std::string& value : values) {
        if (private_find_technique(value.c_str()) >= 0) {
            member.technique.push_back(value);
        }
    }
    std::vector<std::string> plain;
    private_read_strings(carry, "skill_from_technique", plain);
    for (const std::string& value : plain) {
        if (private_find_skill(value.c_str()) >= 0) {
            member.skill.push_back(value);
        }
    }
    private_read_strings(carry, "skill", plain);
    for (const std::string& value : plain) {
        if (private_find_skill(value.c_str()) >= 0 && std::find(member.skill.begin(), member.skill.end(), value) == member.skill.end()) {
            member.skill.push_back(value);
        }
    }
    return member;
}
