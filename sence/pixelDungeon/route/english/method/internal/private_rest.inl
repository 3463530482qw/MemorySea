void Route::private_rest() {
    private_read_camp(true);
    if (camp_member.empty()) {
        room_notice = "没有可以休息的人";
        notice_at = seconds;
        return;
    }
    private_heal_camp();
    private_write_camp();
    room_notice = "已休息";
    notice_at = seconds;
}
