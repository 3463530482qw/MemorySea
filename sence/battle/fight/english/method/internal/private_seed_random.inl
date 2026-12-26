void Battle::private_seed_random() {
    const char* text = std::getenv("MEMORYSEA_BATTLE_SEED");
    if (text != nullptr && text[0] != '\0') {
        char* stop = nullptr;
        unsigned long long seed = std::strtoull(text, &stop, 10);
        if (stop != text) {
            random_state = static_cast<uint64_t>(seed);
        }
    } else {
        random_state = static_cast<uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
        random_state ^= static_cast<uint64_t>(reinterpret_cast<uintptr_t>(this));
    }
    if (random_state == 0) {
        random_state = 0x9e3779b97f4a7c15ULL;
    }
}
