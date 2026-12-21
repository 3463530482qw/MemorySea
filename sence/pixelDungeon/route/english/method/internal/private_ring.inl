void Route::private_ring(float center_x, float center_y, float half, float z, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    float thick = 2.0f;
    private_fill(center_x - half, center_y + half - thick, center_x + half, center_y + half, z, red, green, blue, alpha);
    private_fill(center_x - half, center_y - half, center_x + half, center_y - half + thick, z, red, green, blue, alpha);
    private_fill(center_x - half, center_y - half, center_x - half + thick, center_y + half, z, red, green, blue, alpha);
    private_fill(center_x + half - thick, center_y - half, center_x + half, center_y + half, z, red, green, blue, alpha);
}
