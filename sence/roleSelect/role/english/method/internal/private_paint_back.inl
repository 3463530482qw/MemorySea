void Role::private_paint_back() {
    float mid_y = (back_bottom + back_top) * 0.5f;
    private_fill(back_left, back_bottom, back_right, back_top, 1.0f, 12, 22, 32, hot_back ? 0.98f : 0.9f);
    private_fill(back_left, back_top - 2.0f, back_right, back_top, 1.1f, gold_red, gold_green, gold_blue, hot_back ? 1.0f : 0.72f);
    private_chevron(back_left + 24.0f, mid_y, 1.0f, 18.0f, hot_back);
    private_label(
        back_left + 52.0f,
        back_top - 15.0f,
        20.0f,
        0.0f,
        "返回",
        "left",
        hot_back ? gold_red : ink_red,
        hot_back ? gold_green : ink_green,
        hot_back ? gold_blue : ink_blue,
        hot_back ? 1.0f : 0.86f,
        1.0f
    );
}
