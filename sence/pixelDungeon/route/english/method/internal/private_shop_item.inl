void Route::private_shop_item() {
    if (std::find(camp_item.begin(), camp_item.end(), "item_0") != camp_item.end()) {
        room_notice = "已经带着占位";
        notice_at = seconds;
        return;
    }
    std::error_code error;
    if (!std::filesystem::exists("json/rule/item/item_0.json", error) || error) {
        room_notice = "没有可买的道具";
        notice_at = seconds;
        return;
    }
    if (camp_gold < shop_cost_item) {
        room_notice = "金币不足";
        notice_at = seconds;
        return;
    }
    camp_gold -= shop_cost_item;
    camp_item.emplace_back("item_0");
    private_write_camp();
    room_notice = "花费 8 · 得到占位";
    notice_at = seconds;
}
