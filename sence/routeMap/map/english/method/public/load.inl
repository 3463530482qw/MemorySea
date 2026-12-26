void Route_make::load() {
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    base_seed = static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
    if (base_seed == 0) {
        base_seed = 1;
    }
    made_count = 0;
    hold_at = 0.0f;
}
