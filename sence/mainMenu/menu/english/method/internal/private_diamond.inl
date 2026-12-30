void Menu::private_diamond(float x, float y) {
    窗口.drawer.picture()
        .from(x - diamond_outer, y - diamond_outer, 1.35f)
        .to(x + diamond_outer, y + diamond_outer, 1.35f)
        .rotation_point(x, y, 1.35f)
        .rotation(0.0f, 0.0f, 45.0f)
        .rgba(255, 255, 255, 1.0f);
    窗口.drawer.picture()
        .from(x - diamond_inner, y - diamond_inner, 1.45f)
        .to(x + diamond_inner, y + diamond_inner, 1.45f)
        .rotation_point(x, y, 1.45f)
        .rotation(0.0f, 0.0f, 45.0f)
        .rgba(255, 127, 166, 1.0f);
}
