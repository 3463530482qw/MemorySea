namespace Gnik_luos {
    Menu& Menu::load(const Slot& slot, const simdjson::dom::element& json) {
        simdjson::dom::object root{};
        if (json.get_object().get(root)) {
            throw std::runtime_error("Menu::load => JSON is not an object");
        }
        items.clear();
        background.clear();
        face = nullptr;
        std::string image_name{};
        if (!root["background"].get_string().get(image_name) && !image_name.empty()) {
            const std::string* path = slot.image(image_name);
            if (path == nullptr) {
                throw std::runtime_error("Menu::load => image is not loaded: " + image_name);
            }
            background = *path;
        }
        std::string font_name{};
        if (root["font"].get_string().get(font_name) || font_name.empty()) {
            throw std::runtime_error("Menu::load => font name is missing");
        }
        face = slot.font(font_name);
        if (face == nullptr) {
            throw std::runtime_error("Menu::load => font is not loaded: " + font_name);
        }
        private_items(json);
        return *this;
    }
}
