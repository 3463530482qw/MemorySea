void Route::private_line(float x0, float y0, float x1, float y1, float z, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    窗口.drawer.line()
        .from(x0, y0, z)
        .to(x1, y1, z)
        .size(3.2f, 1.0f)
        .rgba(red, green, blue, alpha);
}
