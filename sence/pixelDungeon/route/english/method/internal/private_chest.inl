void Route::private_chest() {
    private_read_camp(true);
    camp_gold += chest_gold;
    bool gained = false;
    std::error_code error;
    if (std::filesystem::exists("json/rule/item/item_0.json", error) && !error) {
        if (std::find(camp_item.begin(), camp_item.end(), "item_0") == camp_item.end()) {
            camp_item.emplace_back("item_0");
            gained = true;
        }
    }
    private_write_camp();
    room_notice = gained ? "金币 +20 · 得到占位" : "金币 +20";
    notice_at = seconds;
}
