void Route::private_scroll(bool click) {
    float dt = seconds - scroll_mark;
    scroll_mark = seconds;
    if (dt < 0.0f || dt > 0.1f) {
        dt = 0.016f;
    }
    if (窗口.key.hold(Gnik_luos::yk_up)) {
        scroll_y += dt * 480.0f;
    }
    if (窗口.key.hold(Gnik_luos::yk_down)) {
        scroll_y -= dt * 480.0f;
    }
    float wheel = 窗口.mouse.wheel_y;
    窗口.mouse.wheel_y = 0.0f;
    if (wheel != 0.0f) {
        scroll_y += wheel * 96.0f;
    }
    bool right = 窗口.key.hold(Gnik_luos::yk_rbutton);
    bool in_map = private_inside(pointer_x, pointer_y, view_left, view_bottom, bar_left, view_top);
    if (right && (drag_on || in_map)) {
        if (!drag_on) {
            drag_on = true;
            drag_y = pointer_y;
        } else {
            scroll_y += drag_y - pointer_y;
            drag_y = pointer_y;
        }
    } else {
        drag_on = false;
    }
    private_thumb();
    bool left = 窗口.key.hold(Gnik_luos::yk_lbutton);
    bool on_bar = private_inside(pointer_x, pointer_y, bar_left, view_bottom, bar_right, view_top);
    if (bar_drag) {
        if (!left) {
            bar_drag = false;
        }
    } else if (click && on_bar) {
        bar_drag = true;
    }
    if (bar_drag) {
        float span = (view_top - view_bottom) - (thumb_top - thumb_bottom);
        if (span > 1.0f && scroll_max > 0.0f) {
            float along = (pointer_y - view_bottom - (thumb_top - thumb_bottom) * 0.5f) / span;
            if (along < 0.0f) {
                along = 0.0f;
            }
            if (along > 1.0f) {
                along = 1.0f;
            }
            scroll_y = along * scroll_max;
        }
    }
    private_clamp_scroll();
    private_thumb();
}
