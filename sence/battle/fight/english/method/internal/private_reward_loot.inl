void Battle::private_reward_loot() {
    std::vector<std::string> enemies;
    std::error_code error;
    if (std::filesystem::exists("json/rule/enemy", error) && !error) {
        std::vector<std::filesystem::path> paths;
        for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/enemy", error)) {
            if (entry.is_regular_file() && entry.path().extension() == ".json") {
                paths.push_back(entry.path());
            }
        }
        std::sort(paths.begin(), paths.end());
        for (const std::filesystem::path& path : paths) {
            std::string key = path.stem().string();
            if (private_find_member(key) >= 0) {
                continue;
            }
            std::string doc = std::string("战利候选") + key;
            配置文件.添加(path.generic_string(), doc);
            simdjson::dom::element body = 配置文件.获取(doc);
            simdjson::dom::array traits;
            simdjson::dom::element carry;
            if (body.at_key("trait").get_array().get(traits) || body.at_key("carry").get(carry)) {
                continue;
            }
            enemies.push_back(key);
        }
    }
    int rounds = 0;
    while (rounds < battle_rule.max_loot_rounds) {
        double roll = 0.0;
        private_random_unit(roll);
        if (roll >= battle_rule.loot_repeat_rate) {
            break;
        }
        rounds += 1;
        std::vector<std::string> gains;
        private_random_unit(roll);
        if (roll < battle_rule.loot_item_rate && !item_row.empty()) {
            double pick = 0.0;
            private_random_unit(pick);
            size_t index = static_cast<size_t>(std::min(item_row.size() - 1, static_cast<size_t>(pick * item_row.size())));
            const Item_row& row = item_row[index];
            collection_item.push_back(row.key);
            gains.push_back("道具 · " + row.name);
        }
        private_random_unit(roll);
        if (roll < battle_rule.loot_skill_rate && !skill_row.empty()) {
            double pick = 0.0;
            private_random_unit(pick);
            size_t index = static_cast<size_t>(std::min(skill_row.size() - 1, static_cast<size_t>(pick * skill_row.size())));
            const Skill_row& row = skill_row[index];
            Collection_book book;
            book.kind = "skill";
            book.key = row.key;
            collection_book.push_back(book);
            gains.push_back("技能学习书 · " + row.name);
        }
        private_random_unit(roll);
        if (roll < battle_rule.loot_technique_rate && !technique_row.empty()) {
            double pick = 0.0;
            private_random_unit(pick);
            size_t index = static_cast<size_t>(std::min(technique_row.size() - 1, static_cast<size_t>(pick * technique_row.size())));
            const Technique_row& row = technique_row[index];
            Collection_book book;
            book.kind = "technique";
            book.key = row.key;
            collection_book.push_back(book);
            gains.push_back("技巧学习书 · " + row.name);
        }
        private_random_unit(roll);
        if (roll < battle_rule.loot_stance_rate && !stance_row.empty()) {
            double pick = 0.0;
            private_random_unit(pick);
            size_t index = static_cast<size_t>(std::min(stance_row.size() - 1, static_cast<size_t>(pick * stance_row.size())));
            const Stance_row& row = stance_row[index];
            Collection_book book;
            book.kind = "stance";
            book.key = row.key;
            collection_book.push_back(book);
            gains.push_back("姿态学习书 · " + row.name);
        }
        private_random_unit(roll);
        if (roll < battle_rule.loot_character_rate && !enemies.empty()) {
            double pick = 0.0;
            private_random_unit(pick);
            size_t index = static_cast<size_t>(std::min(enemies.size() - 1, static_cast<size_t>(pick * enemies.size())));
            const std::string& key = enemies[index];
            if (private_unlock_character(key)) {
                std::string path = private_rule_path(key);
                std::string doc = std::string("战利名称") + key;
                配置文件.添加(path, doc);
                gains.push_back("角色 · " + private_text(配置文件.获取(doc), "name", "Battle::private_reward_loot"));
                enemies.erase(enemies.begin() + static_cast<std::ptrdiff_t>(index));
            }
        }
        if (gains.empty()) {
            result_lines.push_back("战利品 · 空");
        }
        for (const std::string& gain : gains) {
            result_lines.push_back("战利品 · " + gain);
        }
    }
}
