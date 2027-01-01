void Route::private_paint_ending() {
    if (!ending_open) {
        return;
    }
    float mid_x = (end_left + end_right) * 0.5f;
    float leave_x = (leave_left + leave_right) * 0.5f;
    private_fill(0.0f, 0.0f, canvas_w, canvas_h, 3.0f, 4, 8, 14, 0.62f);
    private_fill(end_left, end_bottom, end_right, end_top, 3.2f, 8, 16, 26, 0.96f);
    private_fill(end_left, end_top - 2.0f, end_right, end_top, 3.3f, gold_red, gold_green, gold_blue, 0.9f);
    private_fill(end_left, end_bottom, end_left + 2.0f, end_top, 3.3f, gold_red, gold_green, gold_blue, 0.7f);
    private_fill(end_right - 2.0f, end_bottom, end_right, end_top, 3.3f, gold_red, gold_green, gold_blue, 0.7f);
    private_fill(end_left, end_bottom, end_right, end_bottom + 2.0f, 3.3f, gold_red, gold_green, gold_blue, 0.7f);
    label_z = 3.6f;
    private_label(mid_x, 600.0f, 28.0f, 0.0f, "五关已尽", "center", gold_red, gold_green, gold_blue, 0.98f, 1.0f);
    private_label(mid_x, 530.0f, 18.0f, 0.0f, "海面已经安静下来", "center", ink_red, ink_green, ink_blue, 0.9f, 1.0f);
    private_fill(leave_left, leave_bottom, leave_right, leave_top, 3.4f, 12, 22, 32, hot_leave ? 0.98f : 0.9f);
    private_fill(leave_left, leave_top - 2.0f, leave_right, leave_top, 3.5f, gold_red, gold_green, gold_blue, hot_leave ? 1.0f : 0.72f);
    private_label(leave_x, leave_top - 15.0f, 20.0f, 0.0f, "回到海面", "center", hot_leave ? gold_red : ink_red, hot_leave ? gold_green : ink_green, hot_leave ? gold_blue : ink_blue, hot_leave ? 1.0f : 0.9f, 1.0f);
    private_label(mid_x, 300.0f, 16.0f, 0.0f, "点击按钮或按 Esc 离开", "center", dim_red, dim_green, dim_blue, 0.8f, 1.0f);
    label_z = 2.0f;
}
