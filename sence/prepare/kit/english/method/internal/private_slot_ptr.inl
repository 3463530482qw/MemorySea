std::string* Prepare::private_slot_ptr(int actor, int index) {
    if (tab == 0 || actor < 0 || actor >= static_cast<int>(actor_row.size()) || index < 0) {
        return nullptr;
    }
    Actor_row& row = actor_row[actor];
    if (tab == 1 && index < stance_cap) {
        return &row.stance[index];
    }
    if (tab == 2 && index < technique_cap) {
        return &row.technique[index];
    }
    if (tab == 3 && index < skill_from_cap) {
        return &row.skill_from_technique[index];
    }
    if (tab == 3 && index < skill_from_cap + skill_cap) {
        return &row.skill[index - skill_from_cap];
    }
    if (tab == 4 && index < item_cap) {
        return &row.item[index];
    }
    if (tab == 5 && index < insight_cap) {
        return &row.insight[index];
    }
    if (tab == 6 && index == 0) {
        return &row.weapon;
    }
    if (tab == 6 && index == 1) {
        return &row.armor;
    }
    if (tab == 6 && index == 2) {
        return &row.trinket;
    }
    return nullptr;
}
