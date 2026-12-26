void Battle::private_tab_box(int index, float& left, float& bottom, float& right, float& top) const {
    left = 44.0f + index * 308.0f;
    right = left + 300.0f;
    bottom = 216.0f;
    top = 258.0f;
}
