void Battle::private_read_stat(Unit_stat& stat, simdjson::dom::element item) {
    stat = Unit_stat{};
    simdjson::dom::element stats = item;
    simdjson::dom::array traits;
    if (!item.at_key("trait").get_array().get(traits)) {
        if (traits.size() == 0) {
            throw std::runtime_error("Battle::private_read_stat => trait empty");
        }
        simdjson::dom::element first;
        if (traits.at(0).get(first) || first.at_key("attribute").get(stats)) {
            throw std::runtime_error("Battle::private_read_stat => attribute template missing");
        }
    }
    for (int i = 0; i < stat_field_count; i++) {
        int value = 0;
        if (std::string(stat_field[i].start) == "soft") {
            value = private_soft_number(stats, stat_field[i].key);
        } else {
            value = private_number(stats, stat_field[i].key, "Battle::private_read_stat");
        }
        stat.*(stat_field[i].value) = value;
        if (stat_field[i].now == nullptr) {
            continue;
        }
        if (std::string(stat_field[i].start) == "full") {
            stat.*(stat_field[i].now) = value;
        } else {
            stat.*(stat_field[i].now) = 0;
        }
    }
}
