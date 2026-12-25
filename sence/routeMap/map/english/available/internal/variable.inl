static constexpr int map_width = 7;
static constexpr int map_height = 15;
static constexpr int path_density = 6;
static constexpr int edge_cap = 7;
static constexpr int parent_cap = 6;
static constexpr int list_cap = 128;
int kind_fight{1};
int kind_elite{2};
int kind_event{3};
int kind_shop{4};
int kind_chest{5};
int kind_rest{6};
int kind_boss{7};
int node_kind[map_height][map_width]{};
int edge_count[map_height][map_width]{};
int edge_to[map_height][map_width][edge_cap]{};
int parent_count[map_height][map_width]{};
int parent_from[map_height][map_width][parent_cap]{};
bool node_used[map_height][map_width]{};
bool node_stepped[map_height][map_width]{};
float node_px[map_height][map_width]{};
float node_py[map_height][map_width]{};
int here_row{-1};
int here_col{-1};
bool here_boss{false};
int trail_count{0};
int hot_row{-1};
int hot_col{-1};
bool hot_back{false};
bool hot_boss{false};
uint64_t rng_seed{1};
uint64_t rng_state{1};
uint64_t base_seed{1};
uint64_t seen_sign[5]{};
int made_count{0};
float hold_at{0.0f};
float hold_span{0.45f};
Gnik_luos::Font font_face;
float canvas_w{1600.0f};
float canvas_h{900.0f};
float seconds{0.0f};
float pulse{1.0f};
float label_z{2.0f};
float column_x0{228.0f};
float column_span{142.0f};
float row_y0{112.0f};
float row_span{42.0f};
float boss_px{654.0f};
float boss_py{738.0f};
uint8_t gold_red{198};
uint8_t gold_green{163};
uint8_t gold_blue{106};
uint8_t ink_red{244};
uint8_t ink_green{232};
uint8_t ink_blue{214};
uint8_t dim_red{154};
uint8_t dim_green{178};
uint8_t dim_blue{188};
const char* pace_name[6]{
    "",
    "正在铺第 1/5 关",
    "正在铺第 2/5 关",
    "正在铺第 3/5 关",
    "正在铺第 4/5 关",
    "正在铺第 5/5 关"
};
int star_count{5};
float star_x[5]{80.0f, 180.0f, 1480.0f, 1540.0f, 90.0f};
float star_y[5]{860.0f, 40.0f, 48.0f, 870.0f, 36.0f};
float star_phase[5]{0.2f, 1.1f, 2.0f, 0.6f, 1.7f};
