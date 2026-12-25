void Prepare::private_scroll() {
    float wheel = 窗口.mouse.wheel_y;
    窗口.mouse.wheel_y = 0.0f;
    if (wheel == 0.0f) {
        return;
    }
    if (!private_inside(pointer_x, pointer_y, catalog_left, catalog_bottom, catalog_right, catalog_top)) {
        return;
    }
    if (wheel > 0.0f) {
        catalog_scroll -= 1;
    } else {
        catalog_scroll += 1;
    }
    private_clamp_scroll();
}
