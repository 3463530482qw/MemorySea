void Battle::private_advance() {
    if (moment_kind == moment_open) {
        moment_kind = moment_begin;
        moment_step = 0;
        moment_side = first_side;
        act_index = 0;
        phase_span = span_begin;
        return;
    }
    if (moment_kind == moment_begin) {
        moment_kind = moment_act;
        act_index = 0;
        phase_span = span_act;
        return;
    }
    if (moment_kind == moment_act) {
        int count = order_count[moment_side];
        if (count > 0 && act_index + 1 < count) {
            act_index += 1;
            phase_span = span_act;
            return;
        }
        moment_kind = moment_end;
        phase_span = span_end;
        return;
    }
    if (moment_step == 0) {
        moment_step = 1;
        moment_side = side_count - 1 - first_side;
    } else {
        moment_step = 0;
        moment_side = first_side;
    }
    moment_kind = moment_begin;
    act_index = 0;
    phase_span = span_begin;
}
