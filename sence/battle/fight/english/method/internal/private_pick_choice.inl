int Battle::private_pick_choice() {
    int best = -1;
    double best_score = -1.0e18;
    for (int i = 0; i < static_cast<int>(choice_row.size()); i++) {
        const Battle_action& action = choice_row[static_cast<size_t>(i)];
        double score = 0.0;
        if (action.kind == act_skill) {
            score = 1000.0 + skill_row[static_cast<size_t>(action.index)].damage_rate * 100.0
                - skill_row[static_cast<size_t>(action.index)].mp_cost;
        } else if (action.kind == act_item) {
            score = 800.0 + item_row[static_cast<size_t>(action.index)].damage_rate * 100.0;
        } else if (action.kind == act_technique) {
            score = 1200.0 + technique_row[static_cast<size_t>(action.index)].final_damage_rate * 100.0;
        } else if (action.kind == act_stance) {
            score = 100.0 + stance_row[static_cast<size_t>(action.index)].decision_cost * -1.0;
        } else {
            continue;
        }
        if (score > best_score) {
            best_score = score;
            best = i;
        }
    }
    return best;
}
