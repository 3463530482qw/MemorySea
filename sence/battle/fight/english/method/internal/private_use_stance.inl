void Battle::private_use_stance(int side, int slot, const Stance_row& row) {
    stance_now[side][slot] = row.key;
    private_recalc(side, slot);
    private_add_buff(side, slot, row.buff);
    notice = "姿态 · " + row.name;
}
