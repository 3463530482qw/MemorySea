void Menu::private_paint_items() {
    for (int i = 0; i < item_count; i++) {
        chosen = i == index;
        private_label(
            anchor_x,
            item_top[i] - 14.0f,
            32.0f,
            item_label[i],
            chosen ? 246 : 176,
            chosen ? 240 : 190,
            chosen ? 230 : 198,
            chosen ? 1.0f : 0.72f,
            2.0f
        );
        if (!chosen) {
            continue;
        }
        mid = item_top[i] - item_height * 0.5f;
        窗口.drawer.picture()
            .from(anchor_x - 78.0f, mid - 4.0f, 1.4f)
            .to(anchor_x - 70.0f, mid + 4.0f, 1.4f)
            .rotation_point(anchor_x - 74.0f, mid, 1.4f)
            .rotation(0.0f, 0.0f, 45.0f)
            .rgba(198, 163, 106, pulse);
        private_fill(anchor_x - 36.0f, item_top[i] - 52.0f, anchor_x + 36.0f, item_top[i] - 50.5f, 1.3f, 198, 163, 106, 0.9f);
    }
    private_label(anchor_x, 58.0f, 15.0f, "方向键选择    回车确认    Esc 离开", 112, 128, 138, 0.68f, 1.0f);
}
