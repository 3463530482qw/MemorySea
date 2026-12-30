void Menu::private_paint_record() {
    private_paint_panel();
    label_z = 4.0f;
    private_label(panel_x, 530.0f, 32.0f, "尚无记录", 255, 255, 255, 1.0f, 4.0f);
    private_label(panel_x, 450.0f, 18.0f, "海面上还没有可以翻开的页", 210, 210, 210, 1.0f, 1.0f);
    private_label(panel_x, 340.0f, 18.0f, "点击外侧或 Esc 关闭", 186, 186, 186, 1.0f, 1.0f);
}
