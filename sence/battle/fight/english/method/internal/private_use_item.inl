void Battle::private_use_item(int side, int slot, const Item_row& row, int index, int item_slot, int target_side, int target_slot) {
    if (index < 0 || item_slot < 0 || item_slot >= item_battle_cap || item_uses[side][slot][item_slot] <= 0) {
        return;
    }
    item_uses[side][slot][item_slot] -= 1;
    unit_extra[side][slot].insert(unit_extra[side][slot].end(), row.attribute.begin(), row.attribute.end());
    private_recalc(side, slot);
    std::string before = notice;
    private_attack(side, slot, row.key, true, target_side, target_slot);
    if (notice == before || notice.empty()) {
        notice = "使用 " + row.name;
    } else {
        notice = "使用 " + row.name + " · " + notice;
    }
}
