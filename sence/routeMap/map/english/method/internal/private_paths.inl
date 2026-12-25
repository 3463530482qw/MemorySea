void Route_make::private_paths() {
    int row_end = map_width - 1;
    int first_start = -1;
    for (int i = 0; i < path_density; i++) {
        int start = private_roll(0, row_end);
        if (i == 0) {
            first_start = start;
        }
        int guard = 0;
        while (start == first_start && i == 1 && guard < 16) {
            start = private_roll(0, row_end);
            guard += 1;
        }
        private_walk(start);
    }
}
