void Menu::private_paint_setting() {
    private_paint_panel();
    label_z = 4.0f;
    private_label(panel_x, 500.0f, 32.0f, "设置", 255, 255, 255, 1.0f, 4.0f);
    private_label(panel_x, 360.0f, 18.0f, "点击外侧或 Esc 关闭", 210, 210, 210, 1.0f, 1.0f);
}
