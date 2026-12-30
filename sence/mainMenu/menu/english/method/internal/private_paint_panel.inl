void Menu::private_paint_panel() {
    float arm_x = 180.0f;
    float arm_y = 110.0f;
    float half = 1.0f;
    float z = 3.4f;
    private_fill(0.0f, 0.0f, canvas_w, canvas_h, 3.0f, 0, 0, 0, 0.72f);
    private_fill(panel_left - 8.0f, panel_bottom - 8.0f, panel_right + 8.0f, panel_top + 8.0f, 3.1f, 0, 0, 0, 1.0f);
    private_fill(panel_left - half, panel_top - half, panel_left + arm_x, panel_top + half, z, 255, 255, 255, 1.0f);
    private_fill(panel_right - arm_x, panel_top - half, panel_right + half, panel_top + half, z, 255, 255, 255, 1.0f);
    private_fill(panel_left - half, panel_bottom - half, panel_left + arm_x, panel_bottom + half, z, 255, 255, 255, 1.0f);
    private_fill(panel_right - arm_x, panel_bottom - half, panel_right + half, panel_bottom + half, z, 255, 255, 255, 1.0f);
    private_fill(panel_left - half, panel_top - arm_y, panel_left + half, panel_top + half, z, 255, 255, 255, 1.0f);
    private_fill(panel_right - half, panel_top - arm_y, panel_right + half, panel_top + half, z, 255, 255, 255, 1.0f);
    private_fill(panel_left - half, panel_bottom - half, panel_left + half, panel_bottom + arm_y, z, 255, 255, 255, 1.0f);
    private_fill(panel_right - half, panel_bottom - half, panel_right + half, panel_bottom + arm_y, z, 255, 255, 255, 1.0f);
}
