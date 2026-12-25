void Battle::private_paint_head() {
    std::string moment = moment_title[moment_open];
    if (moment_kind != moment_open) {
        moment = std::string(side_title[moment_side]) + "  ·  " + moment_title[moment_kind];
    }
    std::string speed_line = std::string(side_title[side_ally]) + " " + std::to_string(team_speed[side_ally])
        + "    " + side_title[side_enemy] + " " + std::to_string(team_speed[side_enemy])
        + "    " + side_title[first_side] + "先手";
    private_label(canvas_w * 0.5f, 862.0f, 28.0f, "战斗", "center", ink_red, ink_green, ink_blue, 0.96f);
    private_label(canvas_w * 0.5f, 824.0f, 20.0f, moment, "center", gold_red, gold_green, gold_blue, 0.95f);
    private_label(canvas_w * 0.5f, 794.0f, 15.0f, speed_line, "center", dim_red, dim_green, dim_blue, 0.86f);
    private_label(ally_label_x, 744.0f, 18.0f, side_title[side_ally], "center", ally_red, ally_green, ally_blue, 0.92f);
    private_label(enemy_label_x, 744.0f, 18.0f, side_title[side_enemy], "center", enemy_red, enemy_green, enemy_blue, 0.92f);
}
