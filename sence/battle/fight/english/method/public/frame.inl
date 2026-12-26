void Battle::frame(float frame_x, float frame_y, bool frame_click, float frame_seconds, float frame_pulse) {
    pointer_x = frame_x;
    pointer_y = frame_y;
    click = frame_click;
    seconds = frame_seconds;
    pulse = frame_pulse;
    if (!clock_ready) {
        clock_ready = true;
        phase_mark = seconds;
        private_advance();
    }
    if (finished) {
        if (click && private_inside(pointer_x, pointer_y, 650.0f, 68.0f, 950.0f, 122.0f)) {
            if (result_win && !collection_member.empty()) {
                场景.目标场景 = "pixelDungeon";
            } else {
                场景.目标场景 = "主菜单";
            }
        }
        private_paint();
        return;
    }
    bool on_auto = private_inside(pointer_x, pointer_y, 1374.0f, 840.0f, 1552.0f, 880.0f);
    if (click && on_auto) {
        auto_host = !auto_host;
        if (auto_host && awaiting) {
            awaiting = false;
            choosing_target = false;
            pending_action = Battle_action{};
            prompt.clear();
            menu_row.clear();
            choice_row.clear();
            private_auto_turn();
        }
    } else if (click && awaiting && !auto_host) {
        private_click_ui();
    }
    private_paint();
}
