void Route::frame(float frame_x, float frame_y, bool click, bool back, float frame_seconds, float frame_pulse) {
    pointer_x = frame_x;
    pointer_y = frame_y;
    seconds = frame_seconds;
    pulse = frame_pulse;
    if (back) {
        场景.目标场景 = "角色选择";
    } else if (click) {
        private_apply(private_pick(pointer_x, pointer_y));
    }
    private_paint();
}
