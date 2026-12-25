int Battle::private_find_stance(const char* key) {
    for (int i = 0; i < static_cast<int>(stance_row.size()); i++) {
        if (stance_row[static_cast<size_t>(i)].key == key) {
            return i;
        }
    }
    return -1;
}
