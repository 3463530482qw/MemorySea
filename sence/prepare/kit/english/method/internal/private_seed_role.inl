void Prepare::private_seed_role() {
    Actor_row row;
    int index = role_index;
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    row.key = "role_" + std::to_string(index);
    row.name = role_name[index];
    row.position = -1;
    actor_row.clear();
    actor_row.push_back(row);
    private_blank_carry(0);
    selected_actor = 0;
}
