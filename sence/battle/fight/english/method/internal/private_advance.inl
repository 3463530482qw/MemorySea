void Battle::private_advance() {
    private_check_end();
    if (finished) {
        return;
    }
    int side = moment_side;
    int start = act_index + 1;
    if (moment_kind == moment_open) {
        side = first_side;
        start = 0;
        moment_step = 0;
    }
    for (int leg = 0; leg < side_count * 2 + 2; leg++) {
        while (start < order_count[side]) {
            int index = start;
            int slot = order_slot[side][index];
            start += 1;
            if (!unit_filled[side][slot] || unit_stat[side][slot].hp_now <= 0) {
                continue;
            }
            moment_side = side;
            act_index = index;
            moment_kind = moment_act;
            phase_span = span_act;
            private_begin_turn();
            return;
        }
        if (side != first_side) {
            round_number += 1;
        }
        side = side == first_side ? side_count - 1 - first_side : first_side;
        moment_step = side == first_side ? 0 : 1;
        start = 0;
    }
}
