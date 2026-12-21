int role_count{3};
int trait_count{2};
int difficulty_count{3};
const char* role_name[3]{"角色一", "角色二", "角色三"};
const char* role_intro[3]{
    "占位介绍。角色一尚未写入。\n第二行仍是占位。",
    "占位介绍。角色二尚未写入。\n第二行仍是占位。",
    "占位介绍。角色三尚未写入。\n第二行仍是占位。"
};
const char* trait_name[3][2]{
    {"特性甲", "特性乙"},
    {"特性甲", "特性乙"},
    {"特性甲", "特性乙"}
};
const char* difficulty_name[3]{"简单", "普通", "困难"};
uint8_t role_red[3]{38, 176, 108};
uint8_t role_green[3]{108, 118, 86};
uint8_t role_blue[3]{118, 58, 148};
uint8_t role_shade_red[3]{16, 92, 52};
uint8_t role_shade_green[3]{52, 54, 40};
uint8_t role_shade_blue[3]{62, 24, 84};
uint8_t gold_red{198};
uint8_t gold_green{163};
uint8_t gold_blue{106};
uint8_t ink_red{244};
uint8_t ink_green{232};
uint8_t ink_blue{214};
uint8_t dim_red{154};
uint8_t dim_green{178};
uint8_t dim_blue{188};
float canvas_w{1600.0f};
float canvas_h{900.0f};
float seconds{0.0f};
float pulse{1.0f};
float pointer_x{0.0f};
float pointer_y{0.0f};
float label_z{2.0f};
float back_left{36.0f};
float back_bottom{820.0f};
float back_right{164.0f};
float back_top{868.0f};
float forward_left{1436.0f};
float forward_bottom{820.0f};
float forward_right{1564.0f};
float forward_top{868.0f};
float stage_left{32.0f};
float stage_bottom{88.0f};
float stage_right{908.0f};
float stage_top{792.0f};
float card_left{940.0f};
float card_bottom{88.0f};
float card_right{1568.0f};
float card_top{792.0f};
float card_text_x{988.0f};
float portrait_left{300.0f};
float portrait_bottom{300.0f};
float portrait_right{660.0f};
float portrait_top{700.0f};
float arrow_left_x{148.0f};
float arrow_right_x{792.0f};
float arrow_bottom{430.0f};
float arrow_top{570.0f};
float arrow_half_x{44.0f};
float dot_y{208.0f};
float dot_gap{48.0f};
float dot_half{16.0f};
float trait_left{980.0f};
float trait_right{1528.0f};
float trait_top[2]{424.0f, 356.0f};
float trait_height{54.0f};
float difficulty_x[3]{1108.0f, 1254.0f, 1400.0f};
float difficulty_half{70.0f};
float difficulty_bottom{148.0f};
float difficulty_top{220.0f};
int star_count{6};
float star_x[6]{220.0f, 420.0f, 700.0f, 1080.0f, 1320.0f, 1500.0f};
float star_y[6]{850.0f, 830.0f, 862.0f, 844.0f, 828.0f, 856.0f};
float star_phase[6]{0.2f, 1.1f, 2.0f, 0.6f, 1.7f, 2.4f};
bool hot_back{false};
bool hot_forward{false};
int hot_arrow{0};
int hot_dot{-1};
int hot_trait{-1};
int hot_difficulty{-1};
