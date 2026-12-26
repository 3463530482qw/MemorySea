struct Stance_change {
    std::string key;
    int value{0};
};

struct Skill_buff {
    std::vector<Stance_change> attribute;
    int duration{0};
};

struct Skill_row {
    std::string key;
    std::string name;
    int penalty{0};
    int penalty_cap{100};
    int range{0};
    int damage_rate{0};
    int hit_rate{0};
    int element_rate{0};
    std::vector<Skill_buff> buff;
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
