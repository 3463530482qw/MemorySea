void Battle::private_use_skill(int side, int slot, const Skill_row& row, int target_side, int target_slot) {
    private_attack(side, slot, row.key, false, target_side, target_slot);
}
