void Prepare::private_read_owned_list(simdjson::dom::element carry, const char* key, const char* folder, std::vector<Name_row>& rows) {
    simdjson::dom::array list;
    if (carry.at_key(key).get_array().get(list)) {
        throw std::runtime_error(std::string("Prepare::private_read_owned_list => list missing: ") + key);
    }
    for (simdjson::dom::element entry : list) {
        std::string_view text;
        if (entry.get_string().get(text) || text.empty()) {
            throw std::runtime_error(std::string("Prepare::private_read_owned_list => key missing: ") + key);
        }
        std::string owned(text);
        bool seen = false;
        for (const Name_row& row : rows) {
            if (row.key == owned) {
                seen = true;
                break;
            }
        }
        if (seen) {
            continue;
        }
        std::string path = std::string("json/rule/") + folder + "/" + owned + ".json";
        std::error_code error;
        if (!std::filesystem::exists(path, error) || error) {
            throw std::runtime_error(std::string("Prepare::private_read_owned_list => unknown rule: ") + path);
        }
        std::string doc = std::string("整备拥有") + folder + owned;
        配置文件.添加(path, doc);
        simdjson::dom::element body = 配置文件.获取(doc);
        Name_row row;
        row.key = owned;
        row.name = private_text(body, "name", "Prepare::private_read_owned_list");
        rows.push_back(row);
    }
}
