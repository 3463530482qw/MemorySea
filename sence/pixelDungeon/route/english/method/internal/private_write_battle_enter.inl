void Route::private_write_battle_enter(int row, int col) {
    std::string body;
    body.reserve(64);
    body += "{\n    \"row\": ";
    body += std::to_string(row);
    body += ",\n    \"col\": ";
    body += std::to_string(col);
    body += "\n}\n";
    private_write_text("json/savadata/battle_enter.json", body);
}
