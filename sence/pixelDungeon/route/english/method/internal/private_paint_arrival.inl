void Route::private_paint_arrival() {
    if (arrival_pending || arrived_at < 0.0f || stage_index < 1 || stage_index > 5) {
        return;
    }
    float age = seconds - arrived_at;
    if (age < 0.0f || age >= 2.8f) {
        return;
    }
    float left = title_x - 168.0f;
    float right = title_x + 168.0f;
    float bottom = 392.0f;
    float top = 468.0f;
    private_fill(left, bottom, right, top, 3.2f, 8, 16, 26, 0.94f);
    private_fill(left, top - 2.0f, right, top, 3.3f, gold_red, gold_green, gold_blue, 0.9f);
    label_z = 3.5f;
    private_label(title_x, top - 18.0f, 28.0f, 0.0f, arrival_name[stage_index], "center", gold_red, gold_green, gold_blue, 0.98f, 1.0f);
    label_z = 2.0f;
}
