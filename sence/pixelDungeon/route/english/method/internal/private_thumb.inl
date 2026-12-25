void Route::private_thumb() {
    float track = view_top - view_bottom;
    float content = scroll_max + track;
    float thumb = track;
    if (content > 1.0f) {
        thumb = track * (track / content);
    }
    if (thumb < 36.0f) {
        thumb = 36.0f;
    }
    if (thumb > track) {
        thumb = track;
    }
    float span = track - thumb;
    float along = 0.0f;
    if (scroll_max > 1.0f) {
        along = span * (scroll_y / scroll_max);
    }
    thumb_bottom = view_bottom + along;
    thumb_top = thumb_bottom + thumb;
}
