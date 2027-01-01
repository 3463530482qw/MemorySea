void Route::private_paint_notice() {
    if (room_notice.empty() || notice_at < 0.0f || seconds - notice_at >= 2.2f) {
        return;
    }
    float left = title_x - 180.0f;
    float right = title_x + 180.0f;
    private_fill(left, 96.0f, right, 148.0f, 3.2f, 8, 16, 26, 0.94f);
    private_fill(left, 146.0f, right, 148.0f, 3.3f, gold_red, gold_green, gold_blue, 0.9f);
    label_z = 3.5f;
    private_label(title_x, 136.0f, 18.0f, 0.0f, room_notice.c_str(), "center", gold_red, gold_green, gold_blue, 0.98f, 1.0f);
    label_z = 2.0f;
}
