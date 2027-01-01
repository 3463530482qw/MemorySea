void Route::private_write_camp() {
    std::string body;
    body.reserve(2048);
    body += "{\n    \"currency\": ";
    body += std::to_string(camp_gold);
    body += ",\n    \"item\": [";
    for (int i = 0; i < static_cast<int>(camp_item.size()); i++) {
        if (i > 0) {
            body += ", ";
        }
        body += "\"" + camp_item[static_cast<size_t>(i)] + "\"";
    }
    body += "],\n    \"book\": [";
    for (int i = 0; i < static_cast<int>(camp_book_kind.size()) && i < static_cast<int>(camp_book_key.size()); i++) {
        if (i > 0) {
            body += ", ";
        }
        body += "\n        {\"kind\": \"" + camp_book_kind[static_cast<size_t>(i)] + "\", \"key\": \"" + camp_book_key[static_cast<size_t>(i)] + "\"}";
    }
    body += camp_book_kind.empty() ? "]" : "\n    ]";
    body += ",\n    \"member\": [";
    for (int i = 0; i < static_cast<int>(camp_member.size()); i++) {
        if (i > 0) {
            body += ",";
        }
        const Camp_member& member = camp_member[static_cast<size_t>(i)];
        body += "\n        {\n            \"key\": \"" + member.key + "\",\n            \"hp_now\": ";
        body += std::to_string(member.hp_now) + ",\n            \"mp_now\": ";
        body += std::to_string(member.mp_now) + ",\n            \"decision_now\": ";
        body += std::to_string(member.decision_now);
        const char* keys[3]{"stance", "technique", "skill"};
        const std::vector<std::string>* lists[3]{&member.stance, &member.technique, &member.skill};
        for (int k = 0; k < 3; k++) {
            body += ",\n            \"";
            body += keys[k];
            body += "\": [";
            for (int j = 0; j < static_cast<int>(lists[k]->size()); j++) {
                if (j > 0) {
                    body += ", ";
                }
                body += "\"" + (*lists[k])[static_cast<size_t>(j)] + "\"";
            }
            body += "]";
        }
        body += "\n        }";
    }
    body += camp_member.empty() ? "]" : "\n    ]";
    body += "\n}\n";
    private_write_text("json/savadata/collection.json", body);
    camp_ready = true;
}
