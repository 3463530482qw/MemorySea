std::string Prepare::private_text(simdjson::dom::element item, const char* key, const char* where) {
    std::string_view text;
    if (item.at_key(key).get_string().get(text) || text.empty()) {
        throw std::runtime_error(std::string(where) + " => " + key + " missing");
    }
    return std::string(text);
}
