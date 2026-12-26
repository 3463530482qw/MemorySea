void Battle::private_activate(const Battle_action& action) {
    if (finished || action.kind == act_end) {
        return;
    }
    int side = moment_side;
    int slot = order_slot[side][act_index];
    int mp = 0;
    int decision = 0;
    private_cost(action, mp, decision);
    Unit_stat& actor = unit_stat[side][slot];
    if (mp > actor.mp_now || decision > decision_left) {
        return;
    }
    actor.mp_now -= mp;
    actor.decision_now = std::max(0, actor.decision_now - decision);
    decision_left = actor.decision_now;
    turn_actions += 1;
    if (action.kind == act_skill) {
        int index = private_find_skill(action.key.c_str());
        if (index >= 0) {
            private_use_skill(side, slot, skill_row[static_cast<size_t>(index)], action.target_side, action.target_slot);
        }
    } else if (action.kind == act_item) {
        int index = private_find_item(action.key.c_str());
        if (index >= 0) {
            private_use_item(side, slot, item_row[static_cast<size_t>(index)], action.index, action.item_slot, action.target_side, action.target_slot);
        }
    } else if (action.kind == act_technique) {
        int index = private_find_technique(action.key.c_str());
        if (index >= 0) {
            private_use_technique(side, slot, technique_row[static_cast<size_t>(index)]);
        }
    } else if (action.kind == act_stance) {
        int index = private_find_stance(action.key.c_str());
        if (index >= 0) {
            private_use_stance(side, slot, stance_row[static_cast<size_t>(index)]);
        }
    }
    private_check_end();
}
