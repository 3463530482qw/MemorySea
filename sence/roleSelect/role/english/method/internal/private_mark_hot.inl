void Role::private_mark_hot() {
    int pick = private_pick(pointer_x, pointer_y);
    hot_back = pick == 1;
    hot_forward = pick == 4;
    hot_arrow = 0;
    hot_dot = -1;
    hot_difficulty = -1;
    hot_trait = -1;
    if (pick == 2) {
        hot_arrow = -1;
    } else if (pick == 3) {
        hot_arrow = 1;
    } else if (pick >= 10 && pick < 20) {
        hot_dot = pick - 10;
    } else if (pick >= 20 && pick < 30) {
        hot_difficulty = pick - 20;
    } else if (pick >= 30 && pick < 40) {
        hot_trait = pick - 30;
    }
}
