bool Menu::private_row_ready(simdjson::dom::element row_el) {
    simdjson::dom::array used;
    simdjson::dom::array kind;
    simdjson::dom::array pos_x;
    simdjson::dom::array pos_y;
    simdjson::dom::array edge;
    if (row_el.at_key("used").get_array().get(used) || used.size() < static_cast<size_t>(record_map_width)) {
        return false;
    }
    if (row_el.at_key("kind").get_array().get(kind) || kind.size() < static_cast<size_t>(record_map_width)) {
        return false;
    }
    if (row_el.at_key("x").get_array().get(pos_x) || pos_x.size() < static_cast<size_t>(record_map_width)) {
        return false;
    }
    if (row_el.at_key("y").get_array().get(pos_y) || pos_y.size() < static_cast<size_t>(record_map_width)) {
        return false;
    }
    if (row_el.at_key("edge").get_array().get(edge) || edge.size() < static_cast<size_t>(record_map_width)) {
        return false;
    }
    for (int col = 0; col < record_map_width; col++) {
        simdjson::dom::element item;
        int64_t bit = 0;
        double pos = 0.0;
        simdjson::dom::array dests;
        size_t index = static_cast<size_t>(col);
        if (used.at(index).get(item) || item.get_int64().get(bit)) {
            return false;
        }
        if (kind.at(index).get(item) || item.get_int64().get(bit)) {
            return false;
        }
        if (pos_x.at(index).get(item) || item.get_double().get(pos)) {
            return false;
        }
        if (pos_y.at(index).get(item) || item.get_double().get(pos)) {
            return false;
        }
        if (edge.at(index).get(item) || item.get_array().get(dests)) {
            return false;
        }
        size_t dest_n = dests.size();
        if (dest_n > static_cast<size_t>(record_edge_cap)) {
            dest_n = static_cast<size_t>(record_edge_cap);
        }
        for (size_t i = 0; i < dest_n; i++) {
            simdjson::dom::element dest;
            int64_t value = 0;
            if (dests.at(i).get(dest) || dest.get_int64().get(value)) {
                return false;
            }
        }
    }
    return true;
}
