void Battle::private_add_buff(int side, int slot, const std::vector<Skill_buff>& buffs) {
    if (!unit_filled[side][slot]) {
        return;
    }
    for (const Skill_buff& buff : buffs) {
        if (buff.duration <= 0 || buff.attribute.empty()) {
            continue;
        }
        Unit_buff active;
        active.attribute = buff.attribute;
        active.remaining = buff.duration;
        unit_buff[side][slot].push_back(active);
    }
    private_recalc(side, slot);
}
