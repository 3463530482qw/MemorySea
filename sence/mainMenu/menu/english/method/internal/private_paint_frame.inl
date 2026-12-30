void Menu::private_paint_frame() {
    float z = 1.0f;
    float top = private_side_wave(0);
    float right = private_side_wave(1);
    float bottom = private_side_wave(2);
    float left = private_side_wave(3);
    float top_in = 451.0f + top * border_reach_x;
    float top_out = 1148.0f - top * border_reach_x;
    float bottom_in = 451.0f + bottom * border_reach_x;
    float bottom_out = 1148.0f - bottom * border_reach_x;
    float left_high = 649.0f - left * border_reach_y;
    float left_low = 252.0f + left * border_reach_y;
    float right_high = 649.0f - right * border_reach_y;
    float right_low = 252.0f + right * border_reach_y;
    private_line(24.0f, 851.0f, top_in, 851.0f, z, 255, 255, 255, 1.0f);
    private_line(top_out, 851.0f, 1576.0f, 851.0f, z, 255, 255, 255, 1.0f);
    private_line(24.0f, 52.0f, bottom_in, 52.0f, z, 255, 255, 255, 1.0f);
    private_line(bottom_out, 52.0f, 1576.0f, 52.0f, z, 255, 255, 255, 1.0f);
    private_line(50.0f, left_high, 50.0f, 876.0f, z, 255, 255, 255, 1.0f);
    private_line(50.0f, 25.0f, 50.0f, left_low, z, 255, 255, 255, 1.0f);
    private_line(1550.0f, right_high, 1550.0f, 876.0f, z, 255, 255, 255, 1.0f);
    private_line(1550.0f, 25.0f, 1550.0f, right_low, z, 255, 255, 255, 1.0f);
    private_line(180.0f, 169.0f, 180.0f, 731.0f, z, 255, 255, 255, 1.0f);
    private_line(580.0f, 110.0f, 580.0f, 792.0f, z, 255, 255, 255, 1.0f);
}
