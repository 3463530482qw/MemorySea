void Battle::private_read_item() {
    item_row.clear();
    std::error_code error;
    if (!std::filesystem::exists("json/rule/item", error) || error) {
        return;
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/item", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_item => cannot list items");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty()) {
            throw std::runtime_error("Battle::private_read_item => empty key");
        }
        std::string doc = std::string("道具") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        Item_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_item");
        item_row.push_back(row);
    }
}
