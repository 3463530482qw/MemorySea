int Role::private_pick(float x, float y) const {
    float center = (portrait_left + portrait_right) * 0.5f;
    float dot_x = 0.0f;
    if (private_inside(x, y, back_left, back_bottom, back_right, back_top)) {
        return 1;
    }
    if (private_inside(x, y, forward_left, forward_bottom, forward_right, forward_top)) {
        return 4;
    }
    if (private_inside(x, y, arrow_left_x - arrow_half_x, arrow_bottom, arrow_left_x + arrow_half_x, arrow_top)) {
        return 2;
    }
    if (private_inside(x, y, arrow_right_x - arrow_half_x, arrow_bottom, arrow_right_x + arrow_half_x, arrow_top)) {
        return 3;
    }
    for (int i = 0; i < role_count; i++) {
        dot_x = center + (static_cast<float>(i) - 1.0f) * dot_gap;
        if (private_inside(x, y, dot_x - dot_half, dot_y - dot_half, dot_x + dot_half, dot_y + dot_half)) {
            return 10 + i;
        }
    }
    for (int i = 0; i < difficulty_count; i++) {
        if (private_inside(x, y, difficulty_x[i] - difficulty_half, difficulty_bottom, difficulty_x[i] + difficulty_half, difficulty_top)) {
            return 20 + i;
        }
    }
    for (int i = 0; i < trait_count; i++) {
        if (private_inside(x, y, trait_left, trait_top[i] - trait_height, trait_right, trait_top[i])) {
            return 30 + i;
        }
    }
    return 0;
}
