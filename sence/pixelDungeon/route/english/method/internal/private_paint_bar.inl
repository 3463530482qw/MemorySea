void Route::private_paint_bar() {
    private_thumb();
    private_fill(bar_left, view_bottom, bar_right, view_top, 0.9f, 8, 16, 26, 0.72f);
    private_fill(bar_left + 2.0f, thumb_bottom, bar_right - 2.0f, thumb_top, 1.05f, gold_red, gold_green, gold_blue, bar_drag ? 0.95f : 0.72f);
}
