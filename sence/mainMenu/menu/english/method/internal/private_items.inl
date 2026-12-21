namespace Gnik_luos {
    void Menu::private_items(const simdjson::dom::element& json) {
        simdjson::dom::array list{};
        if (json["item"].get_array().get(list)) {
            return;
        }
        for (auto entry : list) {
            private_item(entry);
        }
    }
}
