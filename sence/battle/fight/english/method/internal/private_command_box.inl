void Battle::private_command_box(int visible, float& left, float& bottom, float& right, float& top) const {
    left = 44.0f;
    right = 1556.0f;
    top = 204.0f - visible * 40.0f;
    bottom = top - 38.0f;
}
