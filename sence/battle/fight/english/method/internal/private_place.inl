void Battle::private_place() {
    float group_span = slot_count * card_w + (slot_count - 1) * card_gap;
    float enemy_origin = group_left + group_span + center_gap;
    ally_label_x = group_left + group_span * 0.5f;
    enemy_label_x = enemy_origin + group_span * 0.5f;
    divider_x = group_left + group_span + center_gap * 0.5f;
    for (int slot = 0; slot < slot_count; slot++) {
        card_left[side_ally][slot] = group_left + slot * (card_w + card_gap);
        int visual = slot_count - 1 - slot;
        card_left[side_enemy][slot] = enemy_origin + visual * (card_w + card_gap);
    }
}
