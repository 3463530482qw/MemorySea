namespace Gnik_luos {
    void Menu::private_item(const simdjson::dom::element& json) {
        simdjson::dom::object body{};
        if (json.get_object().get(body)) {
            return;
        }
        item entry{};
        std::string text{};
        if (!body["text"].get_string().get(text)) {
            entry.text = text;
        }
        double value = 0.0;
        if (!body["x"].get_double().get(value)) {
            entry.x = static_cast<float>(value);
        }
        if (!body["y"].get_double().get(value)) {
            entry.y = static_cast<float>(value);
        }
        if (!body["z"].get_double().get(value)) {
            entry.z = static_cast<float>(value);
        }
        if (!body["font_size"].get_double().get(value)) {
            entry.font_size = static_cast<float>(value);
        }
        std::string align{};
        if (!body["align"].get_string().get(align)) {
            entry.align = align;
        }
        std::string action{};
        if (!body["action"].get_string().get(action)) {
            entry.action = action;
        }
        auto read_color = [](const simdjson::dom::array& color, uint8_t& red, uint8_t& green, uint8_t& blue, float& alpha) {
            if (color.size() < 4) {
                return;
            }
            double channel = 0.0;
            if (!color.at(0).get_double().get(channel)) {
                red = static_cast<uint8_t>(channel);
            }
            if (!color.at(1).get_double().get(channel)) {
                green = static_cast<uint8_t>(channel);
            }
            if (!color.at(2).get_double().get(channel)) {
                blue = static_cast<uint8_t>(channel);
            }
            if (!color.at(3).get_double().get(channel)) {
                alpha = static_cast<float>(channel);
            }
        };
        simdjson::dom::array color{};
        if (!body["rgba"].get_array().get(color)) {
            read_color(color, entry.red, entry.green, entry.blue, entry.alpha);
        }
        simdjson::dom::object plate{};
        if (!body["plate"].get_object().get(plate)) {
            if (!plate["width"].get_double().get(value)) {
                entry.plate_width = static_cast<float>(value);
            }
            if (!plate["height"].get_double().get(value)) {
                entry.plate_height = static_cast<float>(value);
            }
            if (!plate["rgba"].get_array().get(color)) {
                read_color(color, entry.plate_red, entry.plate_green, entry.plate_blue, entry.plate_alpha);
            }
        }
        items.push_back(std::move(entry));
    }
}
