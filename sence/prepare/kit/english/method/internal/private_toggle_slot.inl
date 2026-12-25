void Prepare::private_toggle_slot(int index) {
    int actor = selected_actor;
    if (actor < 0 || index < 0 || index >= private_slot_count()) {
        return;
    }
    if (slot_pick == index) {
        std::string* slot = private_slot_ptr(actor, index);
        if (slot != nullptr) {
            slot->clear();
        }
        slot_pick = -1;
        return;
    }
    slot_pick = index;
}
