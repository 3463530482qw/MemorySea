void Battle::private_sum() {
    for (int side = 0; side < side_count; side++) {
        team_speed[side] = 0;
        for (int slot = 0; slot < slot_count; slot++) {
            if (unit_filled[side][slot]) {
                team_speed[side] += unit_speed[side][slot];
            }
        }
    }
    first_side = side_ally;
    if (team_speed[side_enemy] > team_speed[side_ally]) {
        first_side = side_enemy;
    }
}
