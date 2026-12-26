void Role::private_paint_stage() {
    float mid_x = (portrait_left + portrait_right) * 0.5f;
    int slot = role_index;
    private_fill(stage_left, stage_bottom, stage_right, stage_top, 0.3f, 12, 22, 32, 0.94f);
    private_fill(stage_left, stage_top - 2.0f, stage_right, stage_top, 0.45f, gold_red, gold_green, gold_blue, 0.88f);
    private_fill(portrait_left - 3.0f, portrait_bottom - 3.0f, portrait_right + 3.0f, portrait_top + 3.0f, 0.55f, gold_red, gold_green, gold_blue, 0.28f + 0.42f * pulse);
    窗口.drawer.picture()
        .from(portrait_left, portrait_bottom, 0.6f)
        .to(portrait_right, portrait_top, 0.6f)
        .corner_rgba(0, role_red[slot], role_green[slot], role_blue[slot], 1.0f)
        .corner_rgba(1, role_red[slot], role_green[slot], role_blue[slot], 1.0f)
        .corner_rgba(2, role_shade_red[slot], role_shade_green[slot], role_shade_blue[slot], 1.0f)
        .corner_rgba(3, role_shade_red[slot], role_shade_green[slot], role_shade_blue[slot], 1.0f);
    private_fill(portrait_left, portrait_bottom, portrait_right, portrait_bottom + 28.0f, 0.7f, 8, 10, 14, 0.32f);
    private_label(mid_x, portrait_bottom - 36.0f, 22.0f, 0.0f, role_name[slot].c_str(), "center", ink_red, ink_green, ink_blue, 0.92f, 2.0f);
    private_paint_arrow(arrow_left_x, 1.0f, hot_arrow < 0);
    private_paint_arrow(arrow_right_x, -1.0f, hot_arrow > 0);
    private_paint_dots(mid_x);
}
