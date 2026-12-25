void Route_make::private_make(int stage) {
    uint64_t seed = base_seed + static_cast<uint64_t>(stage) * 0x9e3779b97f4a7c15ull;
    uint64_t sign = 0;
    for (int guard = 0; guard < 8; guard++) {
        private_generate(seed + static_cast<uint64_t>(guard) * 0x100000001b3ull);
        sign = private_signature();
        bool clash = false;
        for (int i = 0; i < stage - 1; i++) {
            if (seen_sign[i] == sign) {
                clash = true;
            }
        }
        if (!clash) {
            break;
        }
    }
    if (stage >= 1 && stage <= 5) {
        seen_sign[stage - 1] = sign;
    }
    private_write_map(stage);
}
