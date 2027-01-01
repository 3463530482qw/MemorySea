void Route::load() {
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    private_read_progress();
    private_read_camp(false);
    private_read_map();
    private_apply_result();
    private_place_view();
}
