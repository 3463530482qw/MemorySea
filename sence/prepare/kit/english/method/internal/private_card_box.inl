void Prepare::private_card_box(int index, float& left, float& bottom, float& right, float& top) const {
    left = card_x0 + static_cast<float>(index) * (card_w + card_gap);
    right = left + card_w;
    bottom = card_bottom;
    top = card_top;
}
