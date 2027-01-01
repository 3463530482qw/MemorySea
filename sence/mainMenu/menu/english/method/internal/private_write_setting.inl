void Menu::private_write_setting() {
    std::string body = "{\n    \"fullscreen\": ";
    body += setting_full ? "true" : "false";
    body += "\n}\n";
    std::filesystem::path target("json/savadata/setting.json");
    std::filesystem::create_directories(target.parent_path());
    std::filesystem::path temp = target;
    temp += ".tmp";
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!out) {
            throw std::runtime_error("Menu::private_write_setting => cannot open setting");
        }
        out << body;
        if (!out) {
            throw std::runtime_error("Menu::private_write_setting => cannot write setting");
        }
    }
    std::error_code error;
    std::filesystem::remove(target, error);
    error.clear();
    std::filesystem::rename(temp, target, error);
    if (error) {
        throw std::runtime_error("Menu::private_write_setting => cannot replace setting");
    }
}
