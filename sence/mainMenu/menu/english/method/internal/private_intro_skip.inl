bool Menu::private_intro_skip(bool click, bool up, bool down, bool confirm, bool back) {
    if (click || up || down || confirm || back) {
        return true;
    }
    for (int key = 1; key < 255; key++) {
        if (窗口.key.press(key)) {
            return true;
        }
    }
    return false;
}
