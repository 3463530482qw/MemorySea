void Menu::private_activate() {
    if (index == 0) {
        场景.目标场景 = "角色选择";
        return;
    }
    if (index == 1) {
        if (private_record_ready()) {
            场景.目标场景 = "pixelDungeon";
            return;
        }
        record_open = true;
        return;
    }
    if (index == 2) {
        setting_open = true;
        return;
    }
    if (index == 3) {
        窗口.isrun = false;
    }
}
