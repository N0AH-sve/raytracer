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
            auto it = _colorMap.find(colorParam.name);
            if (it != _colorMap.end())
                _colorMap[colorParam.name](colorParam);
        }
    }
} // namespace Raytracer