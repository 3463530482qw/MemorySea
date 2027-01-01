void Route::private_shop_heal() {
    if (camp_gold < shop_cost_rest || camp_member.empty()) {
        room_notice = camp_member.empty() ? "没有可以恢复的人" : "金币不足";
        notice_at = seconds;
        return;
    }
    camp_gold -= shop_cost_rest;
    private_heal_camp();
    private_write_camp();
    room_notice = "花费 12 · 已恢复";
    notice_at = seconds;
}
