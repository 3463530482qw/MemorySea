float Menu::private_side_wave(int side) const {
    float turn = seconds * 6.2831853f / border_lap;
    float phase = turn - static_cast<float>(side) * 1.5707963f;
    return std::cos(phase);
}
