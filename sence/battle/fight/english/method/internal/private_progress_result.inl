void Battle::private_progress_result() {
    std::error_code error;
    if (battle_linked) {
        std::string body = "{\n    \"win\": true,\n    \"row\": " + std::to_string(battle_row)
            + ",\n    \"col\": " + std::to_string(battle_col) + "\n}\n";
        std::ofstream out("json/savadata/battle_result.json", std::ios::binary | std::ios::trunc);
        if (!out) {
            throw std::runtime_error("Battle::private_progress_result => cannot open result");
        }
        out.write(body.data(), static_cast<std::streamsize>(body.size()));
        out.close();
        if (!out) {
            throw std::runtime_error("Battle::private_progress_result => cannot write result");
        }
        std::filesystem::remove("json/savadata/battle_enter.json", error);
    }
}
