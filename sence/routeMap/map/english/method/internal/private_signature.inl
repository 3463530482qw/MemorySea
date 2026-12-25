uint64_t Route_make::private_signature() const {
    uint64_t sign = 1469598103934665603ull;
    for (int row = 0; row < map_height; row++) {
        for (int col = 0; col < map_width; col++) {
            sign ^= static_cast<uint64_t>(node_kind[row][col] + 1);
            sign *= 1099511628211ull;
            sign ^= static_cast<uint64_t>(edge_count[row][col] + 3);
            sign *= 1099511628211ull;
            for (int edge = 0; edge < edge_count[row][col]; edge++) {
                sign ^= static_cast<uint64_t>(edge_to[row][col][edge] + 9);
                sign *= 1099511628211ull;
            }
        }
    }
    return sign;
}
