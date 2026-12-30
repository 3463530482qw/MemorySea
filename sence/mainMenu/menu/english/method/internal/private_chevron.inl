void Menu::private_chevron(float tip_x, float tip_y, float alpha) {
    private_line(tip_x, tip_y, tip_x + chevron_dx, tip_y + chevron_dy, mark_z, 255, 255, 255, alpha);
    private_line(tip_x, tip_y, tip_x + chevron_dx, tip_y - chevron_dy, mark_z, 255, 255, 255, alpha);
}
