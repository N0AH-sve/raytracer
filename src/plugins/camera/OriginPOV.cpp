/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** OriginPOV
*/

#include "OriginPOV.hpp"

namespace Raytracer::plugin {
    OriginPOV::OriginPOV(const data::LibData::Data<utils::RawValue> &data) {
        for (const auto &param : data.parameters) {
            if (param.name == "pos")
                setPos(param);
        }
    }
} // namespace Raytracer::plugin