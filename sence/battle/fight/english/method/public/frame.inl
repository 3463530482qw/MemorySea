void Battle::frame(float frame_seconds, float frame_pulse) {
    seconds = frame_seconds;
    pulse = frame_pulse;
    if (!clock_ready) {
        clock_ready = true;
        phase_mark = seconds;
    } else if (seconds - phase_mark >= phase_span) {
        private_advance();
        phase_mark = seconds;
    }
    private_paint();
}
