void Battle::private_read_strings(simdjson::dom::element parent, const char* key, std::vector<std::string>& out) {
    out.clear();
    simdjson::dom::array list;
    if (parent.at_key(key).get_array().get(list)) {
        return;
    }
    for (simdjson::dom::element item : list) {
        std::string_view text;
        if (item.get_string().get(text) || text.empty()) {
            continue;
        }
        out.emplace_back(text);
    }
}
