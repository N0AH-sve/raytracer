/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** AObject
*/

#include "AObject.hpp"

namespace Raytracer {
    void AObject::setPos(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x")
                setPos_x(std::get<double>(param.value));
            else if (param.name == "y")
                setPos_y(std::get<double>(param.value));
            else if (param.name == "z")
                setPos_z(std::get<double>(param.value));
        }
    }

    bool AObject::checkColor(const data::LibData::Data<utils::RawValue> &data) {
        int value = std::get<int>(data.value);

        if (value < 0 || value > 255) {
            return false;
        }
        return true;
    }

    void AObject::setColor(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &colorParam : data.parameters) {
            checkColor(colorParam);
            if (colorParam.name == "r")
                _color.setColor_r(static_cast<uint8_t>(std::get<int>(colorParam.value)));
            else if (colorParam.name == "g")
                _color.setColor_g(static_cast<uint8_t>(std::get<int>(colorParam.value)));
            else if (colorParam.name == "b")
                _color.setColor_b(static_cast<uint8_t>(std::get<int>(colorParam.value)));
        }
    }

    void AObject::setDir(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x")
                setDir_x(std::get<double>(param.value));
            else if (param.name == "y")
                setDir_y(std::get<double>(param.value));
            else if (param.name == "z")
                setDir_z(std::get<double>(param.value));
        }
    }
} // namespace Raytracer