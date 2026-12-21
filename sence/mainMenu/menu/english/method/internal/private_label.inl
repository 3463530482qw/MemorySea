void Menu::private_label(float x, float top, float size, const char* value, uint8_t red, uint8_t green, uint8_t blue, float alpha, float gap) {
    窗口.drawer.text()
        .font(font_face)
        .from(x, top, label_z)
        .text(value)
        .size(size, 0.0f)
        .spacing(gap)
        .align("center")
        .rgba(red, green, blue, alpha);
}
