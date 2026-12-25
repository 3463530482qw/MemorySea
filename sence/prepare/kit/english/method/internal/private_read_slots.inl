void Prepare::private_read_slots(simdjson::dom::element item, const char* key, std::string* slot, int count) {
    simdjson::dom::array list;
    if (item.at_key(key).get_array().get(list)) {
        return;
    }
    int index = 0;
    for (simdjson::dom::element entry : list) {
        if (index >= count) {
            break;
        }
        std::string_view text;
        if (!entry.get_string().get(text)) {
            slot[index] = std::string(text);
        }
        index += 1;
    }
}
