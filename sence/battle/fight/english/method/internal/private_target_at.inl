bool Battle::private_target_at(float x, float y, int& side, int& slot) const {
    for (int test_side = 0; test_side < side_count; test_side++) {
        for (int test_slot = 0; test_slot < slot_count; test_slot++) {
            float left = 0.0f;
            float bottom = 0.0f;
            float right = 0.0f;
            float top = 0.0f;
            private_unit_box(test_side, test_slot, left, bottom, right, top);
            if (private_inside(x, y, left, bottom, right, top)) {
                side = test_side;
                slot = test_slot;
                return true;
            }
        }
    }
    return false;
}
