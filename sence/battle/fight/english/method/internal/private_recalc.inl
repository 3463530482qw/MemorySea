void Battle::private_recalc(int side, int slot) {
    if (!unit_filled[side][slot]) {
        return;
    }
    int hp = unit_stat[side][slot].hp_now;
    int mp = unit_stat[side][slot].mp_now;
    int decision = unit_stat[side][slot].decision_now;
    int imbalance = unit_stat[side][slot].imbalance_now;
    int element = unit_stat[side][slot].element_now;
    Unit_stat next = unit_base[side][slot];
    auto apply = [&](const std::vector<Stance_change>& changes) {
        for (const Stance_change& change : changes) {
            int field = private_find_stat(change.key.c_str());
            if (field >= 0) {
                next.*(stat_field[field].value) += change.value;
            }
        }
    };
    int stance = private_find_stance(stance_now[side][slot].c_str());
    if (stance >= 0) {
        apply(stance_row[static_cast<size_t>(stance)].attribute);
    }
    int technique = private_find_technique(technique_now[side][slot].c_str());
    if (technique >= 0) {
        apply(technique_row[static_cast<size_t>(technique)].attribute);
    }
    apply(unit_extra[side][slot]);
    for (const Unit_buff& buff : unit_buff[side][slot]) {
        apply(buff.attribute);
    }
    next.decision = std::max(0, next.decision);
    next.decision_now = std::clamp(decision, 0, next.decision);
    next.hp_max = std::max(0, next.hp_max);
    next.mp_max = std::max(0, next.mp_max);
    next.imbalance_max = std::max(0, next.imbalance_max);
    next.element_max = std::max(0, next.element_max);
    next.hp_now = std::clamp(hp, 0, next.hp_max);
    next.mp_now = std::clamp(mp, 0, next.mp_max);
    next.imbalance_now = std::clamp(imbalance, 0, next.imbalance_max);
    next.element_now = std::clamp(element, 0, next.element_max);
    unit_stat[side][slot] = next;
    unit_speed[side][slot] = next.speed;
}
