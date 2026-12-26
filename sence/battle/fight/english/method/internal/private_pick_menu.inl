void Battle::private_pick_menu(int index) {
    if (finished || index < 0 || index >= static_cast<int>(menu_row.size())) {
        return;
    }
    Battle_action action = menu_row[static_cast<size_t>(index)];
    if (!private_action_available(action)) {
        return;
    }
    if (action.kind == act_skill && action.index >= 0 && action.index < static_cast<int>(skill_row.size())) {
        const Skill_row& row = skill_row[static_cast<size_t>(action.index)];
        if (row.target != "self") {
            pending_action = action;
            choosing_target = true;
            prompt = "为「" + row.name + "」选择目标";
            return;
        }
    } else if (action.kind == act_item && action.index >= 0 && action.index < static_cast<int>(item_row.size())) {
        const Item_row& row = item_row[static_cast<size_t>(action.index)];
        if (row.target != "self") {
            pending_action = action;
            choosing_target = true;
            prompt = "为「" + row.name + "」选择目标";
            return;
        }
    }
    private_submit(action);
}
