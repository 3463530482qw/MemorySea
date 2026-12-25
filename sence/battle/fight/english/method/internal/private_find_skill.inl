int Battle::private_find_skill(const char* key) {
    for (int i = 0; i < static_cast<int>(skill_row.size()); i++) {
        if (skill_row[static_cast<size_t>(i)].key == key) {
            return i;
        }
    }
    return -1;
}
