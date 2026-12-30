void Menu::private_fade(float x0, float y0, float x1, float y1, float z, float alpha0, float alpha1) {
    float half = 1.0f;
    float left = x0;
    float right = x1;
    float bottom = y0;
    float top = y1;
    float corner0 = alpha0;
    float corner1 = alpha1;
    float corner2 = alpha1;
    float corner3 = alpha0;
    if (y0 == y1) {
        bottom = y0 - half;
        top = y0 + half;
        if (x0 > x1) {
            left = x1;
            right = x0;
            corner0 = alpha1;
            corner1 = alpha0;
            corner2 = alpha0;
            corner3 = alpha1;
        }
    } else {
        left = x0 - half;
        right = x0 + half;
        if (y0 > y1) {
            bottom = y1;
            top = y0;
            corner0 = alpha0;
            corner1 = alpha0;
            corner2 = alpha1;
            corner3 = alpha1;
        } else {
            corner0 = alpha1;
            corner1 = alpha1;
            corner2 = alpha0;
            corner3 = alpha0;
        }
    }
    窗口.drawer.picture()
        .from(left, bottom, z)
        .to(right, top, z)
        .corner_rgba(0, 255, 255, 255, corner0)
        .corner_rgba(1, 255, 255, 255, corner1)
        .corner_rgba(2, 255, 255, 255, corner2)
        .corner_rgba(3, 255, 255, 255, corner3);
}
