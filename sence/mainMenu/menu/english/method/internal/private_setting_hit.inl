bool Menu::private_setting_hit(float x, float y) const {
    return x >= panel_left + 40.0f && x <= panel_right - 40.0f && y >= setting_row_bottom && y <= setting_row_top;
}
