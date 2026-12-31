float Menu::private_beat(int beat) const {
    float begin = 0.0f;
    float end = 0.40f;
    if (beat == 1) {
        begin = 0.18f;
        end = 0.42f;
    } else if (beat >= 2 && beat <= 5) {
        begin = 0.42f + static_cast<float>(beat - 2) * 0.12f;
        end = begin + 0.20f;
    } else if (beat == 6) {
        begin = 0.98f;
        end = 1.28f;
    } else if (beat == 7) {
        begin = 0.98f;
        end = 1.38f;
    } else if (beat == 8) {
        begin = 1.38f;
        end = 1.80f;
    }
    return private_reveal(begin, end);
}
