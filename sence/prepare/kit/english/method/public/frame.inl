void Prepare::frame(float frame_x, float frame_y, bool click, bool, float frame_seconds, float frame_pulse) {
    pointer_x = frame_x;
    pointer_y = frame_y;
    seconds = frame_seconds;
    pulse = frame_pulse;
    private_scroll();
    if (click) {
        private_apply(private_pick(pointer_x, pointer_y));
    }
    if (场景.目标场景 != "整备") {
        return;
    }
    private_paint();
}
