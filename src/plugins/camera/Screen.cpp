/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** Screen
*/

#include "Screen.hpp"

namespace Raytracer::plugin {
    Screen::Screen(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "resolution")
                setResolution(param);
            else if (param.name == "rotation")
                setRotation(param);
            else if (param.name == "pos")
                setPos(param);
            else if (param.name == "color")
                setColor(param);
            else if (param.name == "fieldOfView")
                _fov = std::get<double>(param.value);
        }
    }

    void Screen::setResolution(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "width")
                _resolution.first = std::get<int>(param.value);
            else if (param.name == "height")
                _resolution.second = std::get<int>(param.value);
        }
    }

    void Screen::setRotation(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "x")
                _rotation.data[0][0] = std::get<double>(param.value);
            else if (param.name == "y")
                _rotation.data[1][0] = std::get<double>(param.value);
            else if (param.name == "z")
                _rotation.data[2][0] = std::get<double>(param.value);
        }
    }
} // namespace Raytracer::plugin
