void Battle::load() {
    canvas_w = static_cast<float>(窗口.logic_width);
    canvas_h = static_cast<float>(窗口.logic_height);
    finished = false;
    awaiting = false;
    auto_host = false;
    result_win = false;
    result_lines.clear();
    notice.clear();
    prompt.clear();
    choice_row.clear();
    menu_row.clear();
    choice_page = 0;
    command_tab = act_skill;
    choosing_target = false;
    pending_action = Battle_action{};
    round_number = 1;
    battle_linked = false;
    battle_row = -1;
    battle_col = -1;
    private_read_rule();
    private_read_buff();
    private_read_skill();
    private_read_stance();
    private_read_item();
    private_read_technique();
    private_read_unit();
    private_read_hold();
    for (int side = 0; side < side_count; side++) {
        for (int slot = 0; slot < slot_count; slot++) {
            if (unit_filled[side][slot]) {
                private_recalc(side, slot);
            }
        }
    }
    private_sum();
    private_order();
    private_place();
    private_seed_random();
    std::error_code error;
    if (std::filesystem::exists("json/savadata/battle_enter.json", error) && !error) {
        配置文件.添加("json/savadata/battle_enter.json", "战斗入口");
        simdjson::dom::element root = 配置文件.获取("战斗入口");
        int64_t row = -1;
        int64_t col = -1;
        if (!root.at_key("row").get_int64().get(row) && !root.at_key("col").get_int64().get(col)) {
            battle_row = static_cast<int>(row);
            battle_col = static_cast<int>(col);
            battle_linked = true;
        }
    }
    moment_kind = moment_open;
    moment_step = 0;
    moment_side = first_side;
    act_index = 0;
    clock_ready = false;
    phase_span = span_open;
    phase_mark = 0.0f;
}
