void Route_make::frame(float frame_seconds, float frame_pulse) {
    seconds = frame_seconds;
    pulse = frame_pulse;
    if (made_count < 5 && (made_count == 0 || seconds - hold_at >= hold_span)) {
        private_make(made_count + 1);
        made_count += 1;
        hold_at = seconds;
    }
    private_paint();
    if (made_count >= 5 && seconds - hold_at >= hold_span) {
        场景.目标场景 = "pixelDungeon";
    }
}
