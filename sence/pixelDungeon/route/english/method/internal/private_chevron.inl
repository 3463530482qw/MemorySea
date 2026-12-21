void Route::private_chevron(float tip_x, float tip_y, float direction, float arm, bool hot) {
    float far_x = tip_x + direction * arm;
    float left = tip_x < far_x ? tip_x : far_x;
    float right = tip_x < far_x ? far_x : tip_x;
    uint8_t red = hot ? ink_red : gold_red;
    uint8_t green = hot ? ink_green : gold_green;
    uint8_t blue = hot ? ink_blue : gold_blue;
    float alpha = hot ? 1.0f : 0.78f;
    窗口.drawer.picture()
        .from(left, tip_y - 3.8f, 1.2f)
        .to(right, tip_y + 3.8f, 1.2f)
        .rotation_point(tip_x, tip_y, 1.2f)
        .rotation(0.0f, 0.0f, 32.0f)
        .rgba(red, green, blue, alpha);
    窗口.drawer.picture()
        .from(left, tip_y - 3.8f, 1.2f)
        .to(right, tip_y + 3.8f, 1.2f)
        .rotation_point(tip_x, tip_y, 1.2f)
        .rotation(0.0f, 0.0f, -32.0f)
        .rgba(red, green, blue, alpha);
}
