bool Menu::private_in_record(float x, float y) const {
    return x >= record_left && x <= record_right && y >= record_bottom && y <= record_top;
}
