void Prepare::private_assign(int catalog_index) {
    const std::vector<Name_row>& list = private_catalog();
    if (catalog_index < 0 || catalog_index >= static_cast<int>(list.size())) {
        return;
    }
    int actor = selected_actor;
    if (actor < 0) {
        return;
    }
    if ((tab == 1 || tab == 2 || tab == 3) && list[static_cast<size_t>(catalog_index)].unread) {
        private_learn(catalog_index);
        return;
    }
    const std::string& key = list[static_cast<size_t>(catalog_index)].key;
    int count = private_slot_count();
    for (int i = 0; i < count; i++) {
        std::string* slot = private_slot_ptr(actor, i);
        if (slot != nullptr && *slot == key) {
            slot->clear();
            if (slot_pick == i) {
                slot_pick = -1;
            }
            return;
        }
    }
    if (tab == 0) {
        return;
    }
    if (tab == 3 && private_held(actor, key)) {
        Actor_row& row = actor_row[actor];
        for (int i = 0; i < skill_from_cap; i++) {
            if (row.skill_from_technique[i] == key) {
                row.skill_from_technique[i].clear();
            }
        }
        for (int i = 0; i < skill_cap; i++) {
            if (row.skill[i] == key) {
                row.skill[i].clear();
            }
        }
        return;
    }
    int dest = slot_pick;
    if (dest < 0 || dest >= count || private_slot_ptr(actor, dest) == nullptr) {
        dest = -1;
        for (int i = 0; i < count; i++) {
            std::string* slot = private_slot_ptr(actor, i);
            if (slot != nullptr && slot->empty()) {
                dest = i;
                break;
            }
        }
    }
    if (dest < 0) {
        return;
    }
    std::string* slot = private_slot_ptr(actor, dest);
    if (slot == nullptr) {
        return;
    }
    *slot = key;
    slot_pick = dest;
}
