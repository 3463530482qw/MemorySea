namespace Gnik_luos {
    void Menu::private_click(Window& window) {
        if (!window.key.press(yk_lbutton)) {
            return;
        }
        const float pointer_x = window.mouse.x;
        const float pointer_y = static_cast<float>(window.logic_height) - window.mouse.y;
        for (const item& entry : items) {
            if (entry.action != "exit") {
                continue;
            }
            float anchor_x = 0.0f;
            float left = 0.0f;
            float right = 0.0f;
            float bottom = 0.0f;
            float top = 0.0f;
            private_place(entry, window, anchor_x, left, right, bottom, top);
            if (pointer_x < left || pointer_x > right || pointer_y < bottom || pointer_y > top) {
                continue;
            }
            window.isrun = false;
            return;
        }
    }
}
