/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** APrimitives
*/

#include "APrimitives.hpp"

namespace Raytracer::plugin {
   void APrimitives::setPos(const data::LibData::Data<RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x") {
                setX(std::get<double>(param.value));
            } else if (param.name == "y") {
                setY(std::get<double>(param.value));
            } else if (param.name == "z") {
                setZ(std::get<double>(param.value));
            }
        }
    }

    void APrimitives::setColor(const data::LibData::Data<RawValue> &data) {
        uint8_t r = 0, g = 0, b = 0;
        for (const auto &colorParam : data.parameters) {
            if (colorParam.name == "r") {
                r = static_cast<uint8_t>(std::get<double>(colorParam.value));
            } else if (colorParam.name == "g") {
                g = static_cast<uint8_t>(std::get<double>(colorParam.value));
            } else if (colorParam.name == "b") {
                b = static_cast<uint8_t>(std::get<double>(colorParam.value));
            }
        }
        setColor({r, g, b});
    }
}