void Route::private_heal_camp() {
    for (Camp_member& member : camp_member) {
        int hp = private_stat_cap(member.key, "hp");
        int mp = private_stat_cap(member.key, "mp");
        int decision = private_stat_cap(member.key, "decision");
        if (hp >= 0) {
            member.hp_now = hp;
        }
        if (mp >= 0) {
            member.mp_now = mp;
        }
        if (decision >= 0) {
            member.decision_now = decision;
        }
    }
}
