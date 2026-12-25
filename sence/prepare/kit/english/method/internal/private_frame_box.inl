void Prepare::private_frame_box(float left, float bottom, float right, float top, float thick, float z, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    private_fill(left, top - thick, right, top, z, red, green, blue, alpha);
    private_fill(left, bottom, right, bottom + thick, z, red, green, blue, alpha);
    private_fill(left, bottom, left + thick, top, z, red, green, blue, alpha);
    private_fill(right - thick, bottom, right, top, z, red, green, blue, alpha);
}
