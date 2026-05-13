/*
** EPITECH PROJECT, 2026
** raytracer
** File description:
** Checkerboard
*/

#include "Checkerboard.hpp"
#include <cmath>

namespace Raytracer::plugin {

    Checkerboard::Checkerboard(data::LibData::Data<utils::RawValue> &data) {
        utils::applySetters(data, _setters);
    }

    Color Checkerboard::select(const math::Vec3d &p) const {
        const double eps = _scale * 1e-5;
        auto ix = static_cast<long long>(std::floor((p.data[0][0] + eps) / _scale));
        auto iy = static_cast<long long>(std::floor((p.data[1][0] + eps) / _scale));
        auto iz = static_cast<long long>(std::floor((p.data[2][0] + eps) / _scale));
        return ((ix + iy + iz) & 1LL) == 0 ? _color1 : _color2;
    }

    ScatterResult Checkerboard::scatter(const math::Ray3d &in, const HitRecord &rec,
                                        std::mt19937 &rng) const {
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
        result.attenuation = select(rec.point);
        result.didScatter = true;
        return result;
    }

    Color Checkerboard::shadeClassic(const math::Ray3d &in, const HitRecord &rec,
                                     const PhongFunc &phong, const TraceFunc &) const {
        return phong(rec.point, rec.normal, select(rec.point), (-in.direction).normalized(), 0.0);
    }

} // namespace Raytracer::plugin
