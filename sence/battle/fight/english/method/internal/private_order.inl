void Battle::private_order() {
    for (int side = 0; side < side_count; side++) {
        order_count[side] = 0;
        for (int slot = 0; slot < slot_count; slot++) {
            if (!unit_filled[side][slot]) {
                continue;
            }
            int at = order_count[side];
            order_slot[side][at] = slot;
            order_count[side] = at + 1;
            int cursor = at;
            while (cursor > 0) {
                int prev = order_slot[side][cursor - 1];
                int here = order_slot[side][cursor];
                if (unit_speed[side][here] <= unit_speed[side][prev]) {
                    break;
                }
                order_slot[side][cursor - 1] = here;
                order_slot[side][cursor] = prev;
                cursor -= 1;
            }
        }
    }
}
