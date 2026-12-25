struct Name_row {
    std::string key;
    std::string name;
};

struct Position_row {
    std::string key;
    std::string name;
    std::string bonus;
    int value{0};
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
