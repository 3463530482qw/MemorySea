void Battle::private_cost(const Battle_action& action, int& mp, int& decision) {
    mp = 0;
    decision = 0;
    if (action.kind == act_skill) {
        int index = private_find_skill(action.key.c_str());
        if (index >= 0) {
            const Skill_row& row = skill_row[static_cast<size_t>(index)];
            double rate = 1.0;
            const std::string& active = technique_now[moment_side][order_slot[moment_side][act_index]];
            int technique = private_find_technique(active.c_str());
            if (technique >= 0) {
                rate = technique_row[static_cast<size_t>(technique)].mp_cost_rate;
            }
            mp = static_cast<int>(std::llround(row.mp_cost * rate));
            decision = row.decision_cost;
        }
    } else if (action.kind == act_item) {
        int index = private_find_item(action.key.c_str());
        if (index >= 0) {
            mp = item_row[static_cast<size_t>(index)].mp_cost;
            decision = item_row[static_cast<size_t>(index)].decision_cost;
        }
    } else if (action.kind == act_technique) {
        decision = 1;
    } else if (action.kind == act_stance) {
        int index = private_find_stance(action.key.c_str());
        if (index >= 0) {
            decision = stance_row[static_cast<size_t>(index)].decision_cost;
        }
    }
}
