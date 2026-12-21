void Route::private_generate() {
    uint64_t seed = static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count());
    if (seed == 0) {
        seed = 1;
    }
    for (int attempt = 0; attempt < 8; attempt++) {
        rng_seed = seed + static_cast<uint64_t>(attempt) * 0x9e3779b97f4a7c15ull;
        rng_state = rng_seed;
        private_reset();
        private_paths();
        private_trim();
        private_assign();
        int starts = 0;
        for (int col = 0; col < map_width; col++) {
            if (node_used[0][col]) {
                starts += 1;
            }
        }
        if (starts > 0) {
            private_layout();
            return;
        }
    }
    private_layout();
}
