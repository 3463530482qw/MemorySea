void Prepare::private_save_collection() {
    std::string body;
    body.reserve(2048);
    body += "{\n    \"currency\": ";
    body += std::to_string(currency);
    body += ",\n    \"item\": [";
    for (int i = 0; i < static_cast<int>(shared_item.size()); i++) {
        if (i > 0) {
            body += ", ";
        }
        body += "\"" + private_escape(shared_item[static_cast<size_t>(i)]) + "\"";
    }
    body += "],\n    \"book\": [";
    for (int i = 0; i < static_cast<int>(book_row.size()); i++) {
        if (i > 0) {
            body += ", ";
        }
        const Book_row& book = book_row[static_cast<size_t>(i)];
        body += "\n        {\"kind\": \"" + private_escape(book.kind) + "\", \"key\": \"" + private_escape(book.key) + "\"}";
    }
    body += book_row.empty() ? "]" : "\n    ]";
    body += ",\n    \"member\": [";
    for (int i = 0; i < static_cast<int>(learned_row.size()); i++) {
        if (i > 0) {
            body += ",";
        }
        const Learned_row& member = learned_row[static_cast<size_t>(i)];
        body += "\n        {\n            \"key\": \"" + private_escape(member.key) + "\",\n            \"hp_now\": ";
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
                body += "\"" + private_escape((*lists[k])[static_cast<size_t>(j)]) + "\"";
            }
            body += "]";
        }
        body += "\n        }";
    }
    body += learned_row.empty() ? "]" : "\n    ]";
    body += "\n}\n";
    private_write_text("json/savadata/collection.json", body);
}
