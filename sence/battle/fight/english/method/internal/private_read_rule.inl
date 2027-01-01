void Battle::private_read_rule() {
    配置文件.添加("json/rule/battle.json", "战斗规则");
    simdjson::dom::element root = 配置文件.获取("战斗规则");
    auto read_rate = [&](const char* key) -> double {
        simdjson::dom::element value;
        if (root.at_key(key).get(value)) {
            throw std::runtime_error(std::string("Battle::private_read_rule => ") + key + " missing");
        }
        double number = 0.0;
        if (!value.get_double().get(number)) {
            return number;
        }
        int64_t integer = 0;
        if (!value.get_int64().get(integer)) {
            return static_cast<double>(integer);
        }
        throw std::runtime_error(std::string("Battle::private_read_rule => ") + key + " is not a number");
    };
    battle_rule = Battle_rule{};
    battle_rule.defense_scale = read_rate("defense_scale");
    battle_rule.technique_chance_per_point = read_rate("technique_chance_per_point");
    battle_rule.technique_damage_per_point = read_rate("technique_damage_per_point");
    battle_rule.enemy_max_hp_rate = read_rate("enemy_max_hp_rate");
    battle_rule.enemy_damage_rate = read_rate("enemy_damage_rate");
    battle_rule.hp_recover_rate = read_rate("hp_recover_rate");
    battle_rule.currency_amount = static_cast<int>(read_rate("currency_amount"));
    battle_rule.loot_repeat_rate = read_rate("loot_repeat_rate");
    battle_rule.loot_item_rate = read_rate("loot_item_rate");
    battle_rule.loot_skill_rate = read_rate("loot_skill_rate");
    battle_rule.loot_technique_rate = read_rate("loot_technique_rate");
    battle_rule.loot_stance_rate = read_rate("loot_stance_rate");
    battle_rule.loot_character_rate = read_rate("loot_character_rate");
    battle_rule.max_actions_per_turn = static_cast<int>(read_rate("max_actions_per_turn"));
    battle_rule.max_loot_rounds = static_cast<int>(read_rate("max_loot_rounds"));
    battle_rule.zone_scale = read_rate("zone_scale");
    battle_rule.imbalance_push_rate = read_rate("imbalance_push_rate");
    battle_rule.imbalance_break_rate = read_rate("imbalance_break_rate");
    if (battle_rule.defense_scale <= 0.0 || battle_rule.enemy_max_hp_rate <= 0.0 || battle_rule.enemy_damage_rate < 0.0
        || battle_rule.hp_recover_rate < 0.0 || battle_rule.currency_amount < 0) {
        throw std::runtime_error("Battle::private_read_rule => invalid recovery rule");
    }
    if (battle_rule.max_actions_per_turn <= 0 || battle_rule.max_loot_rounds <= 0) {
        throw std::runtime_error("Battle::private_read_rule => invalid limit");
    }
    if (battle_rule.zone_scale < 0.0 || battle_rule.imbalance_push_rate < 0.0 || battle_rule.imbalance_push_rate > 1.0
        || battle_rule.imbalance_break_rate <= 0.0) {
        throw std::runtime_error("Battle::private_read_rule => invalid zone rule");
    }
    double rates[] = {
        battle_rule.loot_repeat_rate, battle_rule.loot_item_rate, battle_rule.loot_skill_rate,
        battle_rule.loot_technique_rate, battle_rule.loot_stance_rate, battle_rule.loot_character_rate
    };
    for (double rate : rates) {
        if (rate < 0.0 || rate > 1.0) {
            throw std::runtime_error("Battle::private_read_rule => rate out of range");
        }
    }
}
