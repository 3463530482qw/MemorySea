bool Menu::private_in_panel(float x, float y) const {
    return x >= panel_left && x <= panel_right && y >= panel_bottom && y <= panel_top;
}
