namespace Gnik_luos {
    void Menu::private_draw(Window& window) {
        if (!background.empty()) {
            window.drawer.picture()
                .from(0.0f, 0.0f, 0.0f)
                .to(static_cast<float>(window.logic_width), static_cast<float>(window.logic_height), 0.0f)
                .texture(background);
        }
        for (const item& entry : items) {
            float anchor_x = 0.0f;
            float left = 0.0f;
            float right = 0.0f;
            float bottom = 0.0f;
            float top = 0.0f;
            private_place(entry, window, anchor_x, left, right, bottom, top);
            if (entry.plate_width > 0.0f && entry.plate_height > 0.0f) {
                window.drawer.picture()
                    .from(left, bottom, 0.5f)
                    .to(right, top, 0.5f)
                    .rgba(entry.plate_red, entry.plate_green, entry.plate_blue, entry.plate_alpha);
            }
            if (entry.text.empty() || face == nullptr) {
                continue;
            }
            window.drawer.text()
                .font(*face)
                .text(entry.text)
                .from(anchor_x, entry.y, entry.z)
                .size(entry.font_size)
                .align(entry.align)
                .rgba(entry.red, entry.green, entry.blue, entry.alpha);
        }
    }
}
