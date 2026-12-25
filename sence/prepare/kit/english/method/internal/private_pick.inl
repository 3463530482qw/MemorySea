int Prepare::private_pick(float x, float y) const {
    if (private_inside(x, y, confirm_left, confirm_bottom, confirm_right, confirm_top)) {
        return 2;
    }
    float left = 0.0f;
    float bottom = 0.0f;
    float right = 0.0f;
    float top = 0.0f;
    for (int i = 0; i < position_count; i++) {
        private_card_box(i, left, bottom, right, top);
        if (private_inside(x, y, left, bottom, right, top)) {
            return 10 + i;
        }
    }
    for (int i = 0; i < tab_count; i++) {
        private_tab_box(i, left, bottom, right, top);
        if (private_inside(x, y, left, bottom, right, top)) {
            return 30 + i;
        }
    }
    int count = private_slot_count();
    for (int i = 0; i < count; i++) {
        private_slot_box(i, left, bottom, right, top);
        if (private_inside(x, y, left, bottom, right, top)) {
            return 100 + i;
        }
    }
    int catalog_count = static_cast<int>(private_catalog().size());
    int shown = catalog_visible;
    if (shown > catalog_count - catalog_scroll) {
        shown = catalog_count - catalog_scroll;
    }
    if (shown < 0) {
        shown = 0;
    }
    for (int i = 0; i < shown; i++) {
        private_catalog_box(i, left, bottom, right, top);
        if (private_inside(x, y, left, bottom, right, top)) {
            return 200 + catalog_scroll + i;
        }
    }
    return 0;
}
