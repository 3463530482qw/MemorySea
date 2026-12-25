void Route_make::private_fill(float left, float bottom, float right, float top, float z, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    窗口.drawer.picture()
        .from(left, bottom, z)
        .to(right, top, z)
        .rgba(red, green, blue, alpha);
}
