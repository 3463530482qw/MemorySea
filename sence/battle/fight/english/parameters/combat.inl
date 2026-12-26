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
    int mp_cost{0};
    int decision_cost{0};
    std::vector<Skill_buff> buff;
};

struct Stance_row {
    std::string key;
    std::string name;
    std::vector<std::string> skill_key;
    std::vector<Stance_change> attribute;
    int decision_cost{0};
    std::vector<Skill_buff> buff;
    std::string switch_skill;
};

struct Item_row {
    std::string key;
    std::string name;
    int penalty{0};
    int penalty_cap{100};
    int range{0};
    int damage_rate{0};
    int hit_rate{0};
    int element_rate{0};
    int mp_cost{0};
    int decision_cost{0};
    int max_uses{0};
    std::vector<Stance_change> attribute;
    std::vector<Skill_buff> buff;
};

struct Technique_row {
    std::string key;
    std::string name;
    std::vector<Stance_change> attribute;
    std::vector<Skill_buff> buff;
    double mp_cost_rate{1.0};
    double final_damage_rate{1.0};
};
