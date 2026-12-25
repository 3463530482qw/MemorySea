void Route::private_read_row(int row, simdjson::dom::element row_el) {
    simdjson::dom::array used;
    simdjson::dom::array kind;
    simdjson::dom::array pos_x;
    simdjson::dom::array pos_y;
    simdjson::dom::array edge;
    if (row_el.at_key("used").get_array().get(used) || row_el.at_key("kind").get_array().get(kind)) {
        throw std::runtime_error("Route::private_read_row => used or kind missing");
    }
    if (row_el.at_key("x").get_array().get(pos_x) || row_el.at_key("y").get_array().get(pos_y)) {
        throw std::runtime_error("Route::private_read_row => position missing");
    }
    if (row_el.at_key("edge").get_array().get(edge)) {
        throw std::runtime_error("Route::private_read_row => edge missing");
    }
    int col = 0;
    for (simdjson::dom::element item : used) {
        if (col >= map_width) {
            break;
        }
        int64_t bit = 0;
        if (item.get_int64().get(bit)) {
            throw std::runtime_error("Route::private_read_row => used is not an int");
        }
        node_used[row][col] = bit != 0;
        col += 1;
    }
    col = 0;
    for (simdjson::dom::element item : kind) {
        if (col >= map_width) {
            break;
        }
        int64_t value = 0;
        if (item.get_int64().get(value)) {
            throw std::runtime_error("Route::private_read_row => kind is not an int");
        }
        node_kind[row][col] = static_cast<int>(value);
        col += 1;
    }
    col = 0;
    for (simdjson::dom::element item : pos_x) {
        if (col >= map_width) {
            break;
        }
        double value = 0.0;
        if (item.get_double().get(value)) {
            throw std::runtime_error("Route::private_read_row => x is not a number");
        }
        node_px[row][col] = static_cast<float>(value);
        col += 1;
    }
    col = 0;
    for (simdjson::dom::element item : pos_y) {
        if (col >= map_width) {
            break;
        }
        double value = 0.0;
        if (item.get_double().get(value)) {
            throw std::runtime_error("Route::private_read_row => y is not a number");
        }
        node_py[row][col] = static_cast<float>(value);
        col += 1;
    }
    col = 0;
    for (simdjson::dom::element item : edge) {
        if (col >= map_width) {
            break;
        }
        simdjson::dom::array dests;
        if (item.get_array().get(dests)) {
            throw std::runtime_error("Route::private_read_row => edge is not an array");
        }
        int count = 0;
        for (simdjson::dom::element dest : dests) {
            if (count >= edge_cap) {
                break;
            }
            int64_t value = 0;
            if (dest.get_int64().get(value)) {
                throw std::runtime_error("Route::private_read_row => edge dest is not an int");
            }
            edge_to[row][col][count] = static_cast<int>(value);
            count += 1;
        }
        edge_count[row][col] = count;
        col += 1;
    }
}
