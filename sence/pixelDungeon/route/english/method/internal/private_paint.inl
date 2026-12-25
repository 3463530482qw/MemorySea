void Route::private_paint() {
    label_z = 2.0f;
    private_mark_hot();
    private_paint_sea();
    private_paint_well();
    private_paint_edges();
    private_paint_nodes();
    private_paint_bar();
    private_paint_back();
    private_paint_side();
}
