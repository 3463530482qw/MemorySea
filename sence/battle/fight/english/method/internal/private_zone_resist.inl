double Battle::private_zone_resist(int percent) const {
    double rate = 1.0 + static_cast<double>(std::max(0, percent)) * battle_rule.zone_scale;
    if (rate < 0.05) {
        rate = 0.05;
    }
    return 1.0 / rate;
}
