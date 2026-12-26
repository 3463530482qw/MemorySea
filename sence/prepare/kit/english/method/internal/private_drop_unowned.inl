void Prepare::private_drop_unowned(std::string* slot, int count, const std::vector<Name_row>& list) {
    for (int i = 0; i < count; i++) {
        if (slot[i].empty()) {
            continue;
        }
        bool owned = false;
        for (const Name_row& row : list) {
            if (!row.unread && row.key == slot[i]) {
                owned = true;
                break;
            }
        }
        if (!owned) {
            slot[i].clear();
        }
    }
}
