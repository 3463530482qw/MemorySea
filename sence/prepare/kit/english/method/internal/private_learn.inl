bool Prepare::private_learn(int catalog_index) {
    if (tab < 1 || tab > 3 || selected_actor < 0 || selected_actor >= static_cast<int>(actor_row.size())) {
        return false;
    }
    const std::vector<Name_row>& list = private_catalog();
    if (catalog_index < 0 || catalog_index >= static_cast<int>(list.size()) || !list[static_cast<size_t>(catalog_index)].unread) {
        return false;
    }
    const char* kinds[4]{"", "stance", "technique", "skill"};
    std::string kind = kinds[tab];
    const std::string& key = list[static_cast<size_t>(catalog_index)].key;
    const std::string label = list[static_cast<size_t>(catalog_index)].name;
    int actor = selected_actor;
    int book = -1;
    for (int i = 0; i < static_cast<int>(book_row.size()); i++) {
        if (book_row[static_cast<size_t>(i)].kind == kind && book_row[static_cast<size_t>(i)].key == key) {
            book = i;
            break;
        }
    }
    int member_index = private_find_learned(actor_row[static_cast<size_t>(actor)].key);
    if (book < 0 || member_index < 0) {
        return false;
    }
    Learned_row& member = learned_row[static_cast<size_t>(member_index)];
    std::vector<std::string>* target = tab == 1 ? &member.stance : (tab == 2 ? &member.technique : &member.skill);
    bool fresh = std::find(target->begin(), target->end(), key) == target->end();
    if (fresh) {
        target->push_back(key);
    }
    book_row.erase(book_row.begin() + book);
    private_save_collection();
    private_read_owned();
    notice = actor_row[static_cast<size_t>(actor)].name + (fresh ? " 学会 " : " 研读 ") + label;
    return true;
}
