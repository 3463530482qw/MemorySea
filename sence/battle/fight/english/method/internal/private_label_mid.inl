void Battle::private_label_mid(float x, float center_y, float size, const std::string& value, const char* align, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    float top = center_y + static_cast<float>(字体.line_height(size) * 0.5);
    private_label(x, top, size, value, align, red, green, blue, alpha);
}
