void Role::private_write_progress() {
    std::error_code error;
    std::filesystem::remove("json/savadata/party.json", error);
    error.clear();
    std::filesystem::remove("json/savadata/collection.json", error);
    error.clear();
    std::filesystem::remove("json/savadata/prepare_enter.json", error);
    error.clear();
    std::filesystem::remove("json/savadata/battle_enter.json", error);
    error.clear();
    std::filesystem::remove("json/savadata/battle_result.json", error);
    std::string body;
    body.reserve(256);
    body += "{\n    \"role\": ";
    body += std::to_string(role_index);
    body += ",\n    \"difficulty\": ";
    body += std::to_string(difficulty_index);
    body += ",\n    \"trait\": [";
    body += std::to_string(trait_index[0]);
    body += ", ";
    body += std::to_string(trait_index[1]);
    body += ", ";
    body += std::to_string(trait_index[2]);
    body += "],\n    \"stage\": 1,\n    \"here_row\": -1,\n    \"here_col\": -1,\n    \"here_boss\": false,\n    \"trail_row\": [],\n    \"trail_col\": []\n}\n";
    private_write_text("json/savadata/progress.json", body);
}
