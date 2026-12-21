int Route::private_pick(float x, float y) const {
    if (private_inside(x, y, back_left, back_bottom, back_right, back_top)) {
        return 1;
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
            float left = node_px[row][col] - half;
            float right = node_px[row][col] + half;
            float bottom = node_py[row][col] - half;
            float top = node_py[row][col] + half;
            if (!private_inside(x, y, left, bottom, right, top)) {
                continue;
            }
            float dx = x - node_px[row][col];
            float dy = y - node_py[row][col];
            float distance = dx * dx + dy * dy;
            bool can = private_can(row, col);
            if ((can && !best_can) || (can == best_can && distance < best_d)) {
                best = 100 + row * map_width + col;
                best_d = distance;
                best_can = can;
            }
        }
    }
    float boss_left = boss_px - boss_half - hit_pad;
    float boss_right = boss_px + boss_half + hit_pad;
    float boss_bottom = boss_py - boss_half - hit_pad;
    float boss_top = boss_py + boss_half + hit_pad;
    if (private_inside(x, y, boss_left, boss_bottom, boss_right, boss_top)) {
        float dx = x - boss_px;
        float dy = y - boss_py;
        float distance = dx * dx + dy * dy;
        bool can = private_can(map_height, 0);
        if ((can && !best_can) || (can == best_can && distance < best_d)) {
            best = 2;
        }
    }
    return best;
}
