void Prepare::private_paint_party() {
    for (int i = 0; i < static_cast<int>(actor_row.size()); i++) {
        float left = 0.0f;
        float bottom = 0.0f;
        float right = 0.0f;
        float top = 0.0f;
        private_actor_box(i, left, bottom, right, top);
        bool selected = i == selected_actor;
        private_fill(left, bottom, right, top, 0.35f, 10, 18, 28, selected ? 0.94f : 0.72f);
        private_fill(left, top - 3.0f, right, top, 0.5f, gold_red, gold_green, gold_blue, 0.92f);
        if (selected) {
            float alpha = 0.55f + 0.4f * pulse;
            private_frame_box(left - 3.0f, bottom - 3.0f, right + 3.0f, top + 3.0f, 2.0f, 1.1f, gold_red, gold_green, gold_blue, alpha);
        }
        float cx = (left + right) * 0.5f;
        const char* stand = "未出战";
        int pos = actor_row[static_cast<size_t>(i)].position;
        if (pos >= 0 && pos < position_count) {
            stand = position_row[pos].name.c_str();
        }
        private_label(cx, top - 14.0f, 16.0f, 0.0f, "角色", "center", gold_red, gold_green, gold_blue, 0.95f, 1.0f);
        private_label(cx, top - 52.0f, 28.0f, 0.0f, actor_row[static_cast<size_t>(i)].name.c_str(), "center", ink_red, ink_green, ink_blue, 0.96f, 1.0f);
        private_label(cx, top - 92.0f, 15.0f, 0.0f, stand, "center", dim_red, dim_green, dim_blue, 0.9f, 1.0f);
    }
}
