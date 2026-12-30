int Menu::private_hit(float x, float y) const {
    if (record_open || setting_open || x < item_left || x > item_right) {
        return -1;
    }
    for (int i = 0; i < item_count; i++) {
        if (y <= hit_top[i] && y >= hit_bottom[i]) {
            return i;
        }
    }
    return -1;
}
