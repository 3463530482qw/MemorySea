void Role::private_diamond(float x, float y, float half, float z, float alpha) {
    窗口.drawer.picture()
        .from(x - half, y - half, z)
        .to(x + half, y + half, z)
        .rotation_point(x, y, z)
        .rotation(0.0f, 0.0f, 45.0f)
        .rgba(gold_red, gold_green, gold_blue, alpha);
}
