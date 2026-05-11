/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** AObject
*/

#include "AObject.hpp"

namespace Raytracer {

    static double toDouble(const utils::RawValue &v) {
        if (std::holds_alternative<double>(v))
            return std::get<double>(v);
        if (std::holds_alternative<int>(v))
            return static_cast<double>(std::get<int>(v));
        return 0.0;
    }

    static int toInt(const utils::RawValue &v) {
        if (std::holds_alternative<int>(v))
            return std::get<int>(v);
        if (std::holds_alternative<double>(v))
            return static_cast<int>(std::get<double>(v));
        return 0;
    }

    void AObject::setPos(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x")       setPos_x(toDouble(param.value));
            else if (param.name == "y")  setPos_y(toDouble(param.value));
            else if (param.name == "z")  setPos_z(toDouble(param.value));
        }
    }

    void AObject::setColor(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &p : data.parameters) {
            if (p.name == "r")       _color.setColor_r(static_cast<uint8_t>(toInt(p.value)));
            else if (p.name == "g")  _color.setColor_g(static_cast<uint8_t>(toInt(p.value)));
            else if (p.name == "b")  _color.setColor_b(static_cast<uint8_t>(toInt(p.value)));
        }
    }

    void AObject::setDir(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x")       setDir_x(toDouble(param.value));
            else if (param.name == "y")  setDir_y(toDouble(param.value));
            else if (param.name == "z")  setDir_z(toDouble(param.value));
        }
    }

} // namespace Raytracer
