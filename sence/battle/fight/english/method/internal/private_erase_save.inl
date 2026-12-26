void Battle::private_erase_save() {
    std::error_code error;
    const char* paths[] = {
        "json/savadata/progress.json",
        "json/savadata/party.json",
        "json/savadata/collection.json",
        "json/savadata/prepare_enter.json",
        "json/savadata/battle_enter.json",
        "json/savadata/battle_result.json"
    };
    for (const char* path : paths) {
        error.clear();
        std::filesystem::remove(path, error);
    }
    battle_linked = false;
}
