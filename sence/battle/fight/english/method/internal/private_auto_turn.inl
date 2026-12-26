void Battle::private_auto_turn() {
    while (!finished) {
        if (turn_actions >= battle_rule.max_actions_per_turn) {
            break;
        }
        int side = moment_side;
        int slot = order_slot[side][act_index];
        if (!unit_filled[side][slot] || unit_stat[side][slot].hp_now <= 0) {
            break;
        }
        private_build_choice();
        int pick = private_pick_choice();
        if (pick < 0) {
            break;
        }
        Battle_action action = choice_row[static_cast<size_t>(pick)];
        private_activate(action);
    }
    if (!finished) {
        awaiting = false;
        choice_row.clear();
        private_advance();
    }
}
