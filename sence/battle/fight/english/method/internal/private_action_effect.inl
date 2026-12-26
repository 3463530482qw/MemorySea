std::string Battle::private_action_effect(const Battle_action& action) {
    if (action.kind == act_skill && action.index >= 0 && action.index < static_cast<int>(skill_row.size())) {
        const Skill_row& row = skill_row[static_cast<size_t>(action.index)];
        std::string text = "伤害 ×" + std::to_string(row.damage_rate) + " · 命中 " + std::to_string(row.hit_rate) + "% · 射程 " + std::to_string(row.range);
        text += row.target == "self" ? " · 目标：自身" : " · 目标：手动选定的存活角色";
        if (!row.buff.empty()) {
            text += " · 附加：" + private_buff_changes(row.buff);
        }
        return text;
    }
    if (action.kind == act_technique && action.index >= 0 && action.index < static_cast<int>(technique_row.size())) {
        const Technique_row& row = technique_row[static_cast<size_t>(action.index)];
        return "耗蓝系数 " + std::to_string(static_cast<int>(std::llround(row.mp_cost_rate * 100.0))) + "% · 最终伤害 "
            + std::to_string(static_cast<int>(std::llround(row.final_damage_rate * 100.0))) + "% · 常驻属性："
            + private_stat_changes(row.attribute) + " · 触发效果：" + private_buff_changes(row.buff);
    }
    if (action.kind == act_item && action.index >= 0 && action.index < static_cast<int>(item_row.size())) {
        const Item_row& row = item_row[static_cast<size_t>(action.index)];
        std::string text = "伤害 ×" + std::to_string(row.damage_rate) + " · 命中 " + std::to_string(row.hit_rate) + "%";
        text += row.target == "self" ? " · 目标：自身" : " · 目标：手动选定的存活角色";
        return text + " · 自身强化：" + private_stat_changes(row.attribute) + " · 附加：" + private_buff_changes(row.buff);
    }
    if (action.kind == act_stance && action.index >= 0 && action.index < static_cast<int>(stance_row.size())) {
        const Stance_row& row = stance_row[static_cast<size_t>(action.index)];
        int skill = private_find_skill(row.switch_skill.c_str());
        return "常驻属性：" + private_stat_changes(row.attribute) + " · 入场效果：" + private_buff_changes(row.buff)
            + " · 衔接技能：" + (skill >= 0 ? skill_row[static_cast<size_t>(skill)].name : std::string("无"));
    }
    return std::string();
}
