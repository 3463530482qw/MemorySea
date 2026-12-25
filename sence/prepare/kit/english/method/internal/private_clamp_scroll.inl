void Prepare::private_clamp_scroll() {
    int count = static_cast<int>(private_catalog().size());
    int max_scroll = count - catalog_visible;
    if (max_scroll < 0) {
        max_scroll = 0;
    }
    if (catalog_scroll < 0) {
        catalog_scroll = 0;
    }
    if (catalog_scroll > max_scroll) {
        catalog_scroll = max_scroll;
    }
}
