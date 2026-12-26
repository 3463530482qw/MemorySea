void Battle::private_build_choice() {
    choice_row.clear();
    if (moment_side < 0 || moment_side >= side_count || act_index < 0 || act_index >= order_count[moment_side]) {
        return;
    }
    int side = moment_side;
    int slot = order_slot[side][act_index];
    if (!unit_filled[side][slot] || unit_stat[side][slot].hp_now <= 0) {
        return;
    }
    auto affordable = [&](const Battle_action& action) {
        int mp = 0;
        int decision = 0;
        private_cost(action, mp, decision);
        return mp <= unit_stat[side][slot].mp_now && decision <= decision_left && decision >= 0;
    };
    std::vector<std::string> skills = unit_skill_list[side][slot];
    int stance_index = private_find_stance(stance_now[side][slot].c_str());
    if (stance_index >= 0) {
        for (const std::string& key : stance_row[static_cast<size_t>(stance_index)].skill_key) {
            if (std::find(skills.begin(), skills.end(), key) == skills.end()) {
                skills.push_back(key);
            }
        }
    }
    for (const std::string& key : skills) {
        int index = private_find_skill(key.c_str());
        if (index < 0) {
            continue;
        }
        Battle_action action;
        action.kind = act_skill;
        action.key = key;
        action.index = index;
        if (affordable(action)) {
            choice_row.push_back(action);
        }
    }
    for (int i = 0; i < static_cast<int>(unit_technique_list[side][slot].size()); i++) {
        const std::string& key = unit_technique_list[side][slot][static_cast<size_t>(i)];
        if (key == technique_now[side][slot]) {
            continue;
        }
        Battle_action action;
        action.kind = act_technique;
        action.key = key;
        action.index = private_find_technique(key.c_str());
        if (action.index >= 0 && affordable(action)) {
            choice_row.push_back(action);
        }
    }
    for (int i = 0; i < static_cast<int>(unit_item_list[side][slot].size()); i++) {
        if (item_uses[side][slot][i] <= 0) {
            continue;
        }
        const std::string& key = unit_item_list[side][slot][static_cast<size_t>(i)];
        Battle_action action;
        action.kind = act_item;
        action.key = key;
        action.index = private_find_item(key.c_str());
        action.item_slot = i;
        if (action.index >= 0 && affordable(action)) {
            choice_row.push_back(action);
        }
    }
    for (const std::string& key : stance_list[side][slot]) {
        if (key == stance_now[side][slot]) {
            continue;
        }
        Battle_action action;
        action.kind = act_stance;
        action.key = key;
        action.index = private_find_stance(key.c_str());
        if (action.index >= 0 && affordable(action)) {
            choice_row.push_back(action);
        }
    }
    Battle_action end;
    end.kind = act_end;
    end.key = "结束回合";
    choice_row.push_back(end);
}
