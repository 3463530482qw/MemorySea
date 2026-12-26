void Battle::private_use_technique(int side, int slot, const Technique_row& row) {
    technique_now[side][slot] = row.key;
    private_recalc(side, slot);
    private_add_buff(side, slot, row.buff);
    notice = "技巧 · " + row.name;
}
