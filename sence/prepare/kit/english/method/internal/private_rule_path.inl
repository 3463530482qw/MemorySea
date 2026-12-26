std::string Prepare::private_rule_path(const std::string& key) const {
    std::error_code error;
    std::string character = "json/rule/character/" + key + ".json";
    if (std::filesystem::exists(character, error) && !error) {
        return character;
    }
    error.clear();
    std::string enemy = "json/rule/enemy/" + key + ".json";
    if (std::filesystem::exists(enemy, error) && !error) {
        return enemy;
    }
    return std::string();
}
