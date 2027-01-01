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
    std::string target{"opposite"};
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
    std::string target{"opposite"};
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

struct Unit_buff {
    std::vector<Stance_change> attribute;
    int remaining{0};
};

struct Collection_member {
    std::string key;
    int hp_now{0};
    int mp_now{0};
    int decision_now{0};
    std::vector<std::string> stance;
    std::vector<std::string> technique;
    std::vector<std::string> skill;
};

struct Collection_book {
    std::string kind;
    std::string key;
};

struct Battle_rule {
    double defense_scale{100.0};
    double technique_chance_per_point{1.0};
    double technique_damage_per_point{0.01};
    double enemy_max_hp_rate{1.0};
    double enemy_damage_rate{1.0};
    double hp_recover_rate{0.1};
    int currency_amount{20};
    double loot_repeat_rate{0.77};
    double loot_item_rate{0.5};
    double loot_skill_rate{0.4};
    double loot_technique_rate{0.2};
    double loot_stance_rate{0.1};
    double loot_character_rate{0.05};
    int max_actions_per_turn{32};
    int max_loot_rounds{1000};
    double zone_scale{0.01};
    double imbalance_push_rate{0.34};
    double imbalance_break_rate{1.5};
};

struct Battle_action {
    int kind{0};
    std::string key;
    int index{0};
    int item_slot{-1};
    int target_side{-1};
    int target_slot{-1};
};
