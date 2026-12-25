void Route_make::private_write_map(int stage) {
    std::string body;
    body.reserve(8192);
    body += "{\n    \"stage\": ";
    body += std::to_string(stage);
    body += ",\n    \"width\": ";
    body += std::to_string(map_width);
    body += ",\n    \"height\": ";
    body += std::to_string(map_height);
    body += ",\n    \"boss_x\": ";
    body += std::to_string(boss_px);
    body += ",\n    \"boss_y\": ";
    body += std::to_string(boss_py);
    body += ",\n    \"row\": [\n";
    for (int row = 0; row < map_height; row++) {
        if (row > 0) {
            body += ",\n";
        }
        body += "        {\"used\": [";
        for (int col = 0; col < map_width; col++) {
            if (col > 0) {
                body += ", ";
            }
            body += node_used[row][col] ? "1" : "0";
        }
        body += "], \"kind\": [";
        for (int col = 0; col < map_width; col++) {
            if (col > 0) {
                body += ", ";
            }
            body += std::to_string(node_kind[row][col]);
        }
        body += "], \"x\": [";
        for (int col = 0; col < map_width; col++) {
            if (col > 0) {
                body += ", ";
            }
            body += std::to_string(node_px[row][col]);
        }
        body += "], \"y\": [";
        for (int col = 0; col < map_width; col++) {
            if (col > 0) {
                body += ", ";
            }
            body += std::to_string(node_py[row][col]);
        }
        body += "], \"edge\": [";
        for (int col = 0; col < map_width; col++) {
            if (col > 0) {
                body += ", ";
            }
            body += "[";
            for (int edge = 0; edge < edge_count[row][col]; edge++) {
                if (edge > 0) {
                    body += ", ";
                }
                body += std::to_string(edge_to[row][col][edge]);
            }
            body += "]";
        }
        body += "]}";
    }
    body += "\n    ]\n}\n";
    std::string path = "json/routeMap/" + std::to_string(stage) + ".json";
    private_write_text(path.c_str(), body);
}
