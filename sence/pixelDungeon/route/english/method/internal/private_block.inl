void Route::private_block(float center_x, float center_y, float half, float z, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    private_fill(center_x - half, center_y - half, center_x + half, center_y + half, z, red, green, blue, alpha);
}
