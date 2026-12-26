void Prepare::private_paint_bar() {
    bool hot_confirm = private_inside(pointer_x, pointer_y, confirm_left, confirm_bottom, confirm_right, confirm_top);
    private_label(800.0f, 858.0f, 32.0f, 0.0f, "整备", "center", ink_red, ink_green, ink_blue, 0.96f, 1.0f);
    std::string purse = "金币 " + std::to_string(currency);
    private_label(1160.0f, 858.0f, 20.0f, 0.0f, purse.c_str(), "center", gold_red, gold_green, gold_blue, 0.94f, 1.0f);
    if (!notice.empty()) {
        private_label(800.0f, 818.0f, 16.0f, 0.0f, notice.c_str(), "center", gold_red, gold_green, gold_blue, 0.96f, 1.0f);
    }
    private_label((confirm_left + confirm_right) * 0.5f, confirm_top - 14.0f, 22.0f, 0.0f, "确认", "center", hot_confirm ? gold_red : ink_red, hot_confirm ? gold_green : ink_green, hot_confirm ? gold_blue : ink_blue, 0.94f, 1.0f);
}
