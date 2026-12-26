void Battle::private_random_unit(double& value) {
    uint64_t z = random_state + 0x9e3779b97f4a7c15ULL;
    random_state = z;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    z = z ^ (z >> 31);
    value = static_cast<double>(z >> 11) * (1.0 / 9007199254740992.0);
}
