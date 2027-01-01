double Battle::private_zone_bonus(int percent) const {
    double rate = 1.0 + static_cast<double>(percent) * battle_rule.zone_scale;
    return std::clamp(rate, 0.05, 10.0);
}
