int Prepare::private_slot_count() const {
    if (tab == 0) {
        return static_cast<int>(actor_row.size());
    }
    if (tab == 1) {
        return stance_cap;
    }
    if (tab == 2) {
        return technique_cap;
    }
    if (tab == 3) {
        return skill_from_cap + skill_cap;
    }
    if (tab == 4) {
        return item_cap;
    }
    if (tab == 5) {
        return insight_cap;
    }
    return gear_cap;
}
