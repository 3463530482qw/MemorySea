bool Battle::private_action_available(const Battle_action& action) {
    if (action.kind == act_end) {
        return true;
    }
    if (action.kind != act_skill && action.kind != act_technique && action.kind != act_item && action.kind != act_stance) {
        return false;
    }
    if (moment_side < 0 || act_index < 0 || act_index >= order_count[moment_side]) {
        return false;
    }
    int side = moment_side;
    int slot = order_slot[side][act_index];
    if (!unit_filled[side][slot] || unit_stat[side][slot].hp_now <= 0) {
        return false;
    }
    int mp = 0;
    int decision = 0;
    private_cost(action, mp, decision);
    if (mp > unit_stat[side][slot].mp_now || decision > decision_left || mp < 0 || decision < 0) {
        return false;
    }
    if (action.kind == act_item) {
        return action.item_slot >= 0 && action.item_slot < item_battle_cap && item_uses[side][slot][action.item_slot] > 0;
    }
    if (action.kind == act_technique) {
        return action.key != technique_now[side][slot];
    }
    if (action.kind == act_stance) {
        return action.key != stance_now[side][slot];
    }
    return action.index >= 0 && action.index < static_cast<int>(skill_row.size());
}
