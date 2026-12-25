int Battle::private_find_stat(const char* key) {
    for (int i = 0; i < stat_field_count; i++) {
        if (std::string(stat_field[i].key) == key) {
            return i;
        }
    }
    return -1;
}
