void Menu::private_diamond(float x, float y, float alpha) {
    if (alpha <= 0.0f) {
        return;
    }
    窗口.drawer.picture()
        .from(x - diamond_outer, y - diamond_outer, 1.82f)
        .to(x + diamond_outer, y + diamond_outer, 1.82f)
        .rotation_point(x, y, 1.82f)
        .rotation(0.0f, 0.0f, 45.0f)
        .rgba(255, 255, 255, alpha);
    窗口.drawer.picture()
        .from(x - diamond_inner, y - diamond_inner, 1.92f)
        .to(x + diamond_inner, y + diamond_inner, 1.92f)
        .rotation_point(x, y, 1.92f)
        .rotation(0.0f, 0.0f, 45.0f)
        .rgba(255, 55, 103, alpha);
}
