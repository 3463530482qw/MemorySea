void Route::private_mark_hot() {
    int pick = private_pick(pointer_x, pointer_y);
    hot_save = pick == 1;
    hot_next = pick == 3;
    hot_leave = pick == 4;
    hot_boss = pick == 2;
    hot_row = -1;
    hot_col = -1;
    if (pick >= 100) {
        int index = pick - 100;
        hot_row = index / map_width;
        hot_col = index % map_width;
    }
}
