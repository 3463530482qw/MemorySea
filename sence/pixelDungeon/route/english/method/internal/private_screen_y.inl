float Route::private_screen_y(float virtual_y) const {
    return view_bottom + virtual_y - scroll_y;
}
