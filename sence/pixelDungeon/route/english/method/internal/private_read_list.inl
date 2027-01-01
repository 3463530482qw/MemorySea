void Route::private_read_list(simdjson::dom::element root, const char* key, std::vector<std::string>& out) {
    simdjson::dom::array list;
    if (root.at_key(key).get_array().get(list)) {
        return;
    }
    for (simdjson::dom::element item : list) {
        std::string_view text;
        if (!item.get_string().get(text) && !text.empty()) {
            out.emplace_back(text);
        }
    }
}
