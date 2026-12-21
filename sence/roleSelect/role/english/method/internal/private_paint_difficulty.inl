void Role::private_paint_difficulty() {
    float text_top = difficulty_top - 16.0f;
    float text_mid = text_top - 12.0f;
    bool chosen = false;
    bool hot = false;
    for (int i = 0; i < difficulty_count; i++) {
        chosen = i == difficulty_index;
        hot = i == hot_difficulty;
        if (chosen) {
            private_diamond(difficulty_x[i] - 46.0f, text_mid, 4.5f, 1.4f, pulse);
            private_fill(difficulty_x[i] - 28.0f, text_mid - 20.0f, difficulty_x[i] + 28.0f, text_mid - 18.5f, 1.25f, gold_red, gold_green, gold_blue, 0.9f);
        }
        private_label(
            difficulty_x[i],
            text_top,
            24.0f,
            0.0f,
            difficulty_name[i],
            "center",
            chosen ? gold_red : (hot ? ink_red : dim_red),
            chosen ? gold_green : (hot ? ink_green : dim_green),
            chosen ? gold_blue : (hot ? ink_blue : dim_blue),
            chosen ? 1.0f : (hot ? 0.92f : 0.66f),
            1.0f
        );
    }
}
