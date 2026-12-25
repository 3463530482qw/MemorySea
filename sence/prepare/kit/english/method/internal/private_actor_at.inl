int Prepare::private_actor_at(int position) const {
    for (int i = 0; i < static_cast<int>(actor_row.size()); i++) {
        if (actor_row[static_cast<size_t>(i)].position == position) {
            return i;
        }
    }
    return -1;
}
