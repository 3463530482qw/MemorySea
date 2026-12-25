void Prepare::private_fix_position() {
    bool used[4]{false, false, false, false};
    for (int i = 0; i < static_cast<int>(actor_row.size()); i++) {
        int pos = actor_row[static_cast<size_t>(i)].position;
        if (pos < 0 || pos >= position_count || used[pos]) {
            actor_row[static_cast<size_t>(i)].position = -1;
            continue;
        }
        used[pos] = true;
    }
}
