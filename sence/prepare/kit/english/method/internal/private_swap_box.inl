void Prepare::private_swap_box(int index, float& left, float& bottom, float& right, float& top) const {
    float card_left = 0.0f;
    float card_bottom_y = 0.0f;
    float card_right = 0.0f;
    float card_top_y = 0.0f;
    private_card_box(index, card_left, card_bottom_y, card_right, card_top_y);
    left = (card_left + card_right) * 0.5f - 46.0f;
    right = left + 92.0f;
    bottom = card_bottom_y + 10.0f;
    top = bottom + 26.0f;
}
