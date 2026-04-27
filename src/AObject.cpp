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
            if (param.name == "x") {
                setPos_x(std::get<double>(param.value));
            } else if (param.name == "y") {
                setPos_y(std::get<double>(param.value));
            } else if (param.name == "z") {
                setPos_z(std::get<double>(param.value));
            }
        }
    }

    void AObject::setColor(const data::LibData::Data<utils::RawValue> &data) {
        uint8_t r = 0, g = 0, b = 0;
        for (const auto &colorParam : data.parameters) {
            if (colorParam.name == "r" && std::get<int>(colorParam.value) >= 0 &&
                std::get<int>(colorParam.value) <= 255) {
                r = static_cast<uint8_t>(std::get<int>(colorParam.value));
            } else if (colorParam.name == "g" && std::get<int>(colorParam.value) >= 0 &&
                       std::get<int>(colorParam.value) <= 255) {
                g = static_cast<uint8_t>(std::get<int>(colorParam.value));
            } else if (colorParam.name == "b" && std::get<int>(colorParam.value) >= 0 &&
                       std::get<int>(colorParam.value) <= 255) {
                b = static_cast<uint8_t>(std::get<int>(colorParam.value));
            }
        }
        setColor({r, g, b});
    }

    void AObject::setDir(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x") {
                setDir_x(std::get<double>(param.value));
            } else if (param.name == "y") {
                setDir_y(std::get<double>(param.value));
            } else if (param.name == "z") {
                setDir_z(std::get<double>(param.value));
            }
        }
    }
} // namespace Raytracer