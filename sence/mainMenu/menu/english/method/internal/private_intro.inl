void Menu::private_intro(float step) {
    if (intro_time >= intro_span) {
        return;
    }
    if (step < 0.0f) {
        step = 0.0f;
    }
    if (step > 0.05f) {
        step = 0.05f;
    }
    intro_time += step;
    if (intro_time > intro_span) {
        intro_time = intro_span;
    }
}
