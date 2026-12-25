void Route_make::private_trim() {
    bool seen[map_width]{};
    for (int col = 0; col < map_width; col++) {
        int write = 0;
        for (int edge = 0; edge < edge_count[0][col]; edge++) {
            int dest = edge_to[0][col][edge];
            if (dest < 0 || dest >= map_width) {
                continue;
            }
            if (seen[dest]) {
                int kept = 0;
                for (int parent = 0; parent < parent_count[1][dest]; parent++) {
                    if (parent_from[1][dest][parent] == col) {
                        continue;
                    }
                    parent_from[1][dest][kept] = parent_from[1][dest][parent];
                    kept += 1;
                }
                parent_count[1][dest] = kept;
                continue;
            }
            seen[dest] = true;
            edge_to[0][col][write] = dest;
            write += 1;
        }
        edge_count[0][col] = write;
    }
}
