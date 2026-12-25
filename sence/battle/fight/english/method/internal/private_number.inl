int Battle::private_number(simdjson::dom::element item, const char* key, const char* where) {
    int64_t as_int = 0;
    double as_double = 0.0;
    if (!item.at_key(key).get_int64().get(as_int)) {
        return static_cast<int>(as_int);
    }
    if (!item.at_key(key).get_double().get(as_double)) {
        return static_cast<int>(as_double);
    }
    throw std::runtime_error(std::string(where) + " => " + key + " missing");
}
