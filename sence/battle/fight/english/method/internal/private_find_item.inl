int Battle::private_find_item(const char* key) const {
    for (int i = 0; i < static_cast<int>(item_row.size()); i++) {
        if (item_row[static_cast<size_t>(i)].key == key) {
            return i;
        }
    }
    return -1;
}
