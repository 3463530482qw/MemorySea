void Battle::private_read_stat(Unit_stat& stat, simdjson::dom::element item) {
    stat = Unit_stat{};
    for (int i = 0; i < stat_field_count; i++) {
        int value = private_number(item, stat_field[i].key, "Battle::private_read_stat");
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
