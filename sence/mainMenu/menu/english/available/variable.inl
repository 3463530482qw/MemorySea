struct item {
    std::string text{};
    float x{0.0f};
    float y{0.0f};
    float z{1.0f};
    float font_size{36.0f};
    std::string align{"center"};
    uint8_t red{255};
    uint8_t green{255};
    uint8_t blue{255};
    float alpha{1.0f};
    float plate_width{0.0f};
    float plate_height{0.0f};
    uint8_t plate_red{255};
    uint8_t plate_green{255};
    uint8_t plate_blue{255};
    float plate_alpha{0.0f};
    std::string action{};   // 空着不响应;exit = 点这块结束程序
};
std::vector<item> items{};
std::string background{};   // 背景图路径:空着就不铺
Font* face{nullptr};        // 借用槽位里的字体,不持有
