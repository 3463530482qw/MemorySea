void Prepare::private_read_named(const char* path, const char* doc, std::vector<Name_row>& list, bool required) {
    list.clear();
    std::error_code error;
    if (!std::filesystem::exists(path, error) || error) {
        if (required) {
            throw std::runtime_error(std::string("Prepare::private_read_named => missing ") + path);
        }
        return;
    }
    配置文件.添加(path, doc);
    simdjson::dom::element root = 配置文件.获取(doc);
    simdjson::dom::object table;
    if (root.get_object().get(table)) {
        if (required) {
            throw std::runtime_error(std::string("Prepare::private_read_named => not an object: ") + path);
        }
        return;
    }
    for (auto field : table) {
        Name_row row;
        row.key = std::string(field.key);
        if (row.key.empty()) {
            throw std::runtime_error(std::string("Prepare::private_read_named => empty key: ") + path);
        }
        row.name = private_text(field.value, "name", "Prepare::private_read_named");
        list.push_back(row);
    }
    if (required && list.empty()) {
        throw std::runtime_error(std::string("Prepare::private_read_named => empty list: ") + path);
    }
}
