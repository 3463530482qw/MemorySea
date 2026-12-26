void Role::private_paint_trait() {
    float row_mid = 0.0f;
    bool chosen = false;
    bool hot = false;
    int slot = role_index;
    for (int i = 0; i < trait_count; i++) {
        chosen = i == trait_index[slot];
        hot = i == hot_trait;
        row_mid = trait_top[i] - trait_height * 0.5f;
        if (chosen) {
            private_diamond(card_text_x - 18.0f, row_mid, 4.5f, 1.4f, pulse);
            private_fill(card_text_x, trait_top[i] - 46.0f, card_text_x + 96.0f, trait_top[i] - 44.5f, 1.25f, gold_red, gold_green, gold_blue, 0.9f);
        }
        private_label(
            card_text_x,
            trait_top[i] - 14.0f,
            24.0f,
            0.0f,
            trait_name[slot][i].c_str(),
            "left",
            chosen ? gold_red : (hot ? ink_red : dim_red),
            chosen ? gold_green : (hot ? ink_green : dim_green),
            chosen ? gold_blue : (hot ? ink_blue : dim_blue),
            chosen ? 1.0f : (hot ? 0.92f : 0.66f),
            1.0f
        );
    }
}
