int Prepare::private_find_learned(const std::string& key) const {
    for (int i = 0; i < static_cast<int>(learned_row.size()); i++) {
        if (learned_row[static_cast<size_t>(i)].key == key) {
            return i;
        }
    }
    return -1;
}
