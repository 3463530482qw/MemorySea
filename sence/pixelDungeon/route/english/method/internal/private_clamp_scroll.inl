void Route::private_clamp_scroll() {
    if (scroll_y < 0.0f) {
        scroll_y = 0.0f;
    }
    if (scroll_y > scroll_max) {
        scroll_y = scroll_max;
    }
}
