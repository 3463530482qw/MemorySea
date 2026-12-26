int Battle::private_find_member(const std::string& key) const {
    for (int i = 0; i < static_cast<int>(collection_member.size()); i++) {
        if (collection_member[static_cast<size_t>(i)].key == key) {
            return i;
        }
    }
    return -1;
}
