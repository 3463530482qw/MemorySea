void Prepare::private_confirm() {
    if (enter_on && progress_ok && trail_count < trail_cap) {
        here_row = enter_row;
        here_col = enter_col;
        here_boss = false;
        trail_row[trail_count] = enter_row;
        trail_col[trail_count] = enter_col;
        trail_count += 1;
        private_write_progress();
    }
    private_write_party();
    private_remove_file("json/savadata/prepare_enter.json");
    场景.目标场景 = "pixelDungeon";
}
