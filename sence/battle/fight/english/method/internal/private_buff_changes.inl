std::string Battle::private_buff_changes(const std::vector<Skill_buff>& buffs) {
    std::string text;
    for (const Skill_buff& buff : buffs) {
        if (!text.empty()) {
            text += "；";
        }
        text += private_stat_changes(buff.attribute);
        text += " / " + std::to_string(buff.duration) + "回合";
    }
    return text.empty() ? "无" : text;
}
