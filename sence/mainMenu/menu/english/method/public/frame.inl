void Menu::frame(float pointer_x, float pointer_y, bool click, bool up, bool down, bool confirm, bool back, float frame_seconds, float frame_pulse) {
    seconds = frame_seconds;
    (void)frame_pulse;
    float step = static_cast<float>(窗口.time.dt);
    private_mark(step);
    private_intro(step);
    if (intro_time < intro_span) {
        if (private_intro_skip(click, up, down, confirm, back)) {
            intro_time = intro_span;
        }
        private_paint();
        return;
    }
    bool in_panel = private_in_panel(pointer_x, pointer_y);
    if (record_open) {
        if (back || (click && !in_panel)) {
            record_open = false;
        } else if ((click && in_panel) || confirm) {
            if (private_record_ready()) {
                场景.目标场景 = "pixelDungeon";
            }
        }
        private_paint();
        return;
    }
    if (setting_open) {
        setting_hot = private_setting_hit(pointer_x, pointer_y);
        if (back || (click && !in_panel)) {
            setting_open = false;
        } else if (click && setting_hot) {
            private_flip_setting();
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
    int under = private_hit(pointer_x, pointer_y);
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
