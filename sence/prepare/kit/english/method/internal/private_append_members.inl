void Prepare::private_append_members() {
    for (const Learned_row& member : learned_row) {
        bool known = false;
        for (const Actor_row& existing : actor_row) {
            if (existing.key == member.key) {
                known = true;
                break;
            }
        }
        if (known) {
            continue;
        }
        std::string path = private_rule_path(member.key);
        if (path.empty()) {
            continue;
        }
        std::string doc = "整备成员" + member.key;
        配置文件.添加(path, doc);
        Actor_row row;
        row.key = member.key;
        row.name = private_text(配置文件.获取(doc), "name", "Prepare::private_append_members");
        row.position = -1;
        actor_row.push_back(row);
        int actor = static_cast<int>(actor_row.size()) - 1;
        private_blank_carry(actor);
        Actor_row& added = actor_row[static_cast<size_t>(actor)];
        for (int i = 0; i < static_cast<int>(member.stance.size()) && i < stance_cap; i++) {
            added.stance[i] = member.stance[static_cast<size_t>(i)];
        }
        for (int i = 0; i < static_cast<int>(member.technique.size()) && i < technique_cap; i++) {
            added.technique[i] = member.technique[static_cast<size_t>(i)];
        }
        int skill_at = 0;
        for (const std::string& key : member.skill) {
            if (skill_at >= skill_cap) {
                break;
            }
            added.skill[skill_at] = key;
            skill_at += 1;
        }
        int item_at = 0;
        for (const std::string& key : shared_item) {
            if (item_at >= item_cap) {
                break;
            }
            if (std::find(added.item, added.item + item_at, key) == added.item + item_at) {
                added.item[item_at] = key;
                item_at += 1;
            }
        }
    }
}
