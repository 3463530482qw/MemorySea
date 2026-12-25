void Prepare::private_blank_carry(int actor) {
    for (int i = 0; i < stance_cap; i++) {
        actor_row[actor].stance[i].clear();
    }
    for (int i = 0; i < technique_cap; i++) {
        actor_row[actor].technique[i].clear();
    }
    for (int i = 0; i < skill_from_cap; i++) {
        actor_row[actor].skill_from_technique[i].clear();
    }
    for (int i = 0; i < skill_cap; i++) {
        actor_row[actor].skill[i].clear();
    }
    for (int i = 0; i < item_cap; i++) {
        actor_row[actor].item[i].clear();
    }
    for (int i = 0; i < insight_cap; i++) {
        actor_row[actor].insight[i].clear();
    }
    actor_row[actor].weapon.clear();
    actor_row[actor].armor.clear();
    actor_row[actor].trinket.clear();
}
