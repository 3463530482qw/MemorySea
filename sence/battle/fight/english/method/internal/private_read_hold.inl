void Battle::private_read_hold() {
    bool ally_any = false;
    bool enemy_any = false;
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            if (!unit_filled[side][slot]) {
                continue;
            }
            if (side == side_ally) {
                ally_any = true;
            } else {
                enemy_any = true;
            }
            std::vector<std::string>& list = stance_list[side][slot];
            for (int index = static_cast<int>(list.size()) - 1; index >= 0; index--) {
                if (private_find_stance(list[static_cast<size_t>(index)].c_str()) < 0) {
                    list.erase(list.begin() + index);
                }
            }
            if (list.empty()) {
                throw std::runtime_error("Battle::private_read_hold => stance list empty: " + unit_key[side][slot]);
            }
            if (std::find(list.begin(), list.end(), stance_now[side][slot]) == list.end()) {
                stance_now[side][slot] = list.front();
            }
        }
    }
    if (!ally_any || !enemy_any) {
        throw std::runtime_error("Battle::private_read_hold => both sides need a unit");
    }
}
