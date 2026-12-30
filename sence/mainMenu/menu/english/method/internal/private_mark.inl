void Menu::private_mark(float step) {
    if (step < 0.0f) {
        step = 0.0f;
    }
    if (step > 0.05f) {
        step = 0.05f;
    }
    for (int i = 0; i < item_count; i++) {
        float goal = 0.0f;
        if (i == index) {
            goal = 1.0f;
        }
        if (goal != mark_goal[i]) {
            mark_from[i] = mark_mix[i];
            mark_goal[i] = goal;
            mark_time[i] = 0.0f;
            float travel = goal - mark_from[i];
            if (travel < 0.0f) {
                travel = -travel;
            }
            mark_dur[i] = mark_span * travel;
        }
        if (mark_dur[i] <= 0.0f) {
            mark_mix[i] = mark_goal[i];
            continue;
        }
        mark_time[i] += step;
        float t = mark_time[i] / mark_dur[i];
        if (t >= 1.0f) {
            mark_mix[i] = mark_goal[i];
            mark_dur[i] = 0.0f;
            continue;
        }
        mark_mix[i] = mark_from[i] + (mark_goal[i] - mark_from[i]) * private_ease(t);
    }
}
