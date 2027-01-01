void Menu::private_flip_setting() {
    bool next = !setting_full;
    if (窗口.id == nullptr || !SDL_SetWindowFullscreen(窗口.id, next)) {
        return;
    }
    setting_full = next;
    private_write_setting();
}
