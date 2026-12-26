void Battle::private_paint() {
    if (finished) {
        private_paint_result();
        return;
    }
    private_paint_background();
    private_paint_topbar();
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            private_paint_dossier(side, slot);
        }
    }
    private_paint_dock();
}
