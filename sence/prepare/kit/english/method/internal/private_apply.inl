void Prepare::private_apply(int pick) {
    if (pick == 2) {
        private_confirm();
        return;
    }
    if (pick >= 40 && pick < 40 + static_cast<int>(actor_row.size())) {
        int actor = pick - 40;
        if (selected_actor != actor) {
            slot_pick = -1;
            catalog_scroll = 0;
        }
        selected_actor = actor;
        return;
    }
    if (pick >= 10 && pick < 10 + position_count) {
        private_place(pick - 10);
        return;
    }
    if (pick >= 30 && pick < 30 + tab_count) {
        int next = pick - 30;
        if (tab != next) {
            slot_pick = -1;
            catalog_scroll = 0;
        }
        tab = next;
        return;
    }
    if (pick >= 100 && pick < 100 + private_slot_count()) {
        if (tab == 0) {
            selected_actor = pick - 100;
            slot_pick = selected_actor;
            return;
        }
        private_toggle_slot(pick - 100);
        return;
    }
    if (pick >= 200) {
        private_assign(pick - 200);
    }
}
