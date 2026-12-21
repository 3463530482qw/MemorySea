void Menu::private_paint_record() {
    private_fill(0.0f, 0.0f, canvas_w, canvas_h, 3.0f, 4, 8, 12, 0.55f);
    private_fill(record_left, record_bottom, record_right, record_top, 3.4f, 16, 28, 38, 0.98f);
    private_fill(record_left, record_top - 3.0f, record_right, record_top, 3.5f, 198, 163, 106, 0.9f);
    label_z = 4.0f;
    private_label(anchor_x, 430.0f, 40.0f, "尚无记录", 244, 232, 214, 1.0f, 4.0f);
    private_label(anchor_x, 360.0f, 18.0f, "海面上还没有可以翻开的页", 154, 178, 188, 0.86f, 1.0f);
    private_label(anchor_x, 270.0f, 15.0f, "点击外侧或 Esc 关闭", 176, 190, 198, 0.7f, 1.0f);
}
