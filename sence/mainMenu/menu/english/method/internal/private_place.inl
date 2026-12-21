namespace Gnik_luos {
    void Menu::private_place(const item& entry, const Window& window, float& anchor_x, float& left, float& right, float& bottom, float& top) {
        anchor_x = entry.align == "center"
            ? static_cast<float>(window.logic_width) * 0.5f
            : entry.x;
        const float ascent = face == nullptr ? entry.font_size : static_cast<float>(face->ascent(entry.font_size));
        const float mid_y = entry.y - ascent * 0.5f;
        const float half_width = entry.plate_width > 0.0f ? entry.plate_width * 0.5f : entry.font_size;
        const float half_height = entry.plate_height > 0.0f ? entry.plate_height * 0.5f : ascent * 0.5f;
        left = anchor_x - half_width;
        right = anchor_x + half_width;
        bottom = mid_y - half_height;
        top = mid_y + half_height;
    }
}
