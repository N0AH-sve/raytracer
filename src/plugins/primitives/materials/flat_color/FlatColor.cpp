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
    ScatterResult FlatColor::scatter(const math::Ray3d &in, const HitRecord &rec, std::mt19937 &rng) const {
        std::uniform_real_distribution<double> dist(-1.0, 1.0);
        math::Vec3d rand;
        do {
            rand = math::makeVec<double, 3>({dist(rng), dist(rng), dist(rng)});
        } while (rand.lengthSquared() >= 1.0);

        auto scatterDir = rec.normal + rand.normalized();
        if (scatterDir.length() < 1e-8)
            scatterDir = rec.normal;

        ScatterResult result;
        result.scattered = math::Ray3d(rec.origin(), scatterDir.normalized());
        result.attenuation = _color;
        result.didScatter = true;
        return result;
    }

    Color FlatColor::shadeClassic(const math::Ray3d &,
                                  const HitRecord &rec,
                                  const IMaterial::PhongFunc &phong,
                                  const IMaterial::TraceFunc &) const {
        return phong(rec.point, rec.normal, _color);
    }
} // namespace Raytracer::plugin