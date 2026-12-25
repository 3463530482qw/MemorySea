void Prepare::private_swap(int other) {
    int from_actor = private_actor_at(selected_position);
    int to_actor = private_actor_at(other);
    swap_arm = false;
    if (from_actor < 0 || to_actor < 0 || from_actor == to_actor) {
        return;
    }
    int from_pos = actor_row[from_actor].position;
    actor_row[from_actor].position = actor_row[to_actor].position;
    actor_row[to_actor].position = from_pos;
    selected_position = other;
    slot_pick = -1;
}
