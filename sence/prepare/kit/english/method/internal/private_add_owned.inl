void Prepare::private_add_owned(const char* folder, const std::string& key, std::vector<Name_row>& rows, bool unread) {
    if (key.empty()) {
        return;
    }
    for (const Name_row& row : rows) {
        if (row.key == key && (!unread || row.unread)) {
            return;
        }
    }
    std::string path = std::string("json/rule/") + folder + "/" + key + ".json";
    std::error_code error;
    if (!std::filesystem::exists(path, error) || error) {
        return;
    }
    std::string doc = std::string("整备拥有") + folder + key;
    配置文件.添加(path, doc);
    Name_row row;
    row.key = key;
    row.name = private_text(配置文件.获取(doc), "name", "Prepare::private_add_owned");
    row.unread = unread;
    rows.push_back(row);
}
