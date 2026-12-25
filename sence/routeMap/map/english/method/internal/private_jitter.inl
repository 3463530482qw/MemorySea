float Route_make::private_jitter(int row, int col, int axis, float span) const {
    uint32_t n = static_cast<uint32_t>(rng_seed) ^ static_cast<uint32_t>(row * 131 + col * 17 + axis * 91 + 1);
    n ^= n << 13;
    n ^= n >> 17;
    n ^= n << 5;
    float unit = static_cast<float>(n & 1023u) / 1023.0f;
    return (unit - 0.5f) * span;
}
