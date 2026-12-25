void Prepare::private_catalog_box(int visible, float& left, float& bottom, float& right, float& top) const {
    left = catalog_left + 12.0f;
    right = catalog_right - 12.0f;
    top = catalog_top - 40.0f - static_cast<float>(visible) * catalog_row_h;
    bottom = top - (catalog_row_h - 6.0f);
}
