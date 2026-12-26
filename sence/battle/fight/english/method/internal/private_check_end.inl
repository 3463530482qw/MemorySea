void Battle::private_check_end() {
    if (finished) {
        return;
    }
    bool ally_alive = false;
    bool enemy_alive = false;
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            if (!unit_filled[side][slot] || unit_stat[side][slot].hp_now <= 0) {
                continue;
            }
            if (side == side_ally) {
                ally_alive = true;
            } else {
                enemy_alive = true;
            }
        }
    }
    if (!ally_alive) {
        private_finish(false);
    } else if (!enemy_alive) {
        private_finish(true);
    }
}
