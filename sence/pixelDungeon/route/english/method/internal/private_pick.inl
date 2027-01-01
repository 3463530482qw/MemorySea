int Route::private_pick(float x, float y) const {
    if (ending_open) {
        if (private_inside(x, y, leave_left, leave_bottom, leave_right, leave_top)) {
            return 4;
        }
        return 0;
    }
    if (private_inside(x, y, back_left, back_bottom, back_right, back_top)) {
        return 1;
    }
    if (private_can_advance() && private_inside(x, y, next_left, next_bottom, next_right, next_top)) {
        return 3;
    }
    if (!private_inside(x, y, view_left, view_bottom, bar_left, view_top)) {
        return 0;
    }
    int best = 0;
    float best_d = 1.0e9f;
    bool best_can = false;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            if (!node_used[row][col]) {
                continue;
            }
            float half = node_half + hit_pad;
            float cx = node_px[row][col];
            float cy = private_screen_y(node_py[row][col]);
            float left = cx - half;
            float right = cx + half;
            float bottom = cy - half;
            float top = cy + half;
            if (!private_inside(x, y, left, bottom, right, top)) {
                continue;
            }
            float dx = x - cx;
            float dy = y - cy;
            float distance = dx * dx + dy * dy;
            bool can = private_can(row, col);
            if ((can && !best_can) || (can == best_can && distance < best_d)) {
                best = 100 + row * map_width + col;
                best_d = distance;
                best_can = can;
            }
        }
    }
    float boss_y = private_screen_y(boss_py);
    float boss_left = boss_px - boss_half - hit_pad;
    float boss_right = boss_px + boss_half + hit_pad;
    float boss_bottom = boss_y - boss_half - hit_pad;
    float boss_top = boss_y + boss_half + hit_pad;
    if (private_inside(x, y, boss_left, boss_bottom, boss_right, boss_top)) {
        float dx = x - boss_px;
        float dy = y - boss_y;
        float distance = dx * dx + dy * dy;
        bool can = private_can(map_height, 0);
        if ((can && !best_can) || (can == best_can && distance < best_d)) {
            best = 2;
        }
    }
    return best;
}
