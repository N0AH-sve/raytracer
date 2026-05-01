/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Color
*/

#include "Color.hpp"

namespace Raytracer {
    bool Color::checkColor(const data::LibData::Data<utils::RawValue> &data) {
        int value = std::get<int>(data.value);

        if (value < 0 || value > 255) {
            return false;
        }
        return true;
    }

    void Color::setColor(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &colorParam : data.parameters) {
            if (!checkColor(colorParam)) {
                continue;
            }
            if (colorParam.name == "r")
                setColor_r(static_cast<uint8_t>(std::get<int>(colorParam.value)));
            else if (colorParam.name == "g")
                setColor_g(static_cast<uint8_t>(std::get<int>(colorParam.value)));
            else if (colorParam.name == "b")
                setColor_b(static_cast<uint8_t>(std::get<int>(colorParam.value)));
            else if (colorParam.name == "a")
                setColor_a(static_cast<uint8_t>(std::get<int>(colorParam.value)));
        }
    }
} // namespace Raytracer