struct Unit_stat {
    int attack{0};
    int defense{0};
    int hp_max{0};
    int hp_now{0};
    int mp_max{0};
    int mp_now{0};
    int speed{0};
    int decision{0};
    int decision_now{0};
    int decision_recover{0};
    int crit_rate{0};
    int crit_damage{0};
    int element_mastery{0};
    int element_control{0};
    int imbalance_max{0};
    int imbalance_now{0};
    int element_max{0};
    int element_now{0};
    int luck{0};
    int technique{0};
    int damage_increase{0};
    int dealt_damage_increase{0};
    int element_damage_increase{0};
    int element_buildup_increase{0};
    int damage_resistance{0};
    int element_damage_resistance{0};
    int element_resistance{0};
};
using 角色属性 = Unit_stat;

struct Stat_field {
    const char* key;
    const char* kind;
    const char* start;
    int Unit_stat::* value;
    int Unit_stat::* now;
};

const Stat_field stat_field[] = {
    {"attack", "int", "none", &Unit_stat::attack, nullptr},
    {"defense", "int", "none", &Unit_stat::defense, nullptr},
    {"hp", "cap", "full", &Unit_stat::hp_max, &Unit_stat::hp_now},
    {"mp", "cap", "full", &Unit_stat::mp_max, &Unit_stat::mp_now},
    {"speed", "int", "none", &Unit_stat::speed, nullptr},
    {"decision", "cap", "full", &Unit_stat::decision, &Unit_stat::decision_now},
    {"crit_rate", "percent", "none", &Unit_stat::crit_rate, nullptr},
    {"crit_damage", "percent", "none", &Unit_stat::crit_damage, nullptr},
    {"element_mastery", "int", "none", &Unit_stat::element_mastery, nullptr},
    {"element_control", "int", "none", &Unit_stat::element_control, nullptr},
    {"imbalance", "cap", "empty", &Unit_stat::imbalance_max, &Unit_stat::imbalance_now},
    {"element_gauge", "cap", "empty", &Unit_stat::element_max, &Unit_stat::element_now},
    {"luck", "percent", "none", &Unit_stat::luck, nullptr},
    {"technique", "int", "none", &Unit_stat::technique, nullptr},
    {"decision_recover", "int", "none", &Unit_stat::decision_recover, nullptr},
    {"damage_increase", "percent", "soft", &Unit_stat::damage_increase, nullptr},
    {"dealt_damage_increase", "percent", "soft", &Unit_stat::dealt_damage_increase, nullptr},
    {"element_damage_increase", "percent", "soft", &Unit_stat::element_damage_increase, nullptr},
    {"element_buildup_increase", "percent", "soft", &Unit_stat::element_buildup_increase, nullptr},
    {"damage_resistance", "percent", "soft", &Unit_stat::damage_resistance, nullptr},
    {"element_damage_resistance", "percent", "soft", &Unit_stat::element_damage_resistance, nullptr},
    {"element_resistance", "percent", "soft", &Unit_stat::element_resistance, nullptr}
};
constexpr int stat_field_count = 22;
