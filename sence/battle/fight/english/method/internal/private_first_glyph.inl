std::string Battle::private_first_glyph(const std::string& value) const {
    if (value.empty()) {
        return value;
    }
    unsigned char first = static_cast<unsigned char>(value[0]);
    size_t length = 1;
    if ((first & 0xe0) == 0xc0) {
        length = 2;
    } else if ((first & 0xf0) == 0xe0) {
        length = 3;
    } else if ((first & 0xf8) == 0xf0) {
        length = 4;
    }
    return value.substr(0, std::min(length, value.size()));
}
