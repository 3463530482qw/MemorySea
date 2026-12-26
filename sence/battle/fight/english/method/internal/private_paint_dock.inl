void Battle::private_paint_dock() {
    private_fill(28.0f, 18.0f, 1572.0f, 270.0f, 0.16f, 8, 22, 34, 0.98f);
    private_fill(28.0f, 268.0f, 1572.0f, 270.0f, 0.22f, gold_red, gold_green, gold_blue, 0.52f);
    private_frame(28.0f, 18.0f, 1572.0f, 270.0f, 1.2f, 0.18f, 48, 79, 95, 0.62f);
    private_paint_tabs();
    private_paint_commands();
}
