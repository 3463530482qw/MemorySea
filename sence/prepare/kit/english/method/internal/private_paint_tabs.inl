void Prepare::private_paint_tabs() {
    for (int i = 0; i < tab_count; i++) {
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_tab_box(i, left, bottom, right, top);
        bool selected = i == tab;
        bool hot = private_inside(pointer_x, pointer_y, left, bottom, right, top);
        private_fill(left, bottom, right, top, 0.4f, 10, 18, 28, selected ? 0.92f : 0.55f);
        if (selected || hot) {
            private_fill(left, bottom, right, bottom + 2.0f, 0.7f, gold_red, gold_green, gold_blue, selected ? 0.95f : 0.45f);
        }
        uint8_t red = selected || hot ? gold_red : ink_red;
        uint8_t green = selected || hot ? gold_green : ink_green;
        uint8_t blue = selected || hot ? gold_blue : ink_blue;
        private_label((left + right) * 0.5f, top - 16.0f, 18.0f, 0.0f, tab_name[i], "center", red, green, blue, 0.94f, 1.0f);
    }
}
