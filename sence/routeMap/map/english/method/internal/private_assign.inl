void Route_make::private_assign() {
    int budget = 0;
    for (int row = 0; row < map_height; row++) {
        if (row == map_height - 2) {
            continue;
        }
        for (int col = 0; col < map_width; col++) {
            bool linked = edge_count[row][col] > 0;
            bool crowned = row == map_height - 1 && parent_count[row][col] > 0;
            if (linked || crowned) {
                budget += 1;
            }
        }
    }
    for (int col = 0; col < map_width; col++) {
        node_kind[0][col] = kind_fight;
        node_kind[8][col] = kind_chest;
        node_kind[map_height - 1][col] = kind_rest;
    }
    int list[list_cap];
    int count = 0;
    int shop_n = static_cast<int>(std::lround(0.05 * static_cast<double>(budget)));
    int rest_n = static_cast<int>(std::lround(0.12 * static_cast<double>(budget)));
    int elite_n = static_cast<int>(std::lround(0.08 * static_cast<double>(budget)));
    int event_n = static_cast<int>(std::lround(0.22 * static_cast<double>(budget)));
    for (int i = 0; i < shop_n && count < list_cap; i++) {
        list[count] = kind_shop;
        count += 1;
    }
    for (int i = 0; i < rest_n && count < list_cap; i++) {
        list[count] = kind_rest;
        count += 1;
    }
    for (int i = 0; i < elite_n && count < list_cap; i++) {
        list[count] = kind_elite;
        count += 1;
    }
    for (int i = 0; i < event_n && count < list_cap; i++) {
        list[count] = kind_event;
        count += 1;
    }
    int open = 0;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            if (edge_count[row][col] > 0 && node_kind[row][col] == 0) {
                open += 1;
            }
        }
    }
    while (count < open && count < list_cap) {
        list[count] = kind_fight;
        count += 1;
    }
    for (int i = count; i >= 2; i--) {
        int index = private_roll(0, i - 1);
        int swap = list[index];
        list[index] = list[i - 1];
        list[i - 1] = swap;
    }
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            if (edge_count[row][col] == 0 || node_kind[row][col] != 0) {
                continue;
            }
            int chosen_at = -1;
            for (int i = 0; i < count; i++) {
                if (!private_blocked(row, col, list[i])) {
                    chosen_at = i;
                    break;
                }
            }
            if (chosen_at >= 0) {
                node_kind[row][col] = list[chosen_at];
                for (int i = chosen_at; i + 1 < count; i++) {
                    list[i] = list[i + 1];
                }
                count -= 1;
            }
        }
    }
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            if (edge_count[row][col] > 0 && node_kind[row][col] == 0) {
                node_kind[row][col] = kind_fight;
            }
            bool linked = edge_count[row][col] > 0;
            bool crowned = row == map_height - 1 && parent_count[row][col] > 0;
            node_used[row][col] = linked || crowned;
        }
    }
}
