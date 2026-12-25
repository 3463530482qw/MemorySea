void Prepare::private_place(int position) {
    if (selected_actor < 0 || selected_actor >= static_cast<int>(actor_row.size())) {
        return;
    }
    if (position < 0 || position >= position_count) {
        return;
    }
    int old = actor_row[static_cast<size_t>(selected_actor)].position;
    int other = private_actor_at(position);
    if (other == selected_actor) {
        return;
    }
    if (other >= 0) {
        actor_row[static_cast<size_t>(other)].position = old;
    }
    actor_row[static_cast<size_t>(selected_actor)].position = position;
}
