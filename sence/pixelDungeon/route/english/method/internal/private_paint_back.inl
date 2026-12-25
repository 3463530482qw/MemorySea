void Route::private_paint_back() {
    private_fill(back_left, back_bottom, back_right, back_top, 1.0f, 12, 22, 32, hot_save ? 0.98f : 0.9f);
    private_fill(back_left, back_top - 2.0f, back_right, back_top, 1.1f, gold_red, gold_green, gold_blue, hot_save ? 1.0f : 0.72f);
    float mid_x = (back_left + back_right) * 0.5f;
    private_label(mid_x, back_top - 15.0f, 20.0f, 0.0f, "保存", "center", hot_save ? gold_red : ink_red, hot_save ? gold_green : ink_green, hot_save ? gold_blue : ink_blue, hot_save ? 1.0f : 0.86f, 1.0f);
    if (saved_at >= 0.0f && seconds - saved_at < 1.5f) {
        private_label(back_right + 18.0f, back_top - 15.0f, 18.0f, 0.0f, "已保存", "left", gold_red, gold_green, gold_blue, 0.95f, 1.0f);
    }
}
