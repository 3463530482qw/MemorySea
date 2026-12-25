void Battle::private_label(float x, float top, float size, const std::string& value, const char* align, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    窗口.drawer.text()
        .font(font_face)
        .from(x, top, label_z)
        .text(value)
        .size(size, 0.0f)
        .spacing(1.0f)
        .align(align)
        .rgba(red, green, blue, alpha);
}
