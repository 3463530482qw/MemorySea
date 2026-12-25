struct Skill_row {
    std::string key;
    std::string name;
    int penalty{0};
    int penalty_cap{100};
};

struct Stance_change {
    std::string key;
    int value{0};
};

struct Stance_row {
    std::string key;
    std::string name;
    std::vector<std::string> skill_key;
    std::vector<Stance_change> attribute;
};

struct Item_row {
    std::string key;
    std::string name;
};

struct Technique_row {
    std::string key;
    std::string name;
};
