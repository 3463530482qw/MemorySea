void Menu::private_chevron(float tip_x, float tip_y, uint8_t red, uint8_t green, uint8_t blue, float alpha) {
    private_line(tip_x, tip_y, tip_x + chevron_dx, tip_y + chevron_dy, mark_z, red, green, blue, alpha);
    private_line(tip_x, tip_y, tip_x + chevron_dx, tip_y - chevron_dy, mark_z, red, green, blue, alpha);
}
