int Battle::private_find_technique(const char* key) const {
    for (int i = 0; i < static_cast<int>(technique_row.size()); i++) {
        if (technique_row[static_cast<size_t>(i)].key == key) {
            return i;
        }
    }
    return -1;
}
