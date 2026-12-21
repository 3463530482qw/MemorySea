void Role::private_paint_arrow(float center_x, float direction, bool hot) {
    float tip_y = (arrow_bottom + arrow_top) * 0.5f;
    float tip_x = center_x - direction * 12.0f;
    private_chevron(tip_x, tip_y, direction, 40.0f, hot);
}
