void Prepare::private_tab_box(int index, float& left, float& bottom, float& right, float& top) const {
    left = tab_x0 + static_cast<float>(index) * (tab_w + tab_gap);
    right = left + tab_w;
    bottom = tab_bottom;
    top = tab_top;
}
