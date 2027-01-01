bool Route::private_can_advance() const {
    return !run_cleared && !ending_open && here_boss && stage_index >= 1 && stage_index < 5;
}
