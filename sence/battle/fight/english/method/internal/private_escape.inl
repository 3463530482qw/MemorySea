std::string Battle::private_escape(const std::string& value) const {
    std::string escaped;
    escaped.reserve(value.size());
    const char* digits = "0123456789abcdef";
    for (unsigned char byte : value) {
        if (byte == '"' || byte == '\\') {
            escaped += '\\';
            escaped += static_cast<char>(byte);
        } else if (byte == '\n') {
            escaped += "\\n";
        } else if (byte == '\r') {
            escaped += "\\r";
        } else if (byte == '\t') {
            escaped += "\\t";
        } else if (byte < 0x20) {
            escaped += "\\u00";
            escaped += digits[byte >> 4];
            escaped += digits[byte & 0x0f];
        } else {
            escaped += static_cast<char>(byte);
        }
    }
    return escaped;
}
