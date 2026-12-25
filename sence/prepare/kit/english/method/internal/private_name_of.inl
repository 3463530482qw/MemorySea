std::string Prepare::private_name_of(const std::vector<Name_row>& list, const std::string& key) const {
    if (key.empty()) {
        return "空";
    }
    for (const Name_row& row : list) {
        if (row.key == key) {
            return row.name;
        }
    }
    return key;
}
