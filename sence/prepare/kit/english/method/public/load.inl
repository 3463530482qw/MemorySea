void Prepare::load() {
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    notice.clear();
    private_read_progress();
    private_read_collection();
    private_read_party();
    private_read_enter();
}
