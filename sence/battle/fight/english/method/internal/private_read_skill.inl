void Battle::private_read_skill() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/skill", error) || error) {
        throw std::runtime_error("Battle::private_read_skill => skill folder missing");
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/skill", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_skill => cannot list skill");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    skill_row.clear();
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty() || private_find_skill(key.c_str()) >= 0) {
            throw std::runtime_error("Battle::private_read_skill => duplicate key: " + key);
        }
        std::string doc = std::string("技能") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        int penalty = private_number(body, "penalty", "Battle::private_read_skill");
        int cap = private_number(body, "penalty_cap", "Battle::private_read_skill");
        if (cap != skill_penalty_cap || penalty < 0 || penalty > cap) {
            throw std::runtime_error("Battle::private_read_skill => penalty out of range: " + key);
        }
        Skill_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_skill");
        row.penalty = penalty;
        row.penalty_cap = cap;
        skill_row.push_back(row);
    }
    if (skill_row.empty()) {
        throw std::runtime_error("Battle::private_read_skill => skill list empty");
    }
}
