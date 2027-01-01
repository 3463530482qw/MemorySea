void Route::private_paint_side() {
    private_fill(side_left, side_bottom, side_right, side_top, 0.7f, 8, 16, 26, 0.72f);
    private_fill(side_left, side_top - 2.0f, side_right, side_top, 0.8f, gold_red, gold_green, gold_blue, 0.7f);
    const char* title = "路线";
    if (stage_index >= 1 && stage_index <= 5) {
        title = stage_name[stage_index];
    }
    private_label(title_x, 862.0f, 28.0f, 0.0f, title, "center", ink_red, ink_green, ink_blue, 0.94f, 1.0f);
    private_label(side_left + 28.0f, side_top - 36.0f, 20.0f, 0.0f, "图例", "left", gold_red, gold_green, gold_blue, 0.9f, 1.0f);
    for (int kind = 1; kind <= 6; kind++) {
        float cy = side_top - 78.0f - static_cast<float>(kind - 1) * 42.0f;
        private_block(side_left + 36.0f, cy - 8.0f, 10.0f, 1.1f, kind_red[kind], kind_green[kind], kind_blue[kind], 1.0f);
        private_label(side_left + 58.0f, cy, 18.0f, 0.0f, kind_name[kind], "left", ink_red, ink_green, ink_blue, 0.88f, 1.0f);
    }
    float boss_y = side_top - 78.0f - 6.0f * 42.0f;
    private_block(side_left + 36.0f, boss_y - 8.0f, 10.0f, 1.1f, kind_red[kind_boss], kind_green[kind_boss], kind_blue[kind_boss], 1.0f);
    private_label(side_left + 58.0f, boss_y, 18.0f, 0.0f, "首领", "left", ink_red, ink_green, ink_blue, 0.88f, 1.0f);
    const char* state = start_name;
    if (run_cleared) {
        state = "五关已尽";
    } else if (here_boss) {
        state = floor_name[15];
    } else if (here_row >= 0 && here_row < map_height) {
        state = floor_name[here_row];
    }
    const char* hint = "滚轮、方向键或右键拖动上下看    点击色块前进    左上角保存";
    if (private_can_advance()) {
        hint = "滚轮、方向键或右键拖动上下看    右上角进入下一关    左上角保存";
    }
    if (camp_ready) {
        camp_purse = "金币 " + std::to_string(camp_gold);
        private_label(side_left + 28.0f, side_bottom + 28.0f, 16.0f, 0.0f, camp_purse.c_str(), "left", ink_red, ink_green, ink_blue, 0.8f, 1.0f);
    }
    private_label(side_left + 28.0f, side_bottom + 92.0f, 18.0f, 0.0f, "当前", "left", dim_red, dim_green, dim_blue, 0.72f, 1.0f);
    private_label(side_left + 28.0f, side_bottom + 60.0f, 22.0f, 0.0f, state, "left", gold_red, gold_green, gold_blue, 0.95f, 1.0f);
    private_label(title_x, 52.0f, 16.0f, 0.0f, hint, "center", ink_red, ink_green, ink_blue, 0.78f, 1.0f);
}
