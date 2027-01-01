void Route::private_write_progress() {
    std::string body;
    body.reserve(512);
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
    body += "],\n    \"stage\": ";
    body += std::to_string(stage_index);
    body += ",\n    \"here_row\": ";
    body += std::to_string(here_row);
    body += ",\n    \"here_col\": ";
    body += std::to_string(here_col);
    body += ",\n    \"here_boss\": ";
    body += here_boss ? "true" : "false";
    body += ",\n    \"cleared\": ";
    body += run_cleared ? "true" : "false";
    body += ",\n    \"trail_row\": [";
    for (int i = 0; i < trail_count; i++) {
        if (i > 0) {
            body += ", ";
        }
        body += std::to_string(trail_row[i]);
    }
    body += "],\n    \"trail_col\": [";
    for (int i = 0; i < trail_count; i++) {
        if (i > 0) {
            body += ", ";
        }
        body += std::to_string(trail_col[i]);
    }
    body += "]\n}\n";
    private_write_text("json/savadata/progress.json", body);
    saved_at = seconds;
}
