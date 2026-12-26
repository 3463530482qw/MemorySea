void Battle::private_finish(bool win) {
    if (finished) {
        return;
    }
    finished = true;
    awaiting = false;
    result_win = win;
    choice_row.clear();
    result_lines.clear();
    if (win) {
        notice = "胜利";
        private_reward();
        if (!collection_member.empty()) {
            private_progress_result();
        }
    } else {
        notice = "战败";
        private_erase_save();
    }
}
