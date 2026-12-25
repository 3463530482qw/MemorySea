void Role::private_apply(int pick) {
    if (pick == 1) {
        场景.目标场景 = "主菜单";
        return;
    }
    if (pick == 4) {
        private_write_progress();
        场景.目标场景 = "路线生成";
        return;
    }
    if (pick == 2) {
        role_index = (role_index + role_count - 1) % role_count;
        return;
    }
    if (pick == 3) {
        role_index = (role_index + 1) % role_count;
        return;
    }
    if (pick >= 10 && pick < 10 + role_count) {
        role_index = pick - 10;
        return;
    }
    if (pick >= 20 && pick < 20 + difficulty_count) {
        difficulty_index = pick - 20;
        return;
    }
    if (pick >= 30 && pick < 30 + trait_count) {
        trait_index[role_index] = pick - 30;
    }
}
