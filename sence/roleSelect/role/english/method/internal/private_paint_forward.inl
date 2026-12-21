void Role::private_paint_forward() {
    float mid_y = (forward_bottom + forward_top) * 0.5f;
    private_fill(forward_left, forward_bottom, forward_right, forward_top, 1.0f, 12, 22, 32, hot_forward ? 0.98f : 0.9f);
    private_fill(forward_left, forward_top - 2.0f, forward_right, forward_top, 1.1f, gold_red, gold_green, gold_blue, hot_forward ? 1.0f : 0.72f);
    private_chevron(forward_right - 24.0f, mid_y, -1.0f, 18.0f, hot_forward);
    private_label(
        forward_right - 92.0f,
        forward_top - 15.0f,
        20.0f,
        0.0f,
        "前进",
        "left",
        hot_forward ? gold_red : ink_red,
        hot_forward ? gold_green : ink_green,
        hot_forward ? gold_blue : ink_blue,
        hot_forward ? 1.0f : 0.86f,
        1.0f
    );
}
