bool Menu::private_record_ready() {
    try {
        if (!private_progress_ready()) {
            return false;
        }
        return private_map_ready(record_stage);
    } catch (const std::exception&) {
        return false;
    }
}
