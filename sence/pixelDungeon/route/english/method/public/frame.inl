void Route::frame(float frame_x, float frame_y, bool click, bool back, float frame_seconds, float frame_pulse) {
    pointer_x = frame_x;
    pointer_y = frame_y;
    seconds = frame_seconds;
    pulse = frame_pulse;
    if (arrival_pending) {
        arrived_at = seconds;
        arrival_pending = false;
    }
    if (ending_open) {
        int pick = private_pick(pointer_x, pointer_y);
        private_paint();
        if (back || (click && pick == 4)) {
            场景.目标场景 = "主菜单";
        }
        return;
    }
    if (shop_open) {
        int pick = private_shop_pick(pointer_x, pointer_y);
        hot_shop_rest = pick == 1;
        hot_shop_item = pick == 2;
        hot_shop_leave = pick == 3;
        if (back || (click && pick == 3)) {
            shop_open = false;
        } else if (click && pick == 1) {
            private_shop_heal();
        } else if (click && pick == 2) {
            private_shop_item();
        }
        private_paint();
        return;
    }
    hot_shop_rest = false;
    hot_shop_item = false;
    hot_shop_leave = false;
    private_scroll(click);
    if (click && !bar_drag) {
        private_apply(private_pick(pointer_x, pointer_y));
    }
    private_paint();
}
