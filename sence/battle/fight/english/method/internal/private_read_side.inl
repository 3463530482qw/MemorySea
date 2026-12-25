void Battle::private_read_side(int side, simdjson::dom::element side_el) {
    for (int slot = 0; slot < slot_count; slot++) {
        simdjson::dom::element item;
        if (side_el.at_key(slot_key[slot]).get(item)) {
            unit_filled[side][slot] = false;
            unit_name[side][slot].clear();
            unit_speed[side][slot] = 0;
            unit_stat[side][slot] = Unit_stat{};
            continue;
        }
        std::string_view name;
        if (item.at_key("name").get_string().get(name)) {
            throw std::runtime_error(std::string("Battle::private_read_side => name missing: ") + slot_key[slot]);
        }
        unit_filled[side][slot] = true;
        unit_name[side][slot] = std::string(name);
        private_read_stat(unit_stat[side][slot], item);
        unit_speed[side][slot] = unit_stat[side][slot].speed;
    }
}
