int Route::private_shop_pick(float x, float y) const {
    if (!shop_open) {
        return 0;
    }
    if (private_inside(x, y, shop_row_left, shop_rest_bottom, shop_row_right, shop_rest_top)) {
        return 1;
    }
    if (private_inside(x, y, shop_row_left, shop_item_bottom, shop_row_right, shop_item_top)) {
        return 2;
    }
    if (private_inside(x, y, shop_row_left, shop_leave_bottom, shop_row_right, shop_leave_top)) {
        return 3;
    }
    return 0;
}
