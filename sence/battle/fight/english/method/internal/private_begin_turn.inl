void Battle::private_begin_turn() {
    if (finished) {
        return;
    }
    int side = moment_side;
    int slot = order_slot[side][act_index];
    std::vector<Unit_buff>& buffs = unit_buff[side][slot];
    for (Unit_buff& buff : buffs) {
        buff.remaining -= 1;
    }
    buffs.erase(std::remove_if(buffs.begin(), buffs.end(), [](const Unit_buff& buff) { return buff.remaining <= 0; }), buffs.end());
    private_recalc(side, slot);
    Unit_stat& actor = unit_stat[side][slot];
    actor.decision_now = std::min(actor.decision, actor.decision_now + std::max(0, actor.decision_recover));
    decision_left = actor.decision_now;
    turn_actions = 0;
    notice = unit_name[side][slot] + " 行动";
    prompt.clear();
    choosing_target = false;
    pending_action = Battle_action{};
    menu_row.clear();
    choice_row.clear();
    choice_page = 0;
    if (side == side_ally && slot == slot_main && !auto_host) {
        if (command_tab != act_skill && command_tab != act_technique && command_tab != act_item && command_tab != act_stance) {
            command_tab = act_skill;
        }
        awaiting = true;
        private_build_menu();
        return;
    }
    awaiting = false;
    private_auto_turn();
}
