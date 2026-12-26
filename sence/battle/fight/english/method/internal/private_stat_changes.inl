std::string Battle::private_stat_changes(const std::vector<Stance_change>& changes) {
    std::string text;
    for (const Stance_change& change : changes) {
        int field = private_find_stat(change.key.c_str());
        if (field < 0) {
            continue;
        }
        if (!text.empty()) {
            text += " · ";
        }
        text += stat_label[field];
        text += change.value >= 0 ? " +" : " ";
        text += std::to_string(change.value);
    }
    return text.empty() ? "无" : text;
}
