void Battle::private_submit(const Battle_action& action) {
    if (finished || !awaiting || auto_host) {
        return;
    }
    if (action.kind == act_end) {
        awaiting = false;
        choosing_target = false;
        menu_row.clear();
        prompt.clear();
        notice = "结束回合";
        private_advance();
        return;
    }
    if (!private_action_available(action)) {
        return;
    }
    private_activate(action);
    choosing_target = false;
    pending_action = Battle_action{};
    prompt.clear();
    if (finished) {
        return;
    }
    int side = moment_side;
    int slot = order_slot[side][act_index];
    if (unit_stat[side][slot].hp_now <= 0 || decision_left <= 0 || turn_actions >= battle_rule.max_actions_per_turn) {
        awaiting = false;
        menu_row.clear();
        private_advance();
        return;
    }
    private_build_menu();
    int tab_count = 0;
    for (const Battle_action& entry : menu_row) {
        if (entry.kind == command_tab) {
            tab_count += 1;
        }
    }
    if (choice_page * 4 >= tab_count) {
        choice_page = 0;
    }
    awaiting = true;
}
