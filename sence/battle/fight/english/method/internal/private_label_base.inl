void Battle::private_label_base(float x, float baseline, float size, const std::string& value, const char* align, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    private_label(x, baseline + static_cast<float>(字体.ascent(size)), size, value, align, red, green, blue, alpha);
}
