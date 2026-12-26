void Battle::private_seed_party() {
    if (collection_member.empty()) {
        throw std::runtime_error("Battle::private_seed_party => no character available");
    }
    const Collection_member& member = collection_member.front();
    std::string path = private_rule_path(member.key);
    if (path.empty()) {
        throw std::runtime_error("Battle::private_seed_party => unknown character: " + member.key);
    }
    std::string doc = "战位初始角色" + member.key;
    配置文件.添加(path, doc);
    std::string name = private_text(配置文件.获取(doc), "name", "Battle::private_seed_party");
    std::vector<std::string> stances;
    std::vector<std::string> techniques;
    std::vector<std::string> skills;
    std::vector<std::string> items;
    for (const std::string& value : member.stance) {
        if (private_find_stance(value.c_str()) >= 0 && stances.size() < static_cast<size_t>(slot_count)
            && std::find(stances.begin(), stances.end(), value) == stances.end()) {
            stances.push_back(value);
        }
    }
    for (const std::string& value : member.technique) {
        if (private_find_technique(value.c_str()) >= 0 && techniques.size() < 8
            && std::find(techniques.begin(), techniques.end(), value) == techniques.end()) {
            techniques.push_back(value);
        }
    }
    for (const std::string& value : member.skill) {
        if (private_find_skill(value.c_str()) >= 0 && skills.size() < 8
            && std::find(skills.begin(), skills.end(), value) == skills.end()) {
            skills.push_back(value);
        }
    }
    for (const std::string& value : collection_item) {
        if (private_find_item(value.c_str()) >= 0 && items.size() < static_cast<size_t>(item_battle_cap)
            && std::find(items.begin(), items.end(), value) == items.end()) {
            items.push_back(value);
        }
    }
    std::string body;
    body.reserve(1024);
    body += "{\n    \"actor\": [\n        {\"key\": \"" + private_escape(member.key);
    body += "\", \"name\": \"" + private_escape(name) + "\", \"position\": ";
    body += std::to_string(slot_main);
    auto append_list = [&](const char* field, const std::vector<std::string>& values) {
        body += ", \"";
        body += field;
        body += "\": [";
        for (int i = 0; i < static_cast<int>(values.size()); i++) {
            if (i > 0) {
                body += ", ";
            }
            body += "\"" + private_escape(values[static_cast<size_t>(i)]) + "\"";
        }
        body += "]";
    };
    append_list("stance", stances);
    append_list("technique", techniques);
    append_list("skill_from_technique", {});
    append_list("skill", skills);
    append_list("item", items);
    append_list("insight", {});
    body += ", \"weapon\": \"\", \"armor\": \"\", \"trinket\": \"\"}\n    ]\n}\n";
    std::ofstream out("json/savadata/party.json", std::ios::binary | std::ios::trunc);
    if (!out) {
        throw std::runtime_error("Battle::private_seed_party => cannot open party");
    }
    out.write(body.data(), static_cast<std::streamsize>(body.size()));
    out.close();
    if (!out) {
        throw std::runtime_error("Battle::private_seed_party => cannot write party");
    }
}
