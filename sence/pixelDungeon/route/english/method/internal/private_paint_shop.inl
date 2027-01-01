void Route::private_paint_shop() {
    if (!shop_open) {
        return;
    }
    private_fill(0.0f, 0.0f, canvas_w, canvas_h, 3.0f, 4, 8, 14, 0.55f);
    private_fill(shop_left, shop_bottom, shop_right, shop_top, 3.2f, 8, 16, 26, 0.96f);
    private_fill(shop_left, shop_top - 2.0f, shop_right, shop_top, 3.3f, gold_red, gold_green, gold_blue, 0.9f);
    label_z = 3.6f;
    float mid_x = (shop_left + shop_right) * 0.5f;
    private_label(mid_x, 640.0f, 28.0f, 0.0f, "商店", "center", gold_red, gold_green, gold_blue, 0.98f, 1.0f);
    camp_purse = "金币 " + std::to_string(camp_gold);
    private_label(mid_x, 580.0f, 18.0f, 0.0f, camp_purse.c_str(), "center", ink_red, ink_green, ink_blue, 0.9f, 1.0f);
    private_fill(shop_row_left, shop_rest_bottom, shop_row_right, shop_rest_top, 3.4f, 12, 22, 32, hot_shop_rest ? 0.98f : 0.88f);
    private_label(mid_x, shop_rest_top - 16.0f, 20.0f, 0.0f, "恢复    12", "center", hot_shop_rest ? gold_red : ink_red, hot_shop_rest ? gold_green : ink_green, hot_shop_rest ? gold_blue : ink_blue, 0.95f, 1.0f);
    private_fill(shop_row_left, shop_item_bottom, shop_row_right, shop_item_top, 3.4f, 12, 22, 32, hot_shop_item ? 0.98f : 0.88f);
    private_label(mid_x, shop_item_top - 16.0f, 20.0f, 0.0f, "占位    8", "center", hot_shop_item ? gold_red : ink_red, hot_shop_item ? gold_green : ink_green, hot_shop_item ? gold_blue : ink_blue, 0.95f, 1.0f);
    private_fill(shop_row_left, shop_leave_bottom, shop_row_right, shop_leave_top, 3.4f, 12, 22, 32, hot_shop_leave ? 0.98f : 0.88f);
    private_label(mid_x, shop_leave_top - 16.0f, 20.0f, 0.0f, "离开", "center", hot_shop_leave ? gold_red : ink_red, hot_shop_leave ? gold_green : ink_green, hot_shop_leave ? gold_blue : ink_blue, 0.95f, 1.0f);
    label_z = 2.0f;
}
