void Route_make::private_label(float x, float top, float size, float line, const char* value, const char* align, uint8_t red, uint8_t green, uint8_t blue, float alpha, float gap) {
    窗口.drawer.text()
        .font(font_face)
        .from(x, top, label_z)
        .text(value)
        .size(size, line)
        .spacing(gap)
        .align(align)
        .rgba(red, green, blue, alpha);
}
