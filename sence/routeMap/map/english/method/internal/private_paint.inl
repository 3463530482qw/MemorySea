void Route_make::private_paint() {
    label_z = 2.0f;
    private_paint_sea();
    const char* title = pace_name[1];
    if (made_count >= 1 && made_count <= 5) {
        title = pace_name[made_count];
    }
    float mid_x = canvas_w * 0.5f;
    private_fill(mid_x - 220.0f, 548.0f, mid_x + 220.0f, 550.0f, 1.2f, gold_red, gold_green, gold_blue, 0.8f);
    private_label(mid_x, 520.0f, 36.0f, 0.0f, title, "center", ink_red, ink_green, ink_blue, 0.96f, 1.0f);
    private_label(mid_x, 456.0f, 18.0f, 0.0f, "五张路线写入之后进入第 1 大关", "center", dim_red, dim_green, dim_blue, 0.78f, 1.0f);
}
