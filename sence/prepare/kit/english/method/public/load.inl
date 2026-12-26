void Prepare::load() {
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    private_read_position();
    private_read_progress();
    private_read_party();
    private_fix_position();
    private_read_enter();
}
