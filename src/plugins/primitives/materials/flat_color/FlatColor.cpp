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
    ScatterResult FlatColor::scatter(const math::Ray3d &in, const HitRecord &rec) const {
        auto orig = math::makePoint<double, 3>({rec.point.data[0][0], rec.point.data[1][0], rec.point.data[2][0]});
        ScatterResult result;
        result.scattered = math::Ray3d(orig, rec.normal);
        result.attenuation = _color;
        result.didScatter = true;
        return result;
    }
} // namespace Raytracer::plugin