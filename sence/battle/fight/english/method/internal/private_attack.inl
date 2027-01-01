void Battle::private_attack(int side, int slot, const std::string& key, bool item, int chosen_side, int chosen_slot) {
    const Item_row* used_item = nullptr;
    int damage_rate = 0;
    int hit_rate = 0;
    int element_rate = 0;
    std::string name;
    std::string target_key = "opposite";
    const std::vector<Skill_buff>* buffs = nullptr;
    if (item) {
        int index = private_find_item(key.c_str());
        if (index < 0) {
            return;
        }
        used_item = &item_row[static_cast<size_t>(index)];
        damage_rate = used_item->damage_rate;
        hit_rate = used_item->hit_rate;
        element_rate = used_item->element_rate;
        name = used_item->name;
        target_key = used_item->target;
        buffs = &used_item->buff;
    } else {
        int index = private_find_skill(key.c_str());
        if (index < 0) {
            return;
        }
        const Skill_row& skill = skill_row[static_cast<size_t>(index)];
        damage_rate = skill.damage_rate;
        hit_rate = skill.hit_rate;
        element_rate = skill.element_rate;
        name = skill.name;
        target_key = skill.target;
        buffs = &skill.buff;
    }
    int target_side = target_key == "self" ? side : side_count - 1 - side;
    int target_slot = private_target(side, slot, target_key);
    if (target_key != "self" && chosen_side >= 0 && chosen_side < side_count && chosen_slot >= 0 && chosen_slot < slot_count
        && unit_filled[chosen_side][chosen_slot] && unit_stat[chosen_side][chosen_slot].hp_now > 0) {
        target_side = chosen_side;
        target_slot = chosen_slot;
    }
    if (target_slot < 0) {
        notice = name + " 没有目标";
        return;
    }
    Unit_stat& actor = unit_stat[side][slot];
    Unit_stat& target = unit_stat[target_side][target_slot];
    double chance = static_cast<double>(hit_rate) + (actor.technique - target.technique) * battle_rule.technique_chance_per_point;
    bool hit = target_side == side || damage_rate <= 0 || chance >= 100.0;
    if (!hit && chance > 0.0) {
        double roll = 0.0;
        private_random_unit(roll);
        hit = roll * 100.0 < chance;
    }
    if (!hit) {
        notice = name + " 未命中 " + unit_name[target_side][target_slot];
        return;
    }
    int damage = 0;
    int element_gain = 0;
    bool critical = false;
    bool broke = false;
    bool zone_hit = false;
    if (damage_rate > 0) {
        double defense = static_cast<double>(std::max(0, target.defense));
        double value = static_cast<double>(std::max(0, actor.attack)) * damage_rate;
        if (side == side_enemy) {
            value *= battle_rule.enemy_damage_rate;
        }
        value *= battle_rule.defense_scale / (battle_rule.defense_scale + defense);
        double technique_mul = 1.0 + (actor.technique - target.technique) * battle_rule.technique_damage_per_point;
        value *= std::clamp(technique_mul, 0.1, 10.0);
        double zone = private_zone_bonus(actor.damage_increase) * private_zone_bonus(actor.dealt_damage_increase);
        zone *= private_zone_resist(target.damage_resistance);
        if (element_rate > 0) {
            zone *= private_zone_bonus(actor.element_damage_increase);
            zone *= private_zone_resist(target.element_damage_resistance);
        }
        value *= zone;
        zone_hit = actor.damage_increase != 0 || actor.dealt_damage_increase != 0 || target.damage_resistance != 0
            || (element_rate > 0 && (actor.element_damage_increase != 0 || target.element_damage_resistance != 0 || actor.element_buildup_increase != 0 || target.element_resistance != 0));
        int active = private_find_technique(technique_now[side][slot].c_str());
        if (active >= 0) {
            value *= technique_row[static_cast<size_t>(active)].final_damage_rate;
        }
        double roll = 0.0;
        private_random_unit(roll);
        critical = roll * 100.0 < actor.crit_rate;
        private_random_unit(roll);
        if (roll * 100.0 < actor.luck) {
            critical = !critical;
        }
        if (critical) {
            value *= static_cast<double>(actor.crit_damage) / 100.0;
        }
        if (element_rate > 0 && target.element_max > 0) {
            int gain = std::max(0, static_cast<int>(std::llround(static_cast<double>(element_rate) * std::max(0, actor.element_control))));
            gain = std::max(0, static_cast<int>(std::llround(static_cast<double>(gain) * private_zone_bonus(actor.element_buildup_increase) * private_zone_resist(target.element_resistance))));
            element_gain = gain;
            target.element_now += element_gain;
            if (target.element_now >= target.element_max) {
                target.element_now %= target.element_max;
            }
        }
        if (element_rate > 0 && target.imbalance_max > 0) {
            int push = std::max(1, static_cast<int>(std::llround(static_cast<double>(target.imbalance_max) * battle_rule.imbalance_push_rate)));
            target.imbalance_now += push;
            if (target.imbalance_now >= target.imbalance_max) {
                broke = true;
                target.imbalance_now = 0;
                target.element_now = 0;
                value *= battle_rule.imbalance_break_rate;
            }
        }
        damage = std::max(1, static_cast<int>(std::llround(value)));
        target.hp_now = std::max(0, target.hp_now - damage);
    }
    notice = name + " → " + unit_name[target_side][target_slot] + " -" + std::to_string(damage);
    if (critical) {
        notice += " 暴击";
    }
    if (zone_hit) {
        notice += " · 乘区";
    }
    if (element_gain > 0) {
        notice += " · 元素积蓄 +" + std::to_string(element_gain);
    }
    if (broke) {
        notice += " · 失衡击破";
    } else if (element_rate > 0 && target.imbalance_max > 0 && damage_rate > 0) {
        notice += " · 失衡 " + std::to_string(target.imbalance_now) + "/" + std::to_string(target.imbalance_max);
    }
    if (target.hp_now > 0) {
        private_add_buff(target_side, target_slot, *buffs);
    }
}
