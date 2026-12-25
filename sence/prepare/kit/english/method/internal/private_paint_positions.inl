void Prepare::private_paint_positions() {
    for (int i = 0; i < position_count; i++) {
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_card_box(i, left, bottom, right, top);
        int actor = private_actor_at(i);
        bool filled = actor >= 0;
        private_fill(left, bottom, right, top, 0.35f, 10, 18, 28, filled ? 0.8f : 0.45f);
        private_fill(left, top - 3.0f, right, top, 0.5f, slot_red[i], slot_green[i], slot_blue[i], 0.92f);
        float cx = (left + right) * 0.5f;
        private_label(cx, top - 14.0f, 16.0f, 0.0f, position_row[i].name.c_str(), "center", slot_red[i], slot_green[i], slot_blue[i], 0.95f, 1.0f);
        const char* who = filled ? actor_row[static_cast<size_t>(actor)].name.c_str() : "空";
        private_label(cx, top - 52.0f, 28.0f, 0.0f, who, "center", filled ? ink_red : dim_red, filled ? ink_green : dim_green, filled ? ink_blue : dim_blue, 0.96f, 1.0f);
        std::string bonus = position_row[i].bonus + " +" + std::to_string(position_row[i].value);
        private_label(cx, top - 92.0f, 15.0f, 0.0f, bonus.c_str(), "center", dim_red, dim_green, dim_blue, 0.9f, 1.0f);
    }
}
