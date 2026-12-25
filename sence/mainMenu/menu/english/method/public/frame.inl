void Menu::frame(float pointer_x, float pointer_y, bool click, bool up, bool down, bool confirm, bool back, float frame_seconds, float frame_pulse) {
    seconds = frame_seconds;
    pulse = frame_pulse;
    in_record = private_in_record(pointer_x, pointer_y);
    if (record_open) {
        if (back || (click && !in_record)) {
            record_open = false;
        } else if ((click && in_record) || confirm) {
            if (private_record_ready()) {
                场景.目标场景 = "pixelDungeon";
            }
        }
        private_paint();
        return;
    }
    if (up) {
        index = (index + item_count - 1) % item_count;
    }
    if (down) {
        index = (index + 1) % item_count;
    }
    under = private_hit(pointer_x, pointer_y);
    if (under >= 0) {
        index = under;
    }
    if ((click && under >= 0) || confirm) {
        private_activate();
    } else if (back) {
        窗口.isrun = false;
    }
    private_paint();
}
