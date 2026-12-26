void Battle::private_save_collection() {
    std::string body;
    body.reserve(2048);
    body += "{\n    \"currency\": ";
    body += std::to_string(collection_currency);
    body += ",\n    \"item\": [";
    for (int i = 0; i < static_cast<int>(collection_item.size()); i++) {
        if (i > 0) {
            body += ", ";
        }
        body += "\"" + collection_item[static_cast<size_t>(i)] + "\"";
    }
    body += "],\n    \"book\": [";
    for (int i = 0; i < static_cast<int>(collection_book.size()); i++) {
        if (i > 0) {
            body += ", ";
        }
        const Collection_book& book = collection_book[static_cast<size_t>(i)];
        body += "\n        {\"kind\": \"" + book.kind + "\", \"key\": \"" + book.key + "\"}";
    }
    body += collection_book.empty() ? "]" : "\n    ]";
    body += ",\n    \"member\": [";
    for (int i = 0; i < static_cast<int>(collection_member.size()); i++) {
        if (i > 0) {
            body += ",";
        }
        const Collection_member& member = collection_member[static_cast<size_t>(i)];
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
    body += collection_member.empty() ? "]" : "\n    ]";
    body += "\n}\n";
    std::ofstream out("json/savadata/collection.json", std::ios::binary | std::ios::trunc);
    if (!out) {
        throw std::runtime_error("Battle::private_save_collection => cannot open collection");
    }
    out.write(body.data(), static_cast<std::streamsize>(body.size()));
    out.close();
    if (!out) {
        throw std::runtime_error("Battle::private_save_collection => cannot write collection");
    }
}
