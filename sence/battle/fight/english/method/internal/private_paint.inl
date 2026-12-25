void Battle::private_paint() {
    private_paint_sea();
    private_paint_head();
    private_paint_order();
    private_paint_beats();
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            private_paint_slot(side, slot);
        }
    }
}
