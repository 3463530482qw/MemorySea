void Route::private_paint_next() {
    if (!private_can_advance()) {
        return;
    }
    private_fill(next_left, next_bottom, next_right, next_top, 1.0f, 12, 22, 32, hot_next ? 0.98f : 0.9f);
    private_fill(next_left, next_top - 2.0f, next_right, next_top, 1.1f, gold_red, gold_green, gold_blue, hot_next ? 1.0f : 0.72f);
    float mid_x = (next_left + next_right) * 0.5f;
    private_label(mid_x, next_top - 15.0f, 20.0f, 0.0f, "下一关", "center", hot_next ? gold_red : ink_red, hot_next ? gold_green : ink_green, hot_next ? gold_blue : ink_blue, hot_next ? 1.0f : 0.86f, 1.0f);
}
