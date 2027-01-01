void Menu::private_paint_setting() {
    private_paint_panel();
    label_z = 4.0f;
    private_label(panel_x, 680.0f, 32.0f, "设置", 255, 255, 255, 1.0f, 4.0f);
    private_fill(panel_left + 48.0f, setting_row_bottom, panel_right - 48.0f, setting_row_top, 3.2f, 255, 255, 255, setting_hot ? 0.16f : 0.06f);
    private_label(panel_x, 540.0f, 32.0f, "全屏", 255, 255, 255, 1.0f, 4.0f);
    private_label(panel_x, 470.0f, 18.0f, setting_full ? "开" : "关", 255, 229, 238, 1.0f, 1.0f);
    private_label(panel_x, 300.0f, 18.0f, "点这一行切换，立刻生效", 210, 210, 210, 1.0f, 1.0f);
    private_label(panel_x, 180.0f, 18.0f, "点击外侧或 Esc 关闭", 186, 186, 186, 1.0f, 1.0f);
}
