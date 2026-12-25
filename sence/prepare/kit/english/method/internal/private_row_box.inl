void Prepare::private_row_box(int index, float& left, float& bottom, float& right, float& top) const {
    int count = static_cast<int>(actor_row.size()) + position_count;
    if (count < 1) {
        count = 1;
    }
    float width = (1572.0f - card_x0 - card_gap * static_cast<float>(count - 1)) / static_cast<float>(count);
    left = card_x0 + static_cast<float>(index) * (width + card_gap);
    right = left + width;
    bottom = card_bottom;
    top = card_top;
}
