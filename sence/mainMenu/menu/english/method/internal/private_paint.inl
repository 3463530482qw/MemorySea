void Menu::private_paint() {
    label_z = 2.0f;
    private_paint_back();
    private_paint_frame();
    private_paint_title();
    private_paint_items();
    if (record_open) {
        private_paint_record();
    }
    if (setting_open) {
        private_paint_setting();
    }
}
