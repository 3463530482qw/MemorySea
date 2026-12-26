void Battle::private_read_technique() {
    std::error_code error;
    if (!std::filesystem::exists("json/rule/technique", error) || error) {
        throw std::runtime_error("Battle::private_read_technique => technique folder missing");
    }
    std::vector<std::filesystem::path> paths;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator("json/rule/technique", error)) {
        if (error) {
            throw std::runtime_error("Battle::private_read_technique => cannot list technique");
        }
        if (!entry.is_regular_file() || entry.path().extension() != ".json") {
            continue;
        }
        paths.push_back(entry.path());
    }
    std::sort(paths.begin(), paths.end());
    technique_row.clear();
    for (const std::filesystem::path& path : paths) {
        std::string key = path.stem().string();
        if (key.empty()) {
            throw std::runtime_error("Battle::private_read_technique => empty key");
        }
        std::string doc = std::string("技巧") + key;
        配置文件.添加(path.generic_string(), doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        Technique_row row;
        row.key = key;
        row.name = private_text(body, "name", "Battle::private_read_technique");
        technique_row.push_back(row);
    }
    if (technique_row.empty()) {
        throw std::runtime_error("Battle::private_read_technique => technique list empty");
    }
}
