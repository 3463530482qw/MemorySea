void Role::private_paint_card() {
    int slot = role_index;
    private_fill(card_left, card_bottom, card_right, card_top, 0.3f, 12, 22, 32, 0.94f);
    private_fill(card_left, card_top - 2.0f, card_right, card_top, 0.45f, gold_red, gold_green, gold_blue, 0.88f);
    private_label(card_text_x, 728.0f, 46.0f, 0.0f, role_name[slot].c_str(), "left", ink_red, ink_green, ink_blue, 1.0f, 4.0f);
    private_label(card_text_x, 668.0f, 16.0f, 0.0f, "尚未写入", "left", dim_red, dim_green, dim_blue, 0.8f, 1.0f);
    private_fill(card_text_x, 640.0f, card_text_x + 88.0f, 641.5f, 1.15f, gold_red, gold_green, gold_blue, 0.88f);
    private_label(card_text_x, 608.0f, 16.0f, 0.0f, "介绍", "left", gold_red, gold_green, gold_blue, 0.9f, 1.0f);
    private_label(card_text_x, 560.0f, 22.0f, 36.0f, role_intro[slot].c_str(), "left", ink_red, ink_green, ink_blue, 0.88f, 1.0f);
    private_label(card_text_x, 456.0f, 16.0f, 0.0f, "特性", "left", gold_red, gold_green, gold_blue, 0.9f, 1.0f);
    private_paint_trait();
    private_label(card_text_x, 286.0f, 15.0f, 0.0f, "点一条作为本局构筑", "left", dim_red, dim_green, dim_blue, 0.7f, 1.0f);
    private_label(card_text_x, 248.0f, 16.0f, 0.0f, "难度", "left", gold_red, gold_green, gold_blue, 0.9f, 1.0f);
    private_paint_difficulty();
}
