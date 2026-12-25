const std::vector<Name_row>& Prepare::private_catalog() const {
    if (tab == 1) {
        return stance_row;
    }
    if (tab == 2) {
        return technique_row;
    }
    if (tab == 3) {
        return skill_row;
    }
    if (tab == 4) {
        return item_row;
    }
    if (tab == 5) {
        return insight_row;
    }
    if (tab == 6) {
        return gear_row;
    }
    return none_row;
}
