void Battle::private_read_unit() {
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            unit_filled[side][slot] = false;
            unit_key[side][slot].clear();
            unit_name[side][slot].clear();
            unit_speed[side][slot] = 0;
            unit_stat[side][slot] = Unit_stat{};
            unit_base[side][slot] = Unit_stat{};
            stance_now[side][slot].clear();
            stance_list[side][slot].clear();
            unit_skill_list[side][slot].clear();
            unit_technique_list[side][slot].clear();
            unit_item_list[side][slot].clear();
            unit_buff[side][slot].clear();
            unit_extra[side][slot].clear();
            technique_now[side][slot].clear();
            for (int item = 0; item < item_battle_cap; item++) {
                item_uses[side][slot][item] = 0;
            }
        }
    }
    private_read_collection();
    private_read_party();
    private_read_enemy();
}
