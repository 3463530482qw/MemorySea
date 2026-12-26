void Prepare::private_refresh_owned() {
    if (actor_row.empty()) {
        return;
    }
    for (int i = 0; i < static_cast<int>(actor_row.size()); i++) {
        selected_actor = i;
        private_read_owned();
        Actor_row& kept = actor_row[static_cast<size_t>(i)];
        private_drop_unowned(kept.stance, stance_cap, stance_row);
        private_drop_unowned(kept.technique, technique_cap, technique_row);
        private_drop_unowned(kept.skill_from_technique, skill_from_cap, skill_row);
        private_drop_unowned(kept.skill, skill_cap, skill_row);
        private_drop_unowned(kept.item, item_cap, item_row);
        private_drop_unowned(kept.insight, insight_cap, insight_row);
        private_drop_unowned(&kept.weapon, 1, gear_row);
        private_drop_unowned(&kept.armor, 1, gear_row);
        private_drop_unowned(&kept.trinket, 1, gear_row);
    }
    selected_actor = 0;
    private_read_owned();
}
