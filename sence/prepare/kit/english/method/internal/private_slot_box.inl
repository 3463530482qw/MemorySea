void Prepare::private_slot_box(int index, float& left, float& bottom, float& right, float& top) const {
    int count = private_slot_count();
    int cols = 4;
    if (count == 6 || count == 3) {
        cols = 3;
    }
    int row = index / cols;
    int col = index % cols;
    float gap = 12.0f;
    float width = (slot_right - slot_left - gap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
    float height = 70.0f;
    if (count <= 4) {
        height = 96.0f;
    }
    left = slot_left + static_cast<float>(col) * (width + gap);
    top = slot_top - 48.0f - static_cast<float>(row) * (height + gap);
    right = left + width;
    bottom = top - height;
}
