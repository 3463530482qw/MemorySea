void Role::load() {
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    forward_right = canvas_w - back_left;
    forward_left = forward_right - (back_right - back_left);
    forward_bottom = back_bottom;
    forward_top = back_top;
    private_read_role();
}
