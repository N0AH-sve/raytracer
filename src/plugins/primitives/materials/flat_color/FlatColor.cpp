/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FlatColor
*/

#include "FlatColor.hpp"

namespace Raytracer::plugin {
    FlatColor::FlatColor(data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            auto it = _setters.find(param.name);
            if (it != _setters.end()) {
                it->second(param);
            }
        }
    }
} // namespace Raytracer::plugin