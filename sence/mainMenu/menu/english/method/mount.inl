namespace Gnik_luos {
    Menu& Menu::mount(Thread& thread, Window& window) {
        thread.clear();
        thread.update_pack([this, &window]() { private_click(window); });
        thread.draw_pack([this, &window]() { private_draw(window); });
        return *this;
    }
}
