struct Name_row {
    std::string key;
    std::string name;
    bool unread{false};
};

struct Learned_row {
    std::string key;
    int hp_now{0};
    int mp_now{0};
    int decision_now{0};
    std::vector<std::string> stance;
    std::vector<std::string> technique;
    std::vector<std::string> skill;
};

struct Book_row {
    std::string kind;
    std::string key;
};

struct Actor_row {
    std::string key;
    std::string name;
    int position{0};
    std::string stance[4];
    std::string technique[8];
    std::string skill_from_technique[4];
    std::string skill[8];
    std::string item[12];
    std::string insight[6];
    std::string weapon;
    std::string armor;
    std::string trinket;
};
