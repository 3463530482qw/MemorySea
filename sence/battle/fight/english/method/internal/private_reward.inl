void Battle::private_reward() {
    std::vector<std::string> fallen;
    for (int slot = 0; slot < slot_count; slot++) {
        if (!unit_filled[side_ally][slot]) {
            continue;
        }
        int index = private_find_member(unit_key[side_ally][slot]);
        if (unit_stat[side_ally][slot].hp_now <= 0) {
            fallen.push_back(unit_key[side_ally][slot]);
            result_lines.push_back("失去角色 · " + unit_name[side_ally][slot]);
            continue;
        }
        if (index < 0) {
            continue;
        }
        Collection_member& member = collection_member[static_cast<size_t>(index)];
        int hp_max = std::max(0, unit_base[side_ally][slot].hp_max);
        int recover = 0;
        if (battle_rule.hp_recover_rate > 0.0) {
            recover = std::max(1, static_cast<int>(std::llround(hp_max * battle_rule.hp_recover_rate)));
        }
        int hp_before = std::clamp(unit_stat[side_ally][slot].hp_now, 0, hp_max);
        int hp_after = std::min(hp_max, hp_before + recover);
        member.hp_now = hp_after;
        member.mp_now = std::max(0, unit_base[side_ally][slot].mp_max);
        member.decision_now = std::max(0, unit_base[side_ally][slot].decision);
        result_lines.push_back(unit_name[side_ally][slot] + " 生命 +" + std::to_string(hp_after - hp_before)
            + " · 蓝量与决策点已恢复");
    }
    for (const std::string& key : fallen) {
        int index = private_find_member(key);
        if (index >= 0) {
            collection_member.erase(collection_member.begin() + index);
        }
    }
    collection_currency += battle_rule.currency_amount;
    result_lines.push_back("金币 +" + std::to_string(battle_rule.currency_amount));
    private_reward_loot();
    if (collection_member.empty()) {
        std::error_code error;
        std::filesystem::remove("json/savadata/progress.json", error);
        error.clear();
        std::filesystem::remove("json/savadata/party.json", error);
        error.clear();
        std::filesystem::remove("json/savadata/battle_enter.json", error);
        battle_linked = false;
    }
    private_save_collection();
}
