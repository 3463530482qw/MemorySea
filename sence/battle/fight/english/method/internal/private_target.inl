int Battle::private_target(int side, int slot, const std::string& target) const {
    if (target == "self") {
        return slot;
    }
    int other = side_count - 1 - side;
    if (slot >= 0 && slot < slot_count && unit_filled[other][slot] && unit_stat[other][slot].hp_now > 0) {
        return slot;
    }
    for (int i = 0; i < slot_count; i++) {
        if (unit_filled[other][i] && unit_stat[other][i].hp_now > 0) {
            return i;
        }
    }
    return -1;
}
