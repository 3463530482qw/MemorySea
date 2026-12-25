bool Route_make::private_blocked(int row, int col, int kind) const {
    if (row <= 4 && (kind == kind_rest || kind == kind_elite)) {
        return true;
    }
    if (row >= 13 && kind == kind_rest) {
        return true;
    }
    bool parent_rule = kind == kind_rest || kind == kind_chest || kind == kind_shop || kind == kind_elite;
    if (parent_rule && row > 0) {
        for (int parent = 0; parent < parent_count[row][col]; parent++) {
            int parent_col = parent_from[row][col][parent];
            if (parent_col >= 0 && node_kind[row - 1][parent_col] == kind) {
                return true;
            }
        }
    }
    if (row > 0) {
        for (int parent = 0; parent < parent_count[row][col]; parent++) {
            int parent_col = parent_from[row][col][parent];
            if (parent_col < 0) {
                continue;
            }
            for (int edge = 0; edge < edge_count[row - 1][parent_col]; edge++) {
                int sib = edge_to[row - 1][parent_col][edge];
                if (sib != col && sib >= 0 && node_kind[row][sib] == kind) {
                    return true;
                }
            }
        }
    }
    return false;
}
