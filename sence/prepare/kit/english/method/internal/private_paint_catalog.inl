void Prepare::private_paint_catalog() {
    private_fill(catalog_left, catalog_bottom, catalog_right, catalog_top, 0.3f, 8, 16, 26, 0.72f);
    private_label(catalog_left + 16.0f, catalog_top - 8.0f, 18.0f, 0.0f, tab_name[tab], "left", gold_red, gold_green, gold_blue, 0.92f, 1.0f);
    const std::vector<Name_row>& list = private_catalog();
    if (list.empty()) {
        return;
    }
    int actor = selected_actor;
    int shown = catalog_visible;
    int remain = static_cast<int>(list.size()) - catalog_scroll;
    if (shown > remain) {
        shown = remain;
    }
    for (int i = 0; i < shown; i++) {
        int index = catalog_scroll + i;
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_catalog_box(i, left, bottom, right, top);
        bool hot = private_inside(pointer_x, pointer_y, left, bottom, right, top);
        const Name_row& row = list[static_cast<size_t>(index)];
        bool held = actor >= 0 && private_held(actor, row.key);
        bool marked = held || row.unread;
        private_fill(left, bottom, right, top, 0.5f, 12, 22, 34, hot ? 0.9f : 0.45f);
        uint8_t red = marked ? gold_red : ink_red;
        uint8_t green = marked ? gold_green : ink_green;
        uint8_t blue = marked ? gold_blue : ink_blue;
        std::string shown = row.name;
        if (row.unread) {
            shown += "  ·  可学习";
        }
        private_label(left + 12.0f, top - 6.0f, 16.0f, 0.0f, shown.c_str(), "left", red, green, blue, marked ? 0.95f : 0.88f, 1.0f);
    }
}
