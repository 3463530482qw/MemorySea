int Route_make::private_roll(int min_value, int max_value) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    int span = max_value - min_value + 1;
    if (span <= 1) {
        return min_value;
    }
    return min_value + static_cast<int>(rng_state % static_cast<uint64_t>(span));
}
