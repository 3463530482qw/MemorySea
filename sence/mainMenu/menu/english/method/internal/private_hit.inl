int Menu::private_hit(float x, float y) const {
    float top = 0.0f;
    if (record_open || x < item_left || x > item_right) {
        return -1;
    }
    for (int i = 0; i < item_count; i++) {
        top = item_top[i];
        if (y <= top && y >= top - item_height) {
            return i;
        }
    }
    return -1;
}
