bool Prepare::private_held(int actor, const std::string& key) const {
    if (tab == 0 || actor < 0 || actor >= static_cast<int>(actor_row.size()) || key.empty()) {
        return false;
    }
    const Actor_row& row = actor_row[static_cast<size_t>(actor)];
    if (tab == 1) {
        for (int i = 0; i < stance_cap; i++) {
            if (row.stance[i] == key) {
                return true;
            }
        }
        return false;
    }
    if (tab == 2) {
        for (int i = 0; i < technique_cap; i++) {
            if (row.technique[i] == key) {
                return true;
            }
        }
        return false;
    }
    if (tab == 3) {
        for (int i = 0; i < skill_from_cap; i++) {
            if (row.skill_from_technique[i] == key) {
                return true;
            }
        }
        for (int i = 0; i < skill_cap; i++) {
            if (row.skill[i] == key) {
                return true;
            }
        }
        return false;
    }
    if (tab == 4) {
        for (int i = 0; i < item_cap; i++) {
            if (row.item[i] == key) {
                return true;
            }
        }
        return false;
    }
    if (tab == 5) {
        for (int i = 0; i < insight_cap; i++) {
            if (row.insight[i] == key) {
                return true;
            }
        }
        return false;
    }
    return row.weapon == key || row.armor == key || row.trinket == key;
}
