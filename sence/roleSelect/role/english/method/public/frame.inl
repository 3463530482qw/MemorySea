void Role::frame(float frame_x, float frame_y, bool click, bool left, bool right, bool up, bool down, bool back, float frame_seconds, float frame_pulse) {
    pointer_x = frame_x;
    pointer_y = frame_y;
    seconds = frame_seconds;
    pulse = frame_pulse;
    if (left) {
        role_index = (role_index + role_count - 1) % role_count;
    }
    if (right) {
        role_index = (role_index + 1) % role_count;
    }
    if (up) {
        difficulty_index = (difficulty_index + difficulty_count - 1) % difficulty_count;
    }
    if (down) {
        difficulty_index = (difficulty_index + 1) % difficulty_count;
    }
    if (back) {
        场景.目标场景 = "主菜单";
    } else if (click) {
        private_apply(private_pick(pointer_x, pointer_y));
    }
    private_paint();
}
