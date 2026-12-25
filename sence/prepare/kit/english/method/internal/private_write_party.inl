void Prepare::private_write_party() {
    std::string body;
    body.reserve(4096);
    body += "{\n    \"actor\": [\n";
    for (int actor = 0; actor < static_cast<int>(actor_row.size()); actor++) {
        if (actor > 0) {
            body += ",\n";
        }
        const Actor_row& row = actor_row[static_cast<size_t>(actor)];
        body += "        {\"key\": \"";
        body += private_escape(row.key);
        body += "\", \"name\": \"";
        body += private_escape(row.name);
        body += "\", \"position\": ";
        body += std::to_string(row.position);
        body += ", \"stance\": ";
        private_join(body, row.stance, stance_cap);
        body += ", \"technique\": ";
        private_join(body, row.technique, technique_cap);
        body += ", \"skill_from_technique\": ";
        private_join(body, row.skill_from_technique, skill_from_cap);
        body += ", \"skill\": ";
        private_join(body, row.skill, skill_cap);
        body += ", \"item\": ";
        private_join(body, row.item, item_cap);
        body += ", \"insight\": ";
        private_join(body, row.insight, insight_cap);
        body += ", \"weapon\": \"";
        body += private_escape(row.weapon);
        body += "\", \"armor\": \"";
        body += private_escape(row.armor);
        body += "\", \"trinket\": \"";
        body += private_escape(row.trinket);
        body += "\"}";
    }
    body += "\n    ]\n}\n";
    private_write_text("json/savadata/party.json", body);
}
