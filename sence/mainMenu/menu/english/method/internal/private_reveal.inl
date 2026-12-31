float Menu::private_reveal(float begin, float end) const {
    if (intro_time >= intro_span) {
        return 1.0f;
    }
    if (end <= begin) {
        return 1.0f;
    }
    if (intro_time <= begin) {
        return 0.0f;
    }
    float t = (intro_time - begin) / (end - begin);
    if (t >= 1.0f) {
        return 1.0f;
    }
    return private_ease(t);
}
