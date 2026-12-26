void Battle::private_paint_result() {
    label_z = 2.0f;
    private_fill(0.0f, 0.0f, canvas_w, canvas_h, 0.1f, 6, 15, 25, 1.0f);
    private_fill(0.0f, 808.0f, canvas_w, canvas_h, 0.12f, 9, 24, 37, 1.0f);
    private_fill(360.0f, 150.0f, 1240.0f, 800.0f, 0.3f, 11, 29, 43, 0.98f);
    private_frame(360.0f, 150.0f, 1240.0f, 800.0f, 1.4f, 0.4f, 67, 102, 117, 0.7f);
    uint8_t title_red = result_win ? gold_red : enemy_red;
    uint8_t title_green = result_win ? gold_green : enemy_green;
    uint8_t title_blue = result_win ? gold_blue : enemy_blue;
    private_label_mid(canvas_w * 0.5f, 766.0f, 16.0f, "战斗结算", "center", dim_red, dim_green, dim_blue, 0.9f);
    private_label_mid(canvas_w * 0.5f, 730.0f, 46.0f, result_win ? "胜利" : "战败", "center", title_red, title_green, title_blue, 1.0f);
    private_fill(684.0f, 696.0f, 780.0f, 698.0f, 0.45f, title_red, title_green, title_blue, 0.5f);
    private_fill(820.0f, 696.0f, 916.0f, 698.0f, 0.45f, title_red, title_green, title_blue, 0.5f);
    private_fill(792.0f, 692.0f, 808.0f, 702.0f, 0.46f, title_red, title_green, title_blue, 0.8f);
    int capacity = 16;
    int shown = static_cast<int>(result_lines.size());
    if (shown > capacity) {
        shown = capacity - 1;
    }
    for (int i = 0; i < shown; i++) {
        bool gain = result_lines[static_cast<size_t>(i)].rfind("战利品", 0) == 0;
        private_label_mid(canvas_w * 0.5f, 660.0f - i * 30.0f, 22.0f, result_lines[static_cast<size_t>(i)], "center",
            gain ? title_red : ink_red, gain ? title_green : ink_green, gain ? title_blue : ink_blue, 0.97f);
    }
    if (static_cast<int>(result_lines.size()) > capacity) {
        std::string more = "另有 " + std::to_string(static_cast<int>(result_lines.size()) - shown) + " 项战利记录";
        private_label_mid(canvas_w * 0.5f, 660.0f - shown * 30.0f, 20.0f, more, "center", dim_red, dim_green, dim_blue, 0.9f);
    }
    bool hot = private_inside(pointer_x, pointer_y, 650.0f, 68.0f, 950.0f, 122.0f);
    private_fill(650.0f, 68.0f, 950.0f, 122.0f, 0.4f, hot ? 234 : gold_red, hot ? 202 : gold_green, hot ? 142 : gold_blue, 0.98f);
    std::string button = result_win && !collection_member.empty() ? "继续" : "结束游戏";
    private_label_mid(800.0f, 95.0f, 24.0f, button, "center", 12, 24, 34, 1.0f);
}
