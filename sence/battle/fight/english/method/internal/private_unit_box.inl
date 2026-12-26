void Battle::private_unit_box(int side, int slot, float& left, float& bottom, float& right, float& top) const {
    int column = side == side_ally ? slot : 7 - slot;
    left = 40.0f + column * 191.0f;
    right = left + 183.0f;
    top = 674.0f;
    bottom = top - 258.0f;
}
